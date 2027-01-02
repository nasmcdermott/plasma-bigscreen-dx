// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

// Hosts an installed Plasma launcher/launchpad applet in a transparent
// fullscreen helper process, activates it (Plasmoid.activated), then gets out
// of the way and exits once the launcher's own window closes.
//
// The launcher applets (MacTahoe Launcher, Tahoe Launcher, kickerdash, ...)
// create and manage their own top-level windows/panels in response to
// activation; the helper only needs to give the applet a live containment
// and a screen/size to compute its geometry from.

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLocalServer>
#include <QLocalSocket>
#include <QMetaObject>
#include <QQuickItem>
#include <QQuickView>
#include <QScreen>
#include <QTimer>
#include <QWindow>

#include <KLocalizedString>
#include <KPackage/Package>
#include <KPackage/PackageLoader>

#include <Plasma/Applet>
#include <Plasma/Containment>
#include <Plasma/Corona>
#include <Plasma/PluginLoader>
#include <PlasmaQuick/AppletQuickItem>

#include <memory>

class LaunchpadCorona : public Plasma::Corona
{
public:
    using Plasma::Corona::Corona;

    uint numScreens() const override
    {
        return 1;
    }

    QRect screenGeometry(uint) const override
    {
        if (QScreen *screen = QGuiApplication::primaryScreen()) {
            return screen->geometry();
        }
        return QRect(0, 0, 1920, 1080);
    }

    QRect availableScreenRect(uint screen) const override
    {
        return screenGeometry(screen);
    }

    QRegion availableScreenRegion(uint screen) const override
    {
        return QRegion(screenGeometry(screen));
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("plasma-bigscreen-launchpad-host"));
    QGuiApplication::setDesktopFileName(QStringLiteral("org.kde.plasma.bigscreen.launchpadhost"));
    KLocalizedString::setApplicationDomain("plasmawindowed");

    const QStringList args = QCoreApplication::arguments();
    if (args.size() < 2 || args.at(1).isEmpty()) {
        qWarning() << "usage: plasma-bigscreen-launchpad-host <plasmoid-id>";
        return 2;
    }
    const QString pluginId = args.at(1);

    // Single instance per launchpad: a second Search press toggles the running
    // launcher instead of spawning a duplicate process.
    const QString serverName = QStringLiteral("plasma-bigscreen-launchpad-host-") + pluginId;
    {
        QLocalSocket probe;
        probe.connectToServer(serverName);
        if (probe.waitForConnected(200)) {
            probe.write("toggle\n");
            probe.flush();
            probe.waitForBytesWritten(500);
            return 0;
        }
    }

    QLocalServer server;
    QLocalServer::removeServer(serverName);
    if (!server.listen(serverName)) {
        qWarning() << "failed to listen on" << serverName << server.errorString();
    }

    LaunchpadCorona corona;
    const KPackage::Package shellPackage = KPackage::PackageLoader::self()->loadPackage(QStringLiteral("Plasma/Shell"),
                                                                                       QStringLiteral("org.kde.plasma.desktop"));
    corona.setKPackage(shellPackage);

    Plasma::Containment *containment = corona.createContainment(QStringLiteral("empty"));
    if (!containment) {
        qWarning() << "failed to create host containment";
        return 3;
    }

    std::unique_ptr<Plasma::Applet> applet = Plasma::PluginLoader::self()->loadApplet(pluginId);
    if (!applet) {
        qWarning() << "failed to load launchpad applet" << pluginId;
        return 4;
    }
    containment->addApplet(std::move(applet));
    if (containment->applets().isEmpty()) {
        qWarning() << "failed to add launchpad applet" << pluginId;
        return 4;
    }
    Plasma::Applet *hostedApplet = containment->applets().constLast();

    QQuickView view;
    view.setFlags(Qt::FramelessWindowHint | Qt::WindowTransparentForInput | Qt::WindowDoesNotAcceptFocus);
    view.setColor(Qt::transparent);
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    view.setTitle(QStringLiteral("Bigscreen Launchpad Host"));
    const QRect screenRect = corona.screenGeometry(0);
    view.setGeometry(screenRect);
    // The hosting QQuickView only exists to give the applet a live scene and
    // screen. The applet item itself is hidden below so its compact/icon
    // representation never flashes fullscreen before the launcher's own
    // window appears (QWindow opacity is not honoured on Wayland).
    view.show();

