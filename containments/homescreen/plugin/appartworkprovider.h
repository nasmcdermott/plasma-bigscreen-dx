// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QHash>
#include <QObject>
#include <QSet>
#include <QString>
#include <QVariantMap>
#include <QUrl>

class QFileSystemWatcher;
class QNetworkAccessManager;

/**
 * AppArtworkProvider - discovery and runtime overrides for application artwork.
 *
 * Applications can declare a manifest from their desktop entry:
 *
 *   X-Bigscreen-Artwork=file:///usr/share/myapp/artwork.json
 *
 * or update the same roles at runtime through the BigLauncher D-Bus service.
 * User overrides in the homescreen configuration remain a QML-level concern
 * and take precedence over this provider.
 */
class AppArtworkProvider : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int revision READ revision NOTIFY changed)

public:
    explicit AppArtworkProvider(QObject *parent = nullptr);
    ~AppArtworkProvider() override;

    static AppArtworkProvider *instance();

    int revision() const;

    Q_INVOKABLE QVariantMap artworkFor(const QString &storageId);
    Q_INVOKABLE void setRuntimeArtwork(const QString &appId, const QVariantMap &artwork);
    Q_INVOKABLE void clearRuntimeArtwork(const QString &appId);
    Q_INVOKABLE void reload();
    Q_INVOKABLE QString runtimeFilePath() const;

Q_SIGNALS:
    void changed();

private:
    struct ManifestCache {
        QUrl source;
        qint64 modifiedMs = -1;
        qint64 size = -1;
        QVariantMap artwork;
    };

    QString canonicalAppId(const QString &appId) const;
    QUrl manifestUrlFor(const QString &storageId) const;
    QVariantMap manifestArtworkFor(const QString &storageId, const QUrl &url);
    void requestRemoteManifest(const QString &storageId, const QUrl &url);
    void watchManifest(const QString &storageId, const QString &path);
    QVariantMap parseManifest(const QByteArray &data, const QUrl &baseUrl) const;
    void loadRuntime();
    bool saveRuntime() const;
    void bumpRevision();

    static QString cleanUri(const QVariant &value, const QUrl &baseUrl);
    static QVariantMap normalizeArtwork(const QVariantMap &raw, const QUrl &baseUrl);
    static QVariantMap normalizedRuntimeArtwork(const QVariantMap &flat);

    QVariantMap m_runtimeArtwork;
    QHash<QString, ManifestCache> m_manifestCache;
    QHash<QString, QUrl> m_remoteTried;
    QSet<QString> m_remotePending;
    QHash<QString, QSet<QString>> m_watchedStorageIds;
    QFileSystemWatcher *m_watcher = nullptr;
    QNetworkAccessManager *m_network = nullptr;
    int m_revision = 0;
};
