/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "watchnextfeedmodel.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSet>
#include <QStandardPaths>
#include <QUrl>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace {
// The drop-directory transport location, per the spec's discovery section.
inline QString watchNextDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) + u"/watch-next"_s;
}

// Required card fields per the spec. Anything else is optional and may be
// absent; unknown fields of any name are ignored (forward compatibility).
inline bool hasRequiredFields(const QJsonObject &card)
{
    return !card.value("id"_L1).toString().isEmpty() && !card.value("kind"_L1).toString().isEmpty()
        && !card.value("type"_L1).toString().isEmpty() && !card.value("title"_L1).toString().isEmpty()
        && !card.value("deepLink"_L1).toString().isEmpty();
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

    refresh();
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
    roles[PositionMsRole] = "positionMs";
    roles[DurationMsRole] = "durationMs";
    roles[ProgressRole] = "progress";
    roles[LastEngagementAtMsRole] = "lastEngagementAtMs";
    roles[DeepLinkRole] = "deepLink";
    roles[ProviderRole] = "provider";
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
    case PositionMsRole:
        return card.positionMs;
    case DurationMsRole:
        return card.durationMs;
    case ProgressRole:
        return (card.durationMs > 0) ? qBound(0.0, double(card.positionMs) / double(card.durationMs), 1.0) : 0.0;
    case LastEngagementAtMsRole:
        return card.lastEngagementAtMs;
    case DeepLinkRole:
        return card.deepLink;
    case ProviderRole:
        return card.provider;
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

void WatchNextFeedModel::scheduleRefresh()
{
    m_debounce.start();
}

void WatchNextFeedModel::refresh()
{
    const QString dir = watchNextDir();

    // Track both the directory and every current feed file so content edits
    // (a producer rewriting nuvio.json in place) are seen as well as
    // additions/removals. Producers are expected to write atomically
    // (temp + rename); either way the directory watch catches the swap.
    const QFileInfoList entries = QDir(dir).entryInfoList({u"*.json"_s}, QDir::Files, QDir::Name);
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

    // Cross-feed dedup, consumer-side per the spec: cards sharing a portable
    // id are the same title; the most recently engaged card wins the row.
    // Order of the final row: most recent engagement first.
    QHash<QString, Card> best;
    for (const Card &card : cards) {
        const Card *other = best.constFind(card.dedupKey) == best.constEnd() ? nullptr : &best[card.dedupKey];
        if (!other || card.lastEngagementAtMs > other->lastEngagementAtMs) {
            best.insert(card.dedupKey, card);
        }
    }

    QList<Card> merged = best.values();
    std::sort(merged.begin(), merged.end(), [](const Card &a, const Card &b) {
        return a.lastEngagementAtMs > b.lastEngagementAtMs;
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
        return;
    }

    const QJsonObject root = doc.object();
    // Only consume documents that identify themselves as watch-next feeds;
    // foreign files that happen to end in .json are ignored silently.
    if (root.value("spec"_L1).toString() != u"watch-next"_s) {
        return;
    }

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
            continue; // Missing required fields: skip the card, not the feed.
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

        if (obj.value("artwork"_L1).isObject()) {
            const QJsonObject artwork = obj.value("artwork"_L1).toObject();
            card.poster = artwork.value("poster"_L1).toString();
            card.thumb = artwork.value("thumb"_L1).toString();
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

        // Build a human subtitle. Spec sub-objects are intentionally loose
        // here (the exact field spellings are the producer's stage-4
        // concern); accept the common spellings and degrade gracefully.
        QString subtitle;
        if (card.type == u"episode"_s) {
            const int season = card.episode.value("season"_L1).toInt();
            const int number = card.episode.value("number"_L1).toInt();
            const QString epTitle = card.episode.value("title"_L1).toString();
            const QString seriesTitle = card.series.value("title"_L1).toString();
            if (season > 0 && number > 0) {
                subtitle = u"S%1 E%2"_s.arg(season).arg(number);
            }
            if (!epTitle.isEmpty()) {
                subtitle += subtitle.isEmpty() ? epTitle : u" \u00b7 " + epTitle;
            }
            const QString separator = u" \u00b7 "_s;
            if (!seriesTitle.isEmpty()) {
                card.subtitle = subtitle.isEmpty() ? seriesTitle : seriesTitle + separator + subtitle;
            } else if (!subtitle.isEmpty()) {
                card.subtitle = subtitle;
            }
        }
        card.dedupKey = computeDedupKey(provider, card.id, obj.value("ids"_L1).toObject(), card.type, card.episode);

        out.append(std::move(card));
    }
}

QString WatchNextFeedModel::portableId(const QJsonObject &ids, const QStringList &namespaces)
{
    for (const QString &ns : namespaces) {
        const QString value = ids.value(ns).toString();
        if (!value.isEmpty()) {
            return ns + u':' + value;
        }
    }
    return {};
}

QString WatchNextFeedModel::computeDedupKey(const QString &provider, const QString &cardId, const QJsonObject &ids, const QString &type, const QJsonObject &episode)
{
    // Portable external ids use the provider://id form (Plex's vocabulary).
    // Prefer the stable public namespaces; the first hit wins.
    QString key = portableId(ids, {u"imdb"_s, u"tmdb"_s, u"tvdb"_s});

    // Episodes of the same series share the series' portable id, so the
    // episode position must be part of the key or every episode would dedup
    // into one card. Mirrors the spec's example id shape: tt…:S02E05.
    if (!key.isEmpty() && type == u"episode"_s) {
        const int season = episode.value("season"_L1).toInt();
        const int number = episode.value("number"_L1).toInt();
        if (season > 0 && number > 0) {
            key += u":S%1E%2"_s.arg(season).arg(number);
        }
    }

    if (key.isEmpty()) {
        // No portable id anywhere: fall back to per-feed identity. The card's
        // own id is the stable per-producer identity, so different producers
        // never merge together (per the spec, dedup needs a shared portable id).
        key = u"provider:"_s + provider + u':' + cardId;
    }
    return key;
}
