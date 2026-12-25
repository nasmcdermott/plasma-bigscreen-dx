// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "appartworkprovider.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSaveFile>
#include <QStandardPaths>

#include <KService>

namespace {
constexpr qint64 MaxManifestBytes = 512 * 1024;

QString desktopPropertyName()
{
    return QStringLiteral("X-Bigscreen-Artwork");
}
}

AppArtworkProvider::AppArtworkProvider(QObject *parent)
    : QObject(parent)
    , m_watcher(new QFileSystemWatcher(this))
    , m_network(new QNetworkAccessManager(this))
{
    loadRuntime();

    connect(m_watcher, &QFileSystemWatcher::fileChanged, this, [this](const QString &path) {
        const QSet<QString> ids = m_watchedStorageIds.value(path);
        for (const QString &id : ids) {
            m_manifestCache.remove(id);
        }
        bumpRevision();
    });
}

AppArtworkProvider::~AppArtworkProvider() = default;

AppArtworkProvider *AppArtworkProvider::instance()
{
    static AppArtworkProvider *s_self = nullptr;
    if (!s_self) {
        s_self = new AppArtworkProvider;
    }
    return s_self;
}

int AppArtworkProvider::revision() const
{
    return m_revision;
}

QString AppArtworkProvider::runtimeFilePath() const
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (base.isEmpty()) {
        base = QDir::homePath() + QStringLiteral("/.local/share");
    }
    return base + QStringLiteral("/bigscreen-dx/artwork/runtime.json");
}

QString AppArtworkProvider::canonicalAppId(const QString &appId) const
{
    QString id = appId.trimmed();
    if (id.startsWith(QLatin1String("applications:"))) {
        id.remove(0, 13);
    }
    if (id.isEmpty()) {
        return {};
    }

    if (const KService::Ptr service = KService::serviceByStorageId(id)) {
        return service->storageId();
    }
    if (!id.endsWith(QLatin1String(".desktop"))) {
        id += QStringLiteral(".desktop");
    }
    return id;
}

QString AppArtworkProvider::cleanUri(const QVariant &value, const QUrl &baseUrl)
{
    if (!value.isValid() || value.isNull()) {
        return {};
    }
    const QString text = value.toString().trimmed();
    if (text.isEmpty()) {
        return {};
    }

    QUrl url;
    if (QDir::isAbsolutePath(text)) {
        url = QUrl::fromLocalFile(text);
    } else {
        url = QUrl(text);
        if (url.isRelative()) {
            if (!baseUrl.isValid() || baseUrl.isEmpty()) {
                return {};
            }
            url = baseUrl.resolved(url);
        }
    }

    if (!url.isValid() || url.isEmpty()) {
        return {};
    }
    const QString scheme = url.scheme().toLower();
    if (scheme != QLatin1String("file")
        && scheme != QLatin1String("http")
        && scheme != QLatin1String("https")) {
        return {};
    }
    return url.toString(QUrl::FullyEncoded);
}

QVariantMap AppArtworkProvider::normalizeArtwork(const QVariantMap &raw, const QUrl &baseUrl)
{
    QVariantMap normalized;
    auto put = [&normalized, &baseUrl](const QString &key, const QVariant &value) {
        const QString uri = cleanUri(value, baseUrl);
        if (!uri.isEmpty()) {
            normalized.insert(key, uri);
        }
    };

    put(QStringLiteral("background"), raw.value(QStringLiteral("background")));
    if (!raw.contains(QStringLiteral("background"))) {
        // Accept the legacy/short role name from app manifests too.
        put(QStringLiteral("background"), raw.value(QStringLiteral("hero")));
    }
    put(QStringLiteral("logo"), raw.value(QStringLiteral("logo")));

    const QVariant tileValue = raw.value(QStringLiteral("tile"));
    if (tileValue.canConvert<QVariantMap>()) {
        const QVariantMap tile = tileValue.toMap();
        put(QStringLiteral("tileLandscape"), tile.value(QStringLiteral("landscape")));
        put(QStringLiteral("tilePortrait"), tile.value(QStringLiteral("portrait")));
    } else if (tileValue.isValid() && !tileValue.toString().trimmed().isEmpty()) {
        put(QStringLiteral("tileLandscape"), tileValue);
    }

    // Also accept flat role names (the provider exposes this shape to QML).
    if (raw.contains(QStringLiteral("tileLandscape"))) {
        put(QStringLiteral("tileLandscape"), raw.value(QStringLiteral("tileLandscape")));
    }
    if (raw.contains(QStringLiteral("tilePortrait"))) {
        put(QStringLiteral("tilePortrait"), raw.value(QStringLiteral("tilePortrait")));
    }

    return normalized;
}

