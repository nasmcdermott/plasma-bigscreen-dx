// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL

#include "settingsapp.h"

#include <QProcess>
#include <QStandardPaths>

SettingsApp::SettingsApp(QObject *parent)
    : QObject{parent}
{
}

SettingsApp *SettingsApp::instance()
{
    static SettingsApp *singleton = new SettingsApp();
    return singleton;
}

SettingsApp *SettingsApp::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine);
    Q_UNUSED(jsEngine);
    auto *model = instance();
    QQmlEngine::setObjectOwnership(model, QQmlEngine::CppOwnership);
    return model;
}

QString SettingsApp::launchModule() const
{
    return m_launchModule;
}

void SettingsApp::setLaunchModule(QString launchModule)
{
    m_launchModule = launchModule;
    Q_EMIT launchModuleChanged();
}

void SettingsApp::openDesktopSettings()
{
    QProcess process;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PLASMA_PLATFORM", "desktop");
    // systemsettings instantiates every KCM's metadata at startup (including
    // kcm_cddb), which asks Solid for UDisks2 devices. If that D-Bus reply
    // stalls, Solid blocks before the window is created. Disabling the
    // UDisks2 Solid backend only in this process lets the window open
    // reliably without affecting the rest of the session.
    env.insert("SOLID_DISABLE_UDISKS2", "1");
    env.remove("QT_FILE_SELECTORS");
    process.setProcessEnvironment(env);
    process.setProgram(QStringLiteral("systemsettings"));
    process.startDetached();
}
