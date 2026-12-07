/*
 * SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <KQuickConfigModule>
#include <QDBusServiceWatcher>
#include <QVariantList>

class OrgKdePlasmaBigscreenInputhandlerInterface;

class InputSettings : public KQuickConfigModule
{
    Q_OBJECT
    Q_PROPERTY(bool serviceAvailable READ serviceAvailable NOTIFY serviceAvailableChanged)
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(bool gameControllerEnabled READ gameControllerEnabled WRITE setGameControllerEnabled NOTIFY gameControllerEnabledChanged)
    Q_PROPERTY(bool cecEnabled READ cecEnabled WRITE setCecEnabled NOTIFY cecEnabledChanged)
    Q_PROPERTY(int hdmiPort READ hdmiPort WRITE setHdmiPort NOTIFY hdmiPortChanged)
    Q_PROPERTY(bool autoSuppressInput READ autoSuppressInput WRITE setAutoSuppressInput NOTIFY autoSuppressInputChanged)
    Q_PROPERTY(double pointerStep READ pointerStep WRITE setPointerStep NOTIFY pointerStepChanged)
    Q_PROPERTY(bool gamepadPointerNavigation READ gamepadPointerNavigation WRITE setGamepadPointerNavigation NOTIFY gamepadPointerNavigationChanged)
    // Read-only mirror of the daemon's master Cursor Navigation toggle
    // (managed from the home overlay's Quick Settings); used to disable
    // cursor-only settings while cursor navigation is off.
    Q_PROPERTY(bool pointerNavigationEnabled READ pointerNavigationEnabled NOTIFY pointerNavigationEnabledChanged)
    Q_PROPERTY(QVariantList connectedControllers READ connectedControllers NOTIFY connectedControllersChanged)

public:
    InputSettings(QObject *parent, const KPluginMetaData &data);
    ~InputSettings() override;

    bool serviceAvailable() const;
    bool enabled() const;
    void setEnabled(bool enabled);

    bool gameControllerEnabled() const;
    void setGameControllerEnabled(bool enabled);

    bool cecEnabled() const;
    void setCecEnabled(bool enabled);

    int hdmiPort() const;
    void setHdmiPort(int port);

    bool autoSuppressInput() const;
    void setAutoSuppressInput(bool enabled);

    QVariantList connectedControllers() const;

    double pointerStep() const;
    void setPointerStep(double step);
    bool gamepadPointerNavigation() const;
    void setGamepadPointerNavigation(bool enabled);
    bool pointerNavigationEnabled() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setControllerEnabled(const QString &uniqueIdentifier, bool enabled);
    Q_INVOKABLE void setStartButtonEnabledWhenSuppressed(const QString &uniqueIdentifier, bool enabled);

Q_SIGNALS:
    void serviceAvailableChanged();
    void enabledChanged();
    void gameControllerEnabledChanged();
    void cecEnabledChanged();
    void hdmiPortChanged();
    void autoSuppressInputChanged();
    void pointerStepChanged();
    void gamepadPointerNavigationChanged();
    void pointerNavigationEnabledChanged();
    void connectedControllersChanged();

private Q_SLOTS:
    void connectToService();
    void disconnectFromService();
    void scheduleUpdateFromService();
    void updateFromService();

private:
    OrgKdePlasmaBigscreenInputhandlerInterface *m_interface = nullptr;
    QDBusServiceWatcher *m_serviceWatcher = nullptr;

    bool m_serviceAvailable = false;
    bool m_enabled = true;
    bool m_gameControllerEnabled = true;
    bool m_cecEnabled = true;
    int m_hdmiPort = 0;
    bool m_autoSuppressInput = true;
    double m_pointerStep = 5.0;
    bool m_gamepadPointerNavigation = false;
    bool m_pointerNavigationEnabled = false;
    bool m_updateScheduled = false;
    QVariantList m_connectedControllers;
};