QVariantMap AppArtworkProvider::normalizedRuntimeArtwork(const QVariantMap &flat)
{
    return normalizeArtwork(flat, QUrl());
}

void AppArtworkProvider::loadRuntime()
{
    m_runtimeArtwork.clear();
    QFile file(runtimeFilePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }

    const QByteArray data = file.readAll();
    if (data.size() > MaxManifestBytes) {
        qWarning() << "AppArtworkProvider: runtime artwork file too large:" << runtimeFilePath();
        return;
    }

    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        qWarning() << "AppArtworkProvider: ignoring malformed runtime artwork:" << error.errorString();
        return;
    }

    const QJsonObject apps = document.object().value(QStringLiteral("apps")).toObject();
    for (auto it = apps.constBegin(); it != apps.constEnd(); ++it) {
        const QVariantMap artwork = normalizedRuntimeArtwork(it.value().toObject().toVariantMap());
        if (artwork.isEmpty()) {
            continue;
        }
        const QString id = canonicalAppId(it.key());
        if (!id.isEmpty()) {
            m_runtimeArtwork.insert(id, artwork);
        }
    }
}

bool AppArtworkProvider::saveRuntime() const
{
    const QString path = runtimeFilePath();
    const QString directory = QFileInfo(path).absolutePath();
    if (!QDir().mkpath(directory)) {
        qWarning() << "AppArtworkProvider: cannot create runtime artwork directory:" << directory;
        return false;
    }

    QJsonObject apps;
    for (auto it = m_runtimeArtwork.constBegin(); it != m_runtimeArtwork.constEnd(); ++it) {
        const QVariantMap artwork = normalizedRuntimeArtwork(it.value().toMap());
        if (artwork.isEmpty()) {
            continue;
        }

        QJsonObject app;
        if (artwork.contains(QStringLiteral("background"))) {
            app.insert(QStringLiteral("background"), artwork.value(QStringLiteral("background")).toString());
        }
        if (artwork.contains(QStringLiteral("logo"))) {
            app.insert(QStringLiteral("logo"), artwork.value(QStringLiteral("logo")).toString());
        }

        QJsonObject tile;
        if (artwork.contains(QStringLiteral("tileLandscape"))) {
            tile.insert(QStringLiteral("landscape"), artwork.value(QStringLiteral("tileLandscape")).toString());
        }
        if (artwork.contains(QStringLiteral("tilePortrait"))) {
            tile.insert(QStringLiteral("portrait"), artwork.value(QStringLiteral("tilePortrait")).toString());
        }
        if (!tile.isEmpty()) {
            app.insert(QStringLiteral("tile"), tile);
        }
        if (!app.isEmpty()) {
            apps.insert(it.key(), app);
        }
    }

    QJsonObject root;
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("apps"), apps);

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "AppArtworkProvider: cannot write runtime artwork:" << path;
        return false;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
    if (!file.commit()) {
        qWarning() << "AppArtworkProvider: cannot commit runtime artwork:" << path;
        return false;
    }
    return true;
}

void AppArtworkProvider::setRuntimeArtwork(const QString &appId, const QVariantMap &artwork)
{
    const QString id = canonicalAppId(appId);
    if (id.isEmpty()) {
        return;
    }

    const QVariantMap normalized = normalizedRuntimeArtwork(artwork);
    if (normalized.isEmpty()) {
        m_runtimeArtwork.remove(id);
    } else {
        m_runtimeArtwork.insert(id, normalized);
    }
    saveRuntime();
    bumpRevision();
}

void AppArtworkProvider::clearRuntimeArtwork(const QString &appId)
{
    const QString id = canonicalAppId(appId);
    if (id.isEmpty() || !m_runtimeArtwork.contains(id)) {
        return;
    }
    m_runtimeArtwork.remove(id);
    saveRuntime();
    bumpRevision();
}

void AppArtworkProvider::reload()
{
    m_manifestCache.clear();
    m_remoteTried.clear();
    m_watchedStorageIds.clear();
    if (m_watcher) {
        const QStringList files = m_watcher->files();
        if (!files.isEmpty()) {
            m_watcher->removePaths(files);
        }
    }
    loadRuntime();
    bumpRevision();
}