    PlasmaQuick::AppletQuickItem *item = PlasmaQuick::AppletQuickItem::itemForApplet(hostedApplet);
    if (!item) {
        qWarning() << "launchpad applet did not create a PlasmoidItem" << pluginId;
        return 5;
    }
    item->setProperty("hideOnWindowDeactivate", false);
    item->setParentItem(view.contentItem());
    item->setSize(QSizeF(view.width(), view.height()));
    QObject::connect(&view, &QWindow::widthChanged, item, [item](int width) {
        item->setWidth(width);
    });
    QObject::connect(&view, &QWindow::heightChanged, item, [item](int height) {
        item->setHeight(height);
    });
    // Keep the compact/icon representation out of the host scene; the
    // launcher applets open their own separate window on activation.
    item->setVisible(false);

    auto activated = std::make_shared<bool>(false);
    auto invokeActivated = [hostedApplet]() {
        QMetaObject::invokeMethod(hostedApplet, "activated", Qt::DirectConnection);
    };

    QObject::connect(&server, &QLocalServer::newConnection, &app, [&server, &app, invokeActivated]() {
        while (QLocalSocket *socket = server.nextPendingConnection()) {
            QObject::connect(socket, &QLocalSocket::readyRead, socket, [socket, invokeActivated, &app]() {
                const QByteArray data = socket->readAll();
                if (data.contains("toggle")) {
                    QTimer::singleShot(0, &app, invokeActivated);
                }
                socket->disconnectFromServer();
                socket->deleteLater();
            });
            QObject::connect(socket, &QLocalSocket::disconnected, socket, &QObject::deleteLater);
        }
    });

    // Wait until the applet's representation has been instantiated, then give
    // its Component.onCompleted/Connections a moment before activating.
    auto *readyTimer = new QTimer(&app);
    readyTimer->setInterval(100);
    auto waitedMs = std::make_shared<int>(0);
    QObject::connect(readyTimer, &QTimer::timeout, &app, [=, &view, &app]() {
        *waitedMs += readyTimer->interval();
        if (item->fullRepresentationItem() || item->compactRepresentationItem()) {
            readyTimer->stop();
            QTimer::singleShot(150, &app, [=, &view, &app]() {
                if (*activated) {
                    return;
                }
                *activated = true;
                invokeActivated();

                bool *sawLauncherWindow = new bool(false);
                int *waitTicks = new int(0);
                int *emptyTicks = new int(0);
                auto *monitor = new QTimer(&app);
                monitor->setInterval(150);
                QObject::connect(monitor, &QTimer::timeout, &app, [=, &view, &app]() {
                    int launcherWindows = 0;
                    const auto windows = QGuiApplication::allWindows();
                    for (QWindow *window : windows) {
                        if (window == &view) {
                            continue;
                        }
                        if (window->isVisible()) {
                            ++launcherWindows;
                        }
                    }

                    if (!*sawLauncherWindow) {
                        if (launcherWindows > 0) {
                            *sawLauncherWindow = true;
                            // The launcher has its own window now; hide the empty host.
                            view.hide();
                        } else if (++(*waitTicks) >= 40) {
                            qWarning() << "launchpad applet did not open a window" << pluginId;
                            monitor->stop();
                            delete sawLauncherWindow;
                            delete waitTicks;
                            delete emptyTicks;
                            monitor->deleteLater();
                            QCoreApplication::quit();
                        }
                        return;
                    }

                    if (launcherWindows == 0) {
                        if (++(*emptyTicks) >= 4) {
                            monitor->stop();
                            delete sawLauncherWindow;
                            delete waitTicks;
                            delete emptyTicks;
                            monitor->deleteLater();
                            QCoreApplication::quit();
                        }
                    } else {
                        *emptyTicks = 0;
                    }
                });
                monitor->start();
            });
        } else if (*waitedMs >= 4000) {
            readyTimer->stop();
            qWarning() << "launchpad applet failed to instantiate" << pluginId;
            QCoreApplication::quit();
        }
    });
    readyTimer->start();

    return app.exec();
}
