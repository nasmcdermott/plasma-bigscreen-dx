/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "watchnextfeedmodel.h"

#include <KDNSSD/ServiceBrowser>

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QStandardPaths>
#include <QUrl>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace {
// The drop-directory transport location, per spec §1.1.
inline QString watchNextDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) + u"/watch-next"_s;
}

// Consumer-side HTTP poll interval (spec §1.2: freshness is consumer polling).
constexpr qint64 httpPollIntervalMs = 60 * 1000;
constexpr qint64 httpReplyTimeoutMs = 10 * 1000;

// Required card fields per spec §3. Anything else is optional and may be
// absent; unknown fields of any name are ignored (§4 leniency rule 1).
inline bool hasRequiredFields(const QJsonObject &card)
{
    return !card.value("id"_L1).toString().isEmpty() && !card.value("kind"_L1).toString().isEmpty()
        && !card.value("type"_L1).toString().isEmpty() && !card.value("title"_L1).toString().isEmpty()
        && !card.value("deepLink"_L1).toString().isEmpty();
}

// §1.1: dotfiles and files ending in .tmp* are invisible to consumers.
inline bool isInvisibleFeedFile(const QString &fileName)
{
    return fileName.startsWith(u'.') || fileName.contains(u".tmp"_s);
}
} // namespace

WatchNextFeedModel::WatchNextFeedModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_watcher(new QFileSystemWatcher(this))
{
    m_debounce.setSingleShot(true);
    m_debounce.setInterval(50);
    connect(&m_debounce, &QTimer::timeout, this, &WatchNextFeedModel::refresh);

    // Consumers create the drop directory if absent so that producers have a
    // stable location to drop feeds into and the watch is live from startup.
    const QString dir = watchNextDir();
    if (!QDir().mkpath(dir)) {
        qWarning() << "WatchNextFeedModel: cannot create" << dir;
    }

    m_watcher->addPath(dir);
    connect(m_watcher, &QFileSystemWatcher::directoryChanged, this, &WatchNextFeedModel::scheduleRefresh);
    connect(m_watcher, &QFileSystemWatcher::fileChanged, this, &WatchNextFeedModel::scheduleRefresh);

    // HTTP transport (spec §1.2): off until feed URLs are configured.
    m_http = new QNetworkAccessManager(this);
    m_httpPollTimer.setSingleShot(true);
    m_httpPollTimer.setInterval(httpPollIntervalMs);
    connect(&m_httpPollTimer, &QTimer::timeout, this, [this] { scheduleHttpFetches(true); });

    refresh();
}

void WatchNextFeedModel::setHttpFeedUrls(const QList<QUrl> &urls)
{
    QList<QUrl> valid;
    for (const QUrl &url : urls) {
        if (url.isValid() && (url.scheme() == u"http"_s || url.scheme() == u"https"_s)) {
            valid.append(url);
        }
    }
    if (valid == m_configFeedUrls) {
        return;
    }
    m_configFeedUrls = valid;
    rebuildHttpFeedUrls();
}

void WatchNextFeedModel::rebuildHttpFeedUrls()
{
    // Active fetch list = configured feeds ∪ mDNS-discovered feeds.
    QList<QUrl> merged = m_configFeedUrls;
    for (const QUrl &url : m_mdnsFeedUrls) {
        if (!merged.contains(url)) {
            merged.append(url);
        }
    }
    if (merged == m_httpFeedUrls) {
        return;
    }
    m_httpFeedUrls = merged;
    m_httpLastFetchMs.clear();
    // Drop cached documents of feeds that are no longer configured.
    for (const QString &key : m_httpCards.keys()) {
        if (!m_httpFeedUrls.contains(QUrl(key))) {
            m_httpCards.remove(key);
        }
    }
    refresh();
    if (!m_httpFeedUrls.isEmpty()) {
        scheduleHttpFetches(true);
    }
}

bool WatchNextFeedModel::mdnsDiscoveryEnabled() const
{
    return m_mdnsBrowser != nullptr;
}

