// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <KConfigGroup>
#include <KConfigWatcher>
#include <KSharedConfig>
#include <QDBusConnection>
#include <QObject>
#include <qqmlregistration.h>

class BigscreenShellSettings : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Settings)
    QML_SINGLETON

    // general
    Q_PROPERTY(bool pmInhibitionEnabled READ pmInhibitionEnabled WRITE setPmInhibitionEnabled NOTIFY pmInhibitionEnabledChanged)
    Q_PROPERTY(bool navigationSoundEnabled READ navigationSoundEnabled WRITE setNavigationSoundEnabled NOTIFY navigationSoundEnabledChanged)
    Q_PROPERTY(bool windowDecorationsEnabled READ windowDecorationsEnabled WRITE setWindowDecorationsEnabled NOTIFY windowDecorationsEnabledChanged)
    Q_PROPERTY(int navigationRumbleIntensity READ navigationRumbleIntensity WRITE setNavigationRumbleIntensity NOTIFY navigationRumbleIntensityChanged)
    Q_PROPERTY(bool useLinkRedirector READ useLinkRedirector WRITE setUseLinkRedirector NOTIFY useLinkRedirectorChanged)
    Q_PROPERTY(QString defaultBrowser READ defaultBrowser WRITE setDefaultBrowser NOTIFY defaultBrowserChanged)
    Q_PROPERTY(bool reduceMotion READ reduceMotion WRITE setReduceMotion NOTIFY reduceMotionChanged)
    Q_PROPERTY(bool focusZoomEnabled READ focusZoomEnabled WRITE setFocusZoomEnabled NOTIFY focusZoomEnabledChanged)
    Q_PROPERTY(bool focusBackgroundEnabled READ focusBackgroundEnabled WRITE setFocusBackgroundEnabled NOTIFY focusBackgroundEnabledChanged)
    Q_PROPERTY(bool keepHomeScreenVisibleInQuickSettings READ keepHomeScreenVisibleInQuickSettings WRITE setKeepHomeScreenVisibleInQuickSettings NOTIFY keepHomeScreenVisibleInQuickSettingsChanged)
    Q_PROPERTY(bool hidePowerMenuUserInfo READ hidePowerMenuUserInfo WRITE setHidePowerMenuUserInfo NOTIFY hidePowerMenuUserInfoChanged)

public:
    BigscreenShellSettings(QObject *parent = nullptr);

    bool pmInhibitionEnabled() const;
    void setPmInhibitionEnabled(bool pmInhibitionEnabled);

    bool navigationSoundEnabled() const;
    void setNavigationSoundEnabled(bool navigationSoundEnabled);

    bool windowDecorationsEnabled() const;
    void setWindowDecorationsEnabled(bool windowDecorationsEnabled);

    int navigationRumbleIntensity() const;
    void setNavigationRumbleIntensity(int navigationRumbleIntensity);

    bool useLinkRedirector() const;
    void setUseLinkRedirector(const bool useLinkRedirector);

    QString defaultBrowser() const;
    void setDefaultBrowser(const QString defaultBrowser);

    bool reduceMotion() const;
    void setReduceMotion(bool reduceMotion);

    bool focusZoomEnabled() const;
    void setFocusZoomEnabled(bool focusZoomEnabled);

    bool focusBackgroundEnabled() const;
    void setFocusBackgroundEnabled(bool focusBackgroundEnabled);

    bool keepHomeScreenVisibleInQuickSettings() const;
    void setKeepHomeScreenVisibleInQuickSettings(bool keepHomeScreenVisibleInQuickSettings);

    bool hidePowerMenuUserInfo() const;
    void setHidePowerMenuUserInfo(bool hidePowerMenuUserInfo);

Q_SIGNALS:
    void pmInhibitionEnabledChanged();
    void navigationSoundEnabledChanged();
    void windowDecorationsEnabledChanged();
    void navigationRumbleIntensityChanged();
    void useLinkRedirectorChanged();
    void defaultBrowserChanged();
    void reduceMotionChanged();
    void focusZoomEnabledChanged();
    void focusBackgroundEnabledChanged();
    void keepHomeScreenVisibleInQuickSettingsChanged();
    void hidePowerMenuUserInfoChanged();

private:
    KConfigWatcher::Ptr m_configWatcher;
    KSharedConfig::Ptr m_config;
};
