/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef WATCHNEXTFEEDMODEL_H
#define WATCHNEXTFEEDMODEL_H

#include <QAbstractListModel>
#include <QFileSystemWatcher>
#include <QJsonObject>
#include <QList>
#include <QTimer>

/**
 * WatchNextFeedModel - the Bigscreen-side consumer of the "Watch-Next Feed"
 * spec (see the producer's docs/universal-recommendations-design.md).
 *
 * It implements the drop-directory transport: producers write one JSON feed
 * document per provider into ~/.local/state/watch-next/<provider>.json, this
 * model watches the directory (QFileSystemWatcher), parses each document
 * leniently and merges them into a single Android-TV-home-style row of cards,
 * ordered by recency of engagement.
 *
 * Per the spec's consumer contract:
 *  - unknown fields and unknown `kind` values are non-fatal;
 *  - a malformed document or card is skipped, never crashing the row;
 *  - cross-feed dedup is the consumer's job: two cards sharing a portable id
 *    (ids.imdb/tmdb/tvdb, episode-discriminated) are the same title, the card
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
     * Replays the card's deepLink through the platform's URI handlers
     * (KIO/xdg-open). This is the spec's whole "open that service's content"
     * mechanism: the consumer does no link resolution itself.
     */
    Q_INVOKABLE void openDeepLink(int index);

    enum Roles {
        CardIdRole = Qt::UserRole + 1,
        KindRole,
        TypeRole,
        TitleRole,
        SubtitleRole,
        PosterRole,
        ThumbRole,
        PositionMsRole,
        DurationMsRole,
        ProgressRole,
        LastEngagementAtMsRole,
        DeepLinkRole,
        ProviderRole,
        IdsRole,
        SeriesRole,
        EpisodeRole
    };

Q_SIGNALS:
    void countChanged();

private:
    struct Card {
        QString provider; // name of the feed file that produced this card
        QJsonObject json; // full card object, so unknown fields survive
        // Commonly used fields pre-extracted for cheap role access:
        QString id;
        QString kind;
        QString type;
        QString title;
        QString subtitle;
        QString poster;
        QString thumb;
        QString deepLink;
        qint64 positionMs = -1;
        qint64 durationMs = -1;
        qint64 lastEngagementAtMs = 0;
        QVariantMap ids;
        QJsonObject series;
        QJsonObject episode;
        // Cross-feed dedup key (see class comment)
        QString dedupKey;
    };

    QString feedDirectoryPath() const;
    void scheduleRefresh();
    void loadFeedFile(const QString &path, const QString &provider, QList<Card> &out) const;
    static QString computeDedupKey(const QString &provider, const QString &cardId, const QJsonObject &ids, const QString &type, const QJsonObject &episode);
    static QString portableId(const QJsonObject &ids, const QStringList &namespaces);

    QFileSystemWatcher *m_watcher = nullptr;
    QTimer m_debounce;
    QList<Card> m_cards;
};

#endif // WATCHNEXTFEEDMODEL_H