void WatchNextFeedModel::setMdnsDiscoveryEnabled(bool enabled)
{
    if (enabled == mdnsDiscoveryEnabled()) {
        return;
    }
    if (!enabled) {
        if (m_mdnsBrowser) {
            m_mdnsBrowser->deleteLater();
            m_mdnsBrowser = nullptr;
        }
        m_mdnsFeedUrls.clear();
        m_feedDisplayNames.clear();
        rebuildHttpFeedUrls();
        return;
    }

    // §1.3: service type _watchnext._tcp; autoResolve so each discovered
    // service resolves into hostName()/port()/textData() automatically.
    m_mdnsBrowser = new KDNSSD::ServiceBrowser(QStringLiteral("_watchnext._tcp"), true);
    m_mdnsBrowser->setParent(this);
    connect(m_mdnsBrowser, &KDNSSD::ServiceBrowser::serviceAdded, this, &WatchNextFeedModel::handleMdnsService);
    connect(m_mdnsBrowser, &KDNSSD::ServiceBrowser::serviceRemoved, this, [this](KDNSSD::RemoteService::Ptr service) {
        const QUrl removed = m_mdnsFeedUrls.take(service->serviceName());
        if (!removed.isEmpty()) {
            m_feedDisplayNames.remove(httpProviderSlug(removed));
        }
        rebuildHttpFeedUrls();
    });
    m_mdnsBrowser->startBrowse();
}

void WatchNextFeedModel::handleMdnsService(KDNSSD::RemoteService::Ptr service)
{
    if (!service) {
        return;
    }

    // The service may resolve after discovery; rebuild once it has host/port.
    if (!service->isResolved()) {
        connect(service.data(), &KDNSSD::RemoteService::resolved, this, [this, service](bool successful) {
            if (successful) {
                handleMdnsService(service);
            }
        });
        service->resolveAsync();
        return;
    }

    // §1.3: TXT path= (defaults to /v1/watch-next.json); token=1 services
    // require out-of-band auth this consumer does not hold yet — skipped.
    const QMap<QString, QByteArray> txt = service->textData();
    if (txt.value(u"token"_s) == QByteArrayLiteral("1")) {
        return;
    }

    QString path = QString::fromUtf8(txt.value(u"path"_s));
    if (path.isEmpty()) {
        path = QStringLiteral("/v1/watch-next.json");
    }

    QUrl url;
    url.setScheme(u"http"_s);
    url.setHost(service->hostName());
    url.setPort(service->port());
    url.setPath(path);
    if (!url.isValid() || service->hostName().isEmpty() || service->port() <= 0) {
        return;
    }

    m_mdnsFeedUrls.insert(service->serviceName(), url);
    // §1.3 TXT name= is the service's display name; remember it per provider
    // slug so unlabelled cards from this feed can inherit it.
    QString displayName = QString::fromUtf8(txt.value(u"name"_s));
    if (displayName.isEmpty()) {
        displayName = service->serviceName();
    }
    m_feedDisplayNames.insert(httpProviderSlug(url), displayName);
    rebuildHttpFeedUrls();
}

QList<QUrl> WatchNextFeedModel::httpFeedUrls() const
{
    return m_httpFeedUrls;
}

QString WatchNextFeedModel::httpProviderSlug(const QUrl &feedUrl)
{
    // The feed's identity for HTTP producers: its host (+ port when not the
    // scheme default), lowercased — analogous to the drop-directory slug.
    QString slug = feedUrl.host().toLower();
    if (feedUrl.port() != -1) {
        slug += u':';
        slug += QString::number(feedUrl.port());
    }
    if (slug.isEmpty()) {
        slug = feedUrl.toString();
    }
    return slug;
}

void WatchNextFeedModel::scheduleHttpFetches(bool force)
{
    if (m_httpFeedUrls.isEmpty()) {
        return;
    }

    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    bool fetchAny = false;
    for (const QUrl &url : m_httpFeedUrls) {
        const QString key = url.toString();
        if (force || !m_httpLastFetchMs.contains(key) || now - m_httpLastFetchMs.value(key) >= httpPollIntervalMs) {
            fetchAny = true;
            break;
        }
    }
    if (!fetchAny || m_httpFetchesInFlight >= m_httpFeedUrls.size()) {
        return;
    }

    for (const QUrl &url : m_httpFeedUrls) {
        fetchHttpFeed(url);
    }
}

