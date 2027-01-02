// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "networkstatus.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QVariantMap>

NetworkStatus::NetworkStatus(QObject *parent)
    : QObject(parent)
{
    QDBusConnection bus = QDBusConnection::systemBus();
    bus.connect(QStringLiteral("org.freedesktop.NetworkManager"),
                QStringLiteral("/org/freedesktop/NetworkManager"),
                QStringLiteral("org.freedesktop.DBus.Properties"),
                QStringLiteral("PropertiesChanged"),
                this, SLOT(refresh()));
    refresh();
}

void NetworkStatus::refresh()
{
    QDBusMessage msg = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.NetworkManager"),
        QStringLiteral("/org/freedesktop/NetworkManager"),
        QStringLiteral("org.freedesktop.DBus.Properties"),
        QStringLiteral("GetAll"));
    msg << QStringLiteral("org.freedesktop.NetworkManager");
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(msg), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        QDBusPendingReply<QVariantMap> reply = *w;
        w->deleteLater();
        if (reply.isError()) {
            return;
        }
        applyProperties(reply.value());
    });
}

void NetworkStatus::applyProperties(const QVariantMap &props)
{
    m_state = props.value(QStringLiteral("State")).toUInt();
    m_connectivity = props.value(QStringLiteral("Connectivity")).toUInt();
    m_wirelessEnabled = props.value(QStringLiteral("WirelessEnabled")).toBool();
    m_primaryType = props.value(QStringLiteral("PrimaryConnectionType")).toString();
    updateIcon();
}

void NetworkStatus::updateIcon()
{
    const bool wireless = m_primaryType.contains(QStringLiteral("wireless"))
        || m_primaryType.contains(QStringLiteral("wifi"));
    const bool wired = m_primaryType.contains(QStringLiteral("ethernet"));
    const bool vpn = m_primaryType.contains(QStringLiteral("vpn"))
        || m_primaryType.contains(QStringLiteral("wireguard"));

    QString icon;
    bool connecting = false;

    // NetworkManager State: 20=Disconnected, 30=Disconnecting, 40=Connecting,
    // 50=ConnectedLinkLocal, 60=ConnectedSiteOnly, 70=Connected.
    if (m_state == 40) {
        connecting = true;
        icon = wireless ? QStringLiteral("network-wireless-acquiring-symbolic")
                        : QStringLiteral("network-wired-acquiring-symbolic");
    } else if (m_state >= 50) {
        if (vpn) {
            icon = QStringLiteral("network-vpn-symbolic");
        } else if (wired) {
            icon = QStringLiteral("network-wired-symbolic");
        } else if (wireless || m_connectivity >= 2) {
            icon = QStringLiteral("network-wireless-signal-excellent-symbolic");
        } else {
            icon = QStringLiteral("network-wired-symbolic");
        }
    } else if (m_connectivity == 1) {
        icon = QStringLiteral("network-offline-symbolic");
    } else if (!m_wirelessEnabled) {
        icon = QStringLiteral("network-wireless-disabled-symbolic");
    } else if (wireless) {
        icon = QStringLiteral("network-wireless-disconnected-symbolic");
    } else {
        icon = QStringLiteral("network-wireless-offline-symbolic");
    }

    if (icon != m_icon || connecting != m_connecting) {
        m_icon = icon;
        m_connecting = connecting;
        Q_EMIT changed();
    }
}
