/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef WATCHNEXTFEEDMODEL_H
#define WATCHNEXTFEEDMODEL_H

#include <QAbstractListModel>
#include <QFileSystemWatcher>
#include <KDNSSD/RemoteService>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QNetworkAccessManager>
#include <QSet>
#include <QTimer>
#include <QUrl>

namespace KDNSSD {
class ServiceBrowser;
}

/**
 * WatchNextFeedModel - the Bigscreen-side consumer of the "Watch-Next Feed"
 * spec (see the producer's docs/universal-recommendations-design.md).
 *
 * It implements two of the spec's transports:
 *
 *  - Drop directory (§1.1): producers write one JSON feed document per
 *    provider into ~/.local/state/watch-next/<slug>.json; this model watches
 *    the directory (QFileSystemWatcher) and re-parses on change.
 *  - HTTP (§1.2): configured feed URLs are re-fetched periodically
 *    (setHttpFeedUrls; the reference consumer wires this to config and, in
 *    M2, to mDNS browse results). Off unless URLs are configured.
 *
 * All feeds are parsed leniently and merged into a single
 * Android-TV-home-style row of cards, ordered by recency of engagement.
 *
 * Per the spec's consumer contract (§1.1, §4, §5):
 *  - unknown fields and unknown `kind`/`type` values are non-fatal;
 *  - a malformed document or card is skipped, never crashing the row;
 *  - dotfiles and files ending in `.tmp*` are invisible (atomic writes);
 *  - cards past their `expiresAtMs` are pruned;
 *  - cross-feed dedup is the consumer's job: two cards sharing any portable
 *    id key (ids.imdb/tmdb/tvdb/…, series-level) are the same title, the card
 *    with the most recent `lastEngagementAtMs` wins;
 *  - selection replays the card's `deepLink` URI (the platform's scheme
 *    handlers do the resolving).
 */
class WatchNextFeedModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    explicit WatchNextFeedModel(QObject *parent = nullptr);
    ~WatchNextFeedModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    void refresh();

    /**
     * HTTP feeds (spec §1.2): one GET {base}/v1/watch-next.json per URL,
     * re-fetched on a consumer-side poll interval. Empty list = HTTP disabled
     * (the default; the drop directory alone serves same-machine feeds).
     */
    void setHttpFeedUrls(const QList<QUrl> &urls);
    QList<QUrl> httpFeedUrls() const;

    /**
     * mDNS discovery (spec §1.3): browse _watchnext._tcp and feed discovered
     * URLs into the same HTTP pipeline. Complements the configured URLs;
     * discovery is on by default in the reference consumer.
     */
    void setMdnsDiscoveryEnabled(bool enabled);
    bool mdnsDiscoveryEnabled() const;

    /**
     * Replays the card's deepLink through the platform's URI handlers
     * (KIO/xdg-open). This is the spec's whole "open that service's content"
     * mechanism: the consumer does no link resolution itself.
     */
    Q_INVOKABLE void openDeepLink(int index);
    /**
     * Replays the deepLink of the card with the given card id. Views that
     * present this model through kind-filter proxies (the separate Watch Next
     * / "Next up for you" rows) use this instead of openDeepLink(index),
     * since their row indexes are proxy rows.
     */
    Q_INVOKABLE void openDeepLinkForCardId(const QString &cardId);

    enum Roles {
        CardIdRole = Qt::UserRole + 1,
        KindRole,
        TypeRole,
        TitleRole,
        SubtitleRole,
        PosterRole,
        ThumbRole,
        BackgroundRole,
        PositionMsRole,
        DurationMsRole,
        ProgressRole,
        LastEngagementAtMsRole,
        DeepLinkRole,
        ProviderRole,
        ProviderNameRole,
        IdsRole,
        SeriesRole,
        EpisodeRole,
        LogoRole,
        SummaryRole
    };

Q_SIGNALS:
    void countChanged();