void WatchNextFeedModel::fetchHttpFeed(const QUrl &feedUrl)
{
    const QString key = feedUrl.toString();
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (m_httpLastFetchMs.value(key, 0) > now - httpPollIntervalMs) {
        return; // Polled recently enough (spec: consumer-side poll interval).
    }
    m_httpLastFetchMs.insert(key, now);

    QNetworkRequest request(feedUrl);
    request.setTransferTimeout(httpReplyTimeoutMs);
    // §1.2: local feeds have no auth; a token-bearing feed answers 401 and is
    // skipped (bearer-token support is out of band for this consumer).
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_http->get(request);
    m_httpFetchesInFlight++;
    connect(reply, &QNetworkReply::finished, this, [this, reply, key, feedUrl] {
        m_httpFetchesInFlight--;
        if (m_httpFetchesInFlight <= 0) {
            // Continue polling while HTTP feeds are configured (§1.2).
            m_httpPollTimer.start();
        }
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            // One unreachable or unauthorized feed never affects the others (§1.1 per-file errors).
            return;
        }
        if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() != 200) {
            return;
        }

        const QByteArray payload = reply->readAll();
        QList<Card> parsed;
        loadFeedPayload(payload, httpProviderSlug(feedUrl), parsed);
        m_httpCards.insert(key, parsed);
        m_httpLastFetchMs.remove(key);
        scheduleRefresh();
    });
}

void WatchNextFeedModel::loadFeedPayload(const QByteArray &payload, const QString &provider, QList<Card> &out) const
{
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(payload, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "WatchNextFeedModel: malformed feed from" << provider << ":" << parseError.errorString();
        return; // §4 rule 4: skip the feed entirely, others survive.
    }
    parseFeedDocument(doc.object(), provider, out);
}

