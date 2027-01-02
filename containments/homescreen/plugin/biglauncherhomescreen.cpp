/*
    SPDX-FileCopyrightText: 2021 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "biglauncherhomescreen.h"
#include "appartworkprovider.h"
#include "applicationlistmodel.h"
#include "favslistmodel.h"
#include "parentalcontrol.h"
#include "shortcuts.h"
#include "watchnextfeedmodel.h"
#include "watchnextkindfiltermodel.h"

#include <QUrl>

#include <QProcess>
#include <QLocalSocket>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QQmlEngine>
#include <QQmlContext>
#include <sessionmanagement.h>

#include <QDBusConnection>
#include <QDBusMessage>
#include <QCoreApplication>

#include <KPluginMetaData>
#include <Plasma/PluginLoader>

static QObject *favsManagerSingletonProvider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(scriptEngine);

    //singleton managed internally, qml should never delete it
    engine->setObjectOwnership(FavsManager::instance(), QQmlEngine::CppOwnership);
    return FavsManager::instance();
}

static QObject *shortcutsSingletonProvider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(scriptEngine);

    //singleton managed internally, qml should never delete it
    engine->setObjectOwnership(Shortcuts::instance(), QQmlEngine::CppOwnership);
    return Shortcuts::instance();
}

static QObject *parentalControlSingletonProvider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(scriptEngine);

    //singleton managed internally, qml should never delete it
    engine->setObjectOwnership(ParentalControl::instance(), QQmlEngine::CppOwnership);
    return ParentalControl::instance();
}

static QObject *dbusSingletonProvider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(scriptEngine);

    engine->setObjectOwnership(BigLauncherDbusAdapterInterface::instance(), QQmlEngine::CppOwnership);
    return BigLauncherDbusAdapterInterface::instance();
}

static QObject *appArtworkSingletonProvider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(scriptEngine);

    engine->setObjectOwnership(AppArtworkProvider::instance(), QQmlEngine::CppOwnership);
    return AppArtworkProvider::instance();
}

HomeScreen::HomeScreen(QObject *parent, const KPluginMetaData &data, const QVariantList &args)
    : Plasma::Containment(parent, data, args)
    , m_applicationListModel(new ApplicationListSearchModel(this, new ApplicationListModel(this)))
    , m_session(new SessionManagement(this))
    , m_favsListModel(new FavsListModel(FavsManager::instance(), this))
    , m_watchNextModel(new WatchNextFeedModel(this))
    // Kind-split views for the row layout (Android TV home convention):
    // "Watch Next" = continue/new/watchlist, "Next up for you" = next.
    , m_watchNextRowModel(new WatchNextKindFilterModel(this))
    , m_nextUpModel(new WatchNextKindFilterModel(this))
{
    m_watchNextRowModel->setSourceModel(m_watchNextModel);
    m_watchNextRowModel->setKind(QStringLiteral("next"));
    m_watchNextRowModel->setExclude(true);
    m_nextUpModel->setSourceModel(m_watchNextModel);
    m_nextUpModel->setKind(QStringLiteral("next"));
    m_nextUpModel->setExclude(false);

    // Initialize DBus adapter with configuration
    const KConfigGroup generalConfig = config().group(QStringLiteral("General"));
    BigLauncherDbusAdapterInterface::instance()->init(generalConfig);

    // Watch-Next HTTP feeds (spec §1.2): whitespace-separated feed URLs from
    // config. Empty by default — same-machine producers come through the
    // drop-directory transport; this is for cross-machine/hosted feeds.
    const QStringList httpFeeds = generalConfig.readEntry("watchNextHttpFeeds", QString())
                                      .simplified()
                                      .split(QLatin1Char(' '), Qt::SkipEmptyParts);
    QList<QUrl> httpFeedUrls;
    for (const QString &feed : httpFeeds) {
        const QUrl url = QUrl::fromUserInput(feed);
        if (url.isValid()) {
            httpFeedUrls.append(url);
        }
    }
    m_watchNextModel->setHttpFeedUrls(httpFeedUrls);
    // mDNS discovery of cross-machine producers (spec §1.3) is on by default.
    m_watchNextModel->setMdnsDiscoveryEnabled(generalConfig.readEntry("watchNextMdnsDiscovery", true));

    const char *uri = "org.kde.private.biglauncher";
    qmlRegisterSingletonType<Shortcuts>(uri, 1, 0, "Shortcuts", shortcutsSingletonProvider);
    qmlRegisterSingletonType<ParentalControl>(uri, 1, 0, "ParentalControl", parentalControlSingletonProvider);
    qmlRegisterSingletonType<FavsManager>(uri, 1, 0, "FavsManager", favsManagerSingletonProvider);
    qmlRegisterSingletonType<BigLauncherDbusAdapterInterface>(uri, 1, 0, "BigLauncherDbusAdapterInterface", dbusSingletonProvider);
    qmlRegisterSingletonType<AppArtworkProvider>(uri, 1, 0, "AppArtwork", appArtworkSingletonProvider);
    qmlRegisterUncreatableType<ApplicationListModel>(uri, 1, 0, "ApplicationListModel", QStringLiteral("Cannot create an item of type ApplicationListModel"));
    qmlRegisterUncreatableType<ApplicationListSearchModel>(uri,
                                                           1,
                                                           0,
                                                           "ApplicationListSearchModel",
                                                           QStringLiteral("Cannot create an item of type ApplicationListSearchModel"));
    qmlRegisterUncreatableType<FavsListModel>(uri, 1, 0, "FavsListModel", QStringLiteral("Cannot create an item of type FavsListModel"));
    qmlRegisterUncreatableType<WatchNextFeedModel>(uri, 1, 0, "WatchNextFeedModel", QStringLiteral("Cannot create an item of type WatchNextFeedModel"));
    qmlRegisterUncreatableType<WatchNextKindFilterModel>(uri, 1, 0, "WatchNextKindFilterModel", QStringLiteral("Cannot create an item of type WatchNextKindFilterModel"));

    setHasConfigurationInterface(true);
}

HomeScreen::~HomeScreen()
{
}

ApplicationListSearchModel *HomeScreen::applicationListModel() const
{
    return m_applicationListModel;
}

FavsListModel *HomeScreen::favsListModel() const
{
    return m_favsListModel;
}

WatchNextFeedModel *HomeScreen::watchNextModel() const
{
    return m_watchNextModel;
}

WatchNextKindFilterModel *HomeScreen::watchNextRowModel() const
{
    return m_watchNextRowModel;
}

WatchNextKindFilterModel *HomeScreen::nextUpModel() const
{
    return m_nextUpModel;
}

bool HomeScreen::launchpadActive() const
{
    return m_launchpadProcess != nullptr;
}

void HomeScreen::openSettings(QString module)
{
    Q_EMIT minimizeAllTasksRequested();

    if (module.isEmpty()) {
        executeCommand(QStringLiteral("plasma-bigscreen-settings"));
    } else {
        executeCommand(QStringLiteral("plasma-bigscreen-settings -m ") + module);
    }
}

namespace
{
QString findLaunchpadHostExecutable()
{
    const QString name = QStringLiteral("plasma-bigscreen-launchpad-host");
    const QString inPath = QStandardPaths::findExecutable(name);
    if (!inPath.isEmpty()) {
        return inPath;
    }

    const QStringList pluginPaths = qEnvironmentVariable("QT_PLUGIN_PATH").split(QLatin1Char(':'), Qt::SkipEmptyParts);
    for (const QString &dir : pluginPaths) {
        const QString candidate = QDir(dir).filePath(name);
        if (QFileInfo(candidate).isExecutable()) {
            return candidate;
        }
    }

    const QDir appDir(QCoreApplication::applicationDirPath());
    const QStringList candidates = {
        appDir.filePath(name),
        appDir.filePath(QStringLiteral("../bin/") + name),
    };
    for (const QString &candidate : candidates) {
        if (QFileInfo(candidate).isExecutable()) {
            return candidate;
        }
    }
    return {};
}
}

bool HomeScreen::openLaunchpad(const QString &pluginId)
{
    if (pluginId.isEmpty()) {
        return false;
    }

    // A running host is single-instance per launcher and toggles over its
    // local socket; no extra probe process is needed.
    if (m_launchpadProcess && m_launchpadPluginId == pluginId) {
        QLocalSocket socket;
        socket.connectToServer(QStringLiteral("plasma-bigscreen-launchpad-host-") + pluginId);
        if (socket.waitForConnected(200)) {
            socket.write("toggle\n");
            socket.flush();
            socket.waitForBytesWritten(200);
            return true;
        }
        closeLaunchpad();
    }

    if (m_launchpadProcess) {
        closeLaunchpad();
    }

    // Only accept known installed Plasma applets; this also makes an old
    // desktop-file storageId from earlier settings fall back to built-in search.
    bool knownApplet = m_validatedLaunchpads.contains(pluginId);
    if (!knownApplet && !pluginId.contains(QLatin1Char('/'))) {
        // Scripted user-installed plasmoids are not always reported by the
        // binary plugin scan; accept a valid plasmoid package directory too.
        const QStringList dataDirs = QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation);
        for (const QString &dataDir : dataDirs) {
            const QString metadataFile = QDir(dataDir).filePath(QStringLiteral("plasma/plasmoids/") + pluginId + QStringLiteral("/metadata.json"));
            if (!QFileInfo::exists(metadataFile)) {
                continue;
            }
            const KPluginMetaData metaData = KPluginMetaData::fromJsonFile(metadataFile);
            if (metaData.isValid() && metaData.pluginId() == pluginId) {
                knownApplet = true;
                break;
            }
        }
    }
    if (!knownApplet) {
        const QList<KPluginMetaData> applets = Plasma::PluginLoader::self()->listAppletMetaData(QString());
        for (const KPluginMetaData &metaData : applets) {
            if (metaData.pluginId() == pluginId) {
                knownApplet = true;
                break;
            }
        }
    }
    if (!knownApplet) {
        return false;
    }
    m_validatedLaunchpads.insert(pluginId);

    const QString host = findLaunchpadHostExecutable();
    if (host.isEmpty()) {
        qWarning() << "plasma-bigscreen-launchpad-host not found";
        return false;
    }

    auto *process = new QProcess(this);
    m_launchpadProcess = process;
    m_launchpadPluginId = pluginId;
    auto finish = [this, process]() {
        if (m_launchpadProcess != process) {
            return;
        }
        m_launchpadProcess = nullptr;
        m_launchpadPluginId.clear();
        process->deleteLater();
        Q_EMIT launchpadActiveChanged();
    };
    connect(process, &QProcess::finished, this, [finish](int, QProcess::ExitStatus) {
        finish();
    });
    connect(process, &QProcess::errorOccurred, this, [finish](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            finish();
        }
    });
    process->start(host, QStringList{pluginId});
    Q_EMIT launchpadActiveChanged();
    return true;
}

void HomeScreen::closeLaunchpad()
{
    if (!m_launchpadProcess) {
        return;
    }
    QProcess *process = m_launchpadProcess;
    process->terminate();
    if (!process->waitForFinished(300)) {
        process->kill();
        process->waitForFinished(200);
    }
}

void HomeScreen::openSearch()
{
    Q_EMIT openSearchRequested();
}

void HomeScreen::openTasks()
{
    Q_EMIT openTasksRequested();
}

void HomeScreen::openHomeOverlay()
{
    Q_EMIT openHomeOverlayRequested();
}

void HomeScreen::toggleLauncherGrid()
{
    Q_EMIT toggleLauncherGridRequested();
}

void HomeScreen::emitHomeOverlayOpenedSignal()
{
    Q_EMIT homeOverlayOpened();
}

void HomeScreen::showOSD(const QString &text, const QString &iconName)
{
    QDBusMessage msg = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"),
                                                      QStringLiteral("/org/kde/osdService"),
                                                      QStringLiteral("org.kde.osdService"),
                                                      QStringLiteral("showText"));

    msg.setArguments({iconName, text});

    QDBusConnection::sessionBus().call(msg, QDBus::NoBlock);
}

void HomeScreen::showAppLaunchScreen(const QString &appName, const QString &icon)
{
    Q_EMIT showAppLaunchScreenRequested(appName, icon);
}

void HomeScreen::executeCommand(const QString &command)
{
    qInfo() << "Executing" << command;
    QStringList split = QProcess::splitCommand(command);
    QProcess::startDetached(split.takeFirst(), split);
}

K_PLUGIN_CLASS_WITH_JSON(HomeScreen, "metadata.json")

#include "biglauncherhomescreen.moc"
#include "moc_biglauncherhomescreen.cpp"