private:
    struct Card {
        QString provider; // feed slug (the file that produced this card)
        QJsonObject json; // full card object, so unknown fields survive
        // Commonly used fields pre-extracted for cheap role access:
        QString id;
        QString kind;
        QString type;
        QString title;
        QString subtitle;
        QString poster;
        QString thumb;
        QString background;
        QString deepLink;
        QString providerName;
        // §4-lenient: producer-published logo art replacing the title text
        // under the card when present (text title stays the fallback).
        QString logo;
        // §3 synopsis for the hero band (§4-lenient — absent stays absent; the
        // hero shows it under the genre/episode subtitle when present).
        QString summary;
        // IMDb id for client-side genre/year enrichment (keyless Wikidata
        // lookup) when the producer's feed carries no descriptive metadata.
        QString imdbId;
        // Optional descriptive metadata (proposed spec addition; §4-lenient —
        // cards without them keep the provider-name/slug fallback):
        QStringList genres;
        int releaseYear = 0;
        qint64 positionMs = -1;
        qint64 durationMs = -1;
        qint64 lastEngagementAtMs = 0;
        qint64 expiresAtMs = 0;
        QVariantMap ids;
        QJsonObject series;
        QJsonObject episode;
        // Cross-feed dedup keys: one "namespace:value" portable id per entry,
        // or a single per-feed fallback (see class comment).
        QStringList portableKeys;

        bool operator==(const Card &other) const = default;
    };

    QString feedDirectoryPath() const;
    void scheduleRefresh();
    void loadFeedFile(const QString &path, const QString &provider, QList<Card> &out) const;
    static QStringList computePortableKeys(const QString &provider, const QString &cardId, const QJsonObject &ids);
    static void composeMetaSubtitle(Card &card);
    static QStringList kindScopedKeys(const QString &kind, const QStringList &portableKeys);

    QFileSystemWatcher *m_watcher = nullptr;
    QTimer m_debounce;
    // Periodic fallback refresh (watch-drift safety net). A publish swaps the
    // feed file via rename, which silently retires the old file watch; the
    // directory watch catches that swap, but if the watcher itself ever misses
    // an event the row would stay stale until the next publish. The poll keeps
    // the row fresh regardless; refresh() skips the reset when nothing changed.
    QTimer m_poll;
    QList<Card> m_cards;

    // Client-side genre/year enrichment (keyless Wikidata SPARQL). Only
    // fills cards that carry an IMDb id and no producer-provided metadata.
    void scheduleMetaEnrichment();
    void loadMetaCache();
    void saveMetaCache();
    QString metaCachePath() const;
    void fetchMissingMeta(const QStringList &imdbIds);
    struct Meta { QStringList genres; int year = 0; QString logo; }; // Wikidata-enriched
    QHash<QString, Meta> m_metaCache; // imdbId → Meta
    QSet<QString> m_metaInFlight;
    bool m_metaDirty = false;

    // HTTP transport (spec §1.2)
    QNetworkAccessManager *m_http = nullptr;
    QList<QUrl> m_configFeedUrls;  // from config (HomeScreen)
    QList<QUrl> m_httpFeedUrls;    // config ∪ mDNS, the active fetch list
    QHash<QString, qint64> m_httpLastFetchMs; // per feed URL
    QTimer m_httpPollTimer;
    int m_httpFetchesInFlight = 0;

    // mDNS discovery (spec §1.3)
    KDNSSD::ServiceBrowser *m_mdnsBrowser = nullptr;
    QHash<QString, QUrl> m_mdnsFeedUrls; // "serviceName" → feed URL
    // Provider slug → feed display name (§1.3 TXT name=). Cards that carry no
    // per-card provider.name inherit their feed's display name, so a minimal
    // third-party producer still produces labelled cards.
    QHash<QString, QString> m_feedDisplayNames;

    void rebuildHttpFeedUrls();
    void handleMdnsService(KDNSSD::RemoteService::Ptr service);

    void scheduleHttpFetches(bool force = false);
    void fetchHttpFeed(const QUrl &feedUrl);
    void loadFeedPayload(const QByteArray &payload, const QString &provider, QList<Card> &out) const;
    void parseFeedDocument(const QJsonObject &root, const QString &provider, QList<Card> &out) const;
    static QString httpProviderSlug(const QUrl &feedUrl);

    // Last successfully fetched document per HTTP feed URL (provider slug → cards)
    QHash<QString, QList<Card>> m_httpCards;
};

#endif // WATCHNEXTFEEDMODEL_H