void WatchNextFeedModel::parseFeedDocument(const QJsonObject &root, const QString &provider, QList<Card> &out) const
{
    // §2: only consume documents that identify themselves as watch-next feeds;
    // foreign documents are ignored silently.
    if (root.value("spec"_L1).toString() != u"watch-next"_s) {
        return;
    }
    // §2: lenient parse of unknown major versions is the forward-compatibility
    // mechanism, so the version value is deliberately not checked here.

    const QJsonValue cardsValue = root.value("cards"_L1);
    if (!cardsValue.isArray()) {
        return;
    }

    const QJsonArray cards = cardsValue.toArray();
    for (const QJsonValue &v : cards) {
        if (!v.isObject()) {
            continue;
        }
        const QJsonObject obj = v.toObject();
        if (!hasRequiredFields(obj)) {
            continue; // §4 rule 5: skip the card, keep the feed's other cards.
        }

        Card card;
        card.provider = provider;
        card.json = obj;
        card.id = obj.value("id"_L1).toString();
        card.kind = obj.value("kind"_L1).toString().toLower();
        card.type = obj.value("type"_L1).toString().toLower();
        card.title = obj.value("title"_L1).toString();
        card.deepLink = obj.value("deepLink"_L1).toString();
        card.positionMs = static_cast<qint64>(obj.value("positionMs"_L1).toDouble(-1));
        card.durationMs = static_cast<qint64>(obj.value("durationMs"_L1).toDouble(-1));
        card.lastEngagementAtMs = static_cast<qint64>(obj.value("lastEngagementAtMs"_L1).toDouble(0));
        card.expiresAtMs = static_cast<qint64>(obj.value("expiresAtMs"_L1).toDouble(0));

        if (obj.value("artwork"_L1).isObject()) {
            const QJsonObject artwork = obj.value("artwork"_L1).toObject();
            card.poster = artwork.value("poster"_L1).toString();
            card.thumb = artwork.value("thumb"_L1).toString();
            card.background = artwork.value("background"_L1).toString();
        }

        if (obj.value("ids"_L1).isObject()) {
            card.ids = obj.value("ids"_L1).toObject().toVariantMap();
        }
        if (obj.value("series"_L1).isObject()) {
            card.series = obj.value("series"_L1).toObject();
        }
        if (obj.value("episode"_L1).isObject()) {
            card.episode = obj.value("episode"_L1).toObject();
        }
        // §3: provider is a display-only origin hint ({ name, url, id }).
        if (obj.value("provider"_L1).isObject()) {
            card.providerName = obj.value("provider"_L1).toObject().value("name"_L1).toString();
        }
        if (card.providerName.isEmpty()) {
            // Feed-level display name (§1.3 TXT name=) as a lenient fallback
            // for minimal producers that omit the provider object.
            card.providerName = m_feedDisplayNames.value(provider);
        }
        if (card.providerName.isEmpty()) {
            // Last resort: the provider slug (drop-dir file base name or
            // host-based slug). Prettified for display; the source badge in
            // the UI resolves icons from it.
            QStringList words = provider.split(QRegularExpression(QStringLiteral("[-_\\s]")), Qt::SkipEmptyParts);
            for (QString &w : words) {
                if (!w.isEmpty()) {
                    w[0] = w[0].toUpper();
                }
            }
            card.providerName = words.join(QLatin1Char(' '));
        }

        // Descriptive metadata, read §4-leniently (unknown/absent fields are
        // non-fatal and never reject the card):
        //   "genres": array of strings (proposed spec addition)
        //   "releaseYear": integer; "year" accepted as a lenient alias
        if (obj.value("genres"_L1).isArray()) {
            const QJsonArray genreList = obj.value("genres"_L1).toArray();
            for (const QJsonValue &g : genreList) {
                if (g.isString()) {
                    card.genres.append(g.toString());
                }
            }
        }
        if (obj.value("releaseYear"_L1).isDouble()) {
            card.releaseYear = obj.value("releaseYear"_L1).toInt();
        } else if (obj.value("year"_L1).isDouble()) {
            card.releaseYear = obj.value("year"_L1).toInt();
        }

        // Title/subtitle semantics (§3): for episodes, `title` is the episode
        // title and `series.title` carries the show name, so the show name is
        // the card's main label and the episode info is the subtitle. Without
        // a series object, the episode title stands alone (§4 rule 3).
        if (card.type == u"episode"_s) {
            const QString seriesTitle = card.series.value("title"_L1).toString();
            if (!seriesTitle.isEmpty()) {
                const int season = card.episode.value("season"_L1).toInt();
                const int number = card.episode.value("number"_L1).toInt();
                const QString epTitle = card.episode.value("title"_L1).toString();
                QString episodeInfo;
                if (season > 0 && number > 0) {
                    episodeInfo = u"S%1 E%2"_s.arg(season).arg(number);
                }
                if (!epTitle.isEmpty() && epTitle != seriesTitle) {
                    episodeInfo += episodeInfo.isEmpty() ? epTitle : u" \u00b7 "_s + epTitle;
                }
                // An episode card with series linkage but no episode details
                // keeps its own title visible (it is the episode title, §3).
                if (episodeInfo.isEmpty() && card.title != seriesTitle) {
                    episodeInfo = card.title;
                }
                card.title = seriesTitle;
                card.subtitle = episodeInfo;
            }
        } else {
            // Non-episode cards carry no episode info; the descriptive line
            // (genres · release year) is the subtitle when the producer
            // enriched the card. No provider/source fallback: a source label
            // is not a description (user request — the row showed
            // "Comet | ElfHosted | TB+RD" or "nuvio" until enrichment lands).
            QStringList meta;
            for (int i = 0; i < 2 && i < card.genres.size(); ++i) {
                meta.append(card.genres.at(i));
            }
            if (card.releaseYear > 0) {
                meta.append(QString::number(card.releaseYear));
            }
            card.subtitle = meta.join(u" \u00b7 "_s);
        }

        card.portableKeys = computePortableKeys(provider, card.id, obj.value("ids"_L1).toObject());

        out.append(std::move(card));
    }
}

WatchNextFeedModel::~WatchNextFeedModel() = default;

int WatchNextFeedModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_cards.count();
}

int WatchNextFeedModel::count() const
{
    return m_cards.count();
}