QUrl AppArtworkProvider::manifestUrlFor(const QString &storageId) const
{
    const KService::Ptr service = KService::serviceByStorageId(storageId);
    if (!service) {
        return {};
    }

    const QString raw = service->property<QString>(desktopPropertyName()).trimmed();
    if (raw.isEmpty()) {
        return {};
    }

    QUrl url;
    if (QDir::isAbsolutePath(raw)) {
        url = QUrl::fromLocalFile(raw);
    } else {
        url = QUrl(raw);
    }
    if (!url.isValid() || url.isRelative() || url.isEmpty()) {
        return {};
    }
    const QString scheme = url.scheme().toLower();
    if (scheme != QLatin1String("file")
        && scheme != QLatin1String("http")
        && scheme != QLatin1String("https")) {
        return {};
    }
    return url;
}

QVariantMap AppArtworkProvider::parseManifest(const QByteArray &data, const QUrl &baseUrl) const
{
    if (data.isEmpty() || data.size() > MaxManifestBytes) {
        return {};
    }

    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        return {};
    }
    return normalizeArtwork(document.object().toVariantMap(), baseUrl);
}

void AppArtworkProvider::watchManifest(const QString &storageId, const QString &path)
{
    if (path.isEmpty()) {
        return;
    }
    m_watchedStorageIds[path].insert(storageId);
    if (m_watcher && !m_watcher->files().contains(path)) {
        m_watcher->addPath(path);
    }
}

void AppArtworkProvider::requestRemoteManifest(const QString &storageId, const QUrl &url)
{
    if (!m_network || m_remotePending.contains(storageId) || m_remoteTried.value(storageId) == url) {
        return;
    }

    m_remoteTried.insert(storageId, url);
    m_remotePending.insert(storageId);

    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    QNetworkReply *reply = m_network->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, storageId, url]() {
        m_remotePending.remove(storageId);
        if (reply->error() == QNetworkReply::NoError) {
            const QByteArray data = reply->readAll();
            if (data.size() <= MaxManifestBytes) {
                const QVariantMap artwork = parseManifest(data, url);
                if (!artwork.isEmpty()) {
                    ManifestCache cache;
                    cache.source = url;
                    cache.artwork = artwork;
                    m_manifestCache.insert(storageId, cache);
                    bumpRevision();
                }
            }
        }
        reply->deleteLater();
    });
}

QVariantMap AppArtworkProvider::manifestArtworkFor(const QString &storageId, const QUrl &url)
{
    if (url.isLocalFile()) {
        const QString path = url.toLocalFile();
        const QFileInfo info(path);
        if (!info.exists() || !info.isFile()) {
            return {};
        }

        const qint64 modifiedMs = info.lastModified().toMSecsSinceEpoch();
        const auto cached = m_manifestCache.constFind(storageId);
        if (cached != m_manifestCache.constEnd()
            && cached->source == url
            && cached->modifiedMs == modifiedMs
            && cached->size == info.size()) {
            return cached->artwork;
        }

        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            return {};
        }
        const QByteArray data = file.readAll();
        const QVariantMap artwork = parseManifest(data, url);

        ManifestCache cache;
        cache.source = url;
        cache.modifiedMs = modifiedMs;
        cache.size = info.size();
        cache.artwork = artwork;
        m_manifestCache.insert(storageId, cache);
        watchManifest(storageId, path);
        return artwork;
    }

    const auto cached = m_manifestCache.constFind(storageId);
    if (cached != m_manifestCache.constEnd() && cached->source == url) {
        return cached->artwork;
    }
    requestRemoteManifest(storageId, url);
    return {};
}

QVariantMap AppArtworkProvider::artworkFor(const QString &storageId)
{
    const QString id = canonicalAppId(storageId);
    if (id.isEmpty()) {
        return {};
    }

    QVariantMap artwork = m_runtimeArtwork.value(id).toMap();

    const QUrl manifestUrl = manifestUrlFor(id);
    if (manifestUrl.isValid()) {
        const QVariantMap manifest = manifestArtworkFor(id, manifestUrl);
        for (auto it = manifest.constBegin(); it != manifest.constEnd(); ++it) {
            if (!artwork.contains(it.key())) {
                artwork.insert(it.key(), it.value());
            }
        }
    }
    return artwork;
}

void AppArtworkProvider::bumpRevision()
{
    ++m_revision;
    Q_EMIT changed();
}
