// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QObject>
#include <QString>
#include <qqmlregistration.h>

/**
 * Lightweight, fully-asynchronous NetworkManager status for header controls.
 *
 * Replaces Plasma's NetworkManagerQt-backed ConnectionIcon, whose constructors
 * build every device/access-point/settings object with blocking D-Bus property
 * calls on the GUI thread (which can deadlock plasmashell startup when Wi-Fi
 * is enabled). This class only issues async QDBusPendingCall requests and
 * listens for PropertiesChanged, so it can never block the UI thread.
 */
class NetworkStatus : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString connectionIcon READ connectionIcon NOTIFY changed)
    Q_PROPERTY(bool connecting READ connecting NOTIFY changed)

public:
    explicit NetworkStatus(QObject *parent = nullptr);

    QString connectionIcon() const { return m_icon; }
    bool connecting() const { return m_connecting; }

Q_SIGNALS:
    void changed();

private Q_SLOTS:
    void refresh();

private:
    void applyProperties(const QVariantMap &props);
    void updateIcon();

    QString m_icon = QStringLiteral("network-wireless-offline-symbolic");
    bool m_connecting = false;
    uint m_state = 20; // NetworkManager::Disconnected
    uint m_connectivity = 0;
    bool m_wirelessEnabled = true;
    QString m_primaryType;
};