QHash<int, QByteArray> WatchNextFeedModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[CardIdRole] = "cardId";
    roles[KindRole] = "kind";
    roles[TypeRole] = "type";
    roles[TitleRole] = "title";
    roles[SubtitleRole] = "subtitle";
    roles[PosterRole] = "poster";
    roles[ThumbRole] = "thumb";
    roles[BackgroundRole] = "background";
    roles[PositionMsRole] = "positionMs";
    roles[DurationMsRole] = "durationMs";
    roles[ProgressRole] = "progress";
    roles[LastEngagementAtMsRole] = "lastEngagementAtMs";
    roles[DeepLinkRole] = "deepLink";
    roles[ProviderRole] = "provider";
    roles[ProviderNameRole] = "providerName";
    roles[IdsRole] = "ids";
    roles[SeriesRole] = "series";
    roles[EpisodeRole] = "episode";
    return roles;
}

QVariant WatchNextFeedModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_cards.count()) {
        return {};
    }

    const Card &card = m_cards.at(index.row());
    switch (role) {
    case CardIdRole:
        return card.id;
    case KindRole:
        return card.kind;
    case TypeRole:
        return card.type;
    case TitleRole:
        return card.title;
    case SubtitleRole:
        return card.subtitle;
    case PosterRole:
        return card.poster;
    case ThumbRole:
        return card.thumb;
    case BackgroundRole:
        return card.background;
    case PositionMsRole:
        return card.positionMs;
    case DurationMsRole:
        return card.durationMs;
    case ProgressRole:
        // Absent position with present duration = unstarted (spec §3);
        // positionMs >= durationMs is tolerated and clamps to fully watched.
        return (card.durationMs > 0 && card.positionMs >= 0)
            ? qBound(0.0, double(card.positionMs) / double(card.durationMs), 1.0)
            : 0.0;
    case LastEngagementAtMsRole:
        return card.lastEngagementAtMs;
    case DeepLinkRole:
        return card.deepLink;
    case ProviderRole:
        return card.provider;
    case ProviderNameRole:
        return card.providerName;
    case IdsRole:
        return card.ids;
    case SeriesRole:
        return card.series.toVariantMap();
    case EpisodeRole:
        return card.episode.toVariantMap();
    default:
        return {};
    }
}

void WatchNextFeedModel::openDeepLink(int index)
{
    if (index < 0 || index >= m_cards.count()) {
        return;
    }
    const QUrl url(m_cards.at(index).deepLink);
    if (!url.isValid()) {
        return;
    }
    QDesktopServices::openUrl(url);
}

void WatchNextFeedModel::openDeepLinkForCardId(const QString &cardId)
{
    // Stable handle for delegates inside filtered views (e.g. the kind-split
    // rows), where view indexes are proxy rows, not this model's rows.
    for (int i = 0; i < m_cards.count(); ++i) {
        if (m_cards.at(i).id == cardId) {
            openDeepLink(i);
            return;
        }
    }
}

void WatchNextFeedModel::scheduleRefresh()
{
    m_debounce.start();
}

void WatchNextFeedModel::refresh()
{
    const QString dir = watchNextDir();

    // Track both the directory and every current feed file so content edits
    // (a producer rewriting nuvio.json in place) are seen as well as
    // additions/removals. Producers write atomically (temp + rename) per
    // spec §1.1; either way the directory watch catches the swap.
    QFileInfoList entries;
    const QList<QFileInfo> all = QDir(dir).entryInfoList({u"*.json"_s}, QDir::Files, QDir::Name);
    for (const QFileInfo &fi : all) {
        if (!isInvisibleFeedFile(fi.fileName())) {
            entries.append(fi);
        }
    }

    QSet<QString> paths;
    for (const QFileInfo &fi : entries) {
        paths.insert(fi.absoluteFilePath());
    }

    // Drop watches on files that disappeared; the directory watch (added in
    // the constructor) must survive every refresh, or new producers would
    // never be noticed.
    for (const QString &p : m_watcher->files()) {
        if (!paths.contains(p)) {
            m_watcher->removePath(p);
        }
    }
    for (const QFileInfo &fi : entries) {
        m_watcher->addPath(fi.absoluteFilePath());
    }

    QList<Card> cards;
    for (const QFileInfo &fi : entries) {
        loadFeedFile(fi.absoluteFilePath(), fi.completeBaseName(), cards);
    }
    // HTTP feeds' last-known documents merge into the same dedup flow.
    for (auto it = m_httpCards.constBegin(); it != m_httpCards.constEnd(); ++it) {
        cards.append(it.value());
    }

    // Cross-feed dedup, consumer-side per spec §5 (amended): cards sharing
    // any portable id key are the same title within one kind (one card per
    // series PER KIND — kinds render as separate rows, so a series' next card
    // must coexist with its continue card); the most recently engaged card
    // wins. Keys are unioned so a chain A~B~C resolves to a single entry.
    QList<Card> merged;
    QHash<QString, int> keyToIndex;
    merged.reserve(cards.size());
    for (Card &card : cards) {
        // §3: cards past expiresAtMs are stale; prune them.
        if (card.expiresAtMs > 0 && card.expiresAtMs <= QDateTime::currentMSecsSinceEpoch()) {
            continue;
        }

        // Dedup scope is (series, kind): a series may appear in more than one
        // kind row simultaneously (e.g. next + continue), but never twice in
        // the same row.
        const QStringList cardKeys = kindScopedKeys(card.kind, card.portableKeys);
        int existing = -1;
        for (const QString &key : cardKeys) {
            if (keyToIndex.contains(key)) {
                existing = keyToIndex.value(key);
                break;
            }
        }

        if (existing < 0) {
            const int newIndex = merged.size();
            for (const QString &key : cardKeys) {
                keyToIndex.insert(key, newIndex);
            }
            merged.append(std::move(card));
            continue;
        }

        Card &winner = merged[existing];
        const QStringList winnerKeys = kindScopedKeys(winner.kind, winner.portableKeys);
        if (card.lastEngagementAtMs > winner.lastEngagementAtMs) {
            winner = std::move(card);
        }
        // Keep the union of both cards' keys pointing at the winner.
        for (const QString &key : winnerKeys) {
            keyToIndex.insert(key, existing);
        }
        for (const QString &key : kindScopedKeys(winner.kind, winner.portableKeys)) {
            keyToIndex.insert(key, existing);
        }
    }

    std::sort(merged.begin(), merged.end(), [](const Card &a, const Card &b) {
        if (a.lastEngagementAtMs != b.lastEngagementAtMs) {
            return a.lastEngagementAtMs > b.lastEngagementAtMs;
        }
        // Deterministic tie-break
        if (a.provider != b.provider) {
            return a.provider < b.provider;
        }
        return a.id < b.id;
    });

    beginResetModel();
    m_cards = merged;
    endResetModel();
    Q_EMIT countChanged();
}

void WatchNextFeedModel::loadFeedFile(const QString &path, const QString &provider, QList<Card> &out) const
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return; // Unreadable feed: skip it, keep the rest of the row alive.
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "WatchNextFeedModel: malformed feed" << path << ":" << parseError.errorString();
        return; // §4 rule 4: skip the file entirely, others survive.
    }
    parseFeedDocument(doc.object(), provider, out);
}

QStringList WatchNextFeedModel::kindScopedKeys(const QString &kind, const QStringList &portableKeys)
{
    // §5 (amended): dedup scope is (series, kind). An unknown/absent kind uses
    // an empty scope so such cards still dedup among themselves.
    QStringList keys;
    keys.reserve(portableKeys.size());
    for (const QString &key : portableKeys) {
        keys.append(kind + u':' + key);
    }
    return keys;
}

QStringList WatchNextFeedModel::computePortableKeys(const QString &provider, const QString &cardId, const QJsonObject &ids)
{
    // §3: portable external ids use the provider-prefixed form; every
    // namespace participates in dedup ("any matching key", §5).
    QStringList keys;
    for (auto it = ids.begin(); it != ids.end(); ++it) {
        const QString value = it.value().toString();
        if (!value.isEmpty()) {
            keys.append(it.key() + u':' + value);
        }
    }

    if (keys.isEmpty()) {
        // No portable id anywhere: fall back to per-feed identity. The card's
        // own id is the stable per-producer identity, so different producers
        // never merge together (dedup needs a shared portable id).
        keys.append(u"provider:"_s + provider + u':' + cardId);
    }
    return keys;
}
