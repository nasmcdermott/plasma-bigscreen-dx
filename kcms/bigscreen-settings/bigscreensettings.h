/***************************************************************************
 *                                                                         *
 *   SPDX-FileCopyrightText: 2021 Aditya Mehra <aix.m@outlook.com>         *
 *   SPDX-FileCopyrightText: 2015 Sebastian Kügler <sebas@kde.org>         *
 *                                                                         *
 *   SPDX-License-Identifier: GPL-2.0-or-later                             *
 ***************************************************************************/

#ifndef BIGSCREENSETTINGS_H
#define BIGSCREENSETTINGS_H

#include "webbrowseroptionmodel.h"
#include <KQuickConfigModule>
#include <KSharedConfig>
#include <QObject>
#include <QString>
#include <QVariant>

class ColorSchemeListModel;
class ThemeListModel;

class BigscreenSettings : public KQuickConfigModule
{
    Q_OBJECT

    Q_PROPERTY(QString colorSchemeName READ colorSchemeName NOTIFY colorSchemeNameChanged)
    Q_PROPERTY(ColorSchemeListModel *colorSchemeListModel READ colorSchemeListModel CONSTANT)
    Q_PROPERTY(QTime currentTime READ currentTime WRITE setCurrentTime NOTIFY currentTimeChanged)
    Q_PROPERTY(QDate currentDate READ currentDate WRITE setCurrentDate NOTIFY currentDateChanged)
    Q_PROPERTY(bool useNtp READ useNtp WRITE setUseNtp NOTIFY useNtpChanged)
    Q_PROPERTY(WebBrowserOptionModel *webBrowserOptionModel READ webBrowserOptionModel CONSTANT)
    Q_PROPERTY(QString accentColor READ accentColor NOTIFY accentColorChanged)
    Q_PROPERTY(ThemeListModel *iconThemeListModel READ iconThemeListModel CONSTANT)
    Q_PROPERTY(ThemeListModel *plasmaStyleListModel READ plasmaStyleListModel CONSTANT)
    Q_PROPERTY(ThemeListModel *cursorThemeListModel READ cursorThemeListModel CONSTANT)

public:
    BigscreenSettings(QObject *parent, const KPluginMetaData &data);
    ~BigscreenSettings() override;

    QString colorSchemeName() const;
    void loadColorSchemeName();

    ColorSchemeListModel *colorSchemeListModel();
    WebBrowserOptionModel *webBrowserOptionModel();

    QString accentColor() const;
    Q_INVOKABLE void setAccentColor(const QString &color);
    ThemeListModel *iconThemeListModel();
    ThemeListModel *plasmaStyleListModel();
    ThemeListModel *cursorThemeListModel();

public Q_SLOTS:
    void load() override;

    bool useColoredTiles();
    void setUseColoredTiles(bool useColoredTiles);

    bool useWallpaperBlur();
    void setUseWallpaperBlur(bool useWallpaperBlur);

    bool useHeroGradients();
    void setUseHeroGradients(bool useHeroGradients);

    int clockScale();
    void setClockScale(int clockScale);

    int clockWeight();
    void setClockWeight(int clockWeight);

    int clockLetterSpacing();
    void setClockLetterSpacing(int clockLetterSpacing);

    bool clockShowSeconds();
    void setClockShowSeconds(bool clockShowSeconds);

    bool clockShowClock();
    void setClockShowClock(bool clockShowClock);

    bool clockShowDate();
    void setClockShowDate(bool clockShowDate);

    bool settingsShowCategories();
    void setSettingsShowCategories(bool showCategories);

    bool settingsDefaultOrder();
    void setSettingsDefaultOrder(bool defaultOrder);

    void saveTimeZone(const QString &newtimezone);

    bool useNtp();
    void setUseNtp(bool ntp);

    QTime currentTime();
    void setCurrentTime(const QTime &time);

    QDate currentDate();
    void setCurrentDate(const QDate &date);

    bool saveTime();

    QString getShortcut(const QString &action);
    bool setShortcut(const QString &action, const QKeySequence &shortcut);
    void resetShortcut(const QString &action);

Q_SIGNALS:
    void colorSchemeNameChanged();
    void accentColorChanged();
    void timeFormatChanged();
    void twentyFourChanged();
    void useNtpChanged();
    void currentTimeChanged();
    void currentDateChanged();

private:
    KSharedConfigPtr m_config;
    KSharedConfigPtr m_settingsAppConfig;
    QString m_colorSchemeName;
    ColorSchemeListModel *m_colorSchemeListModel;
    ThemeListModel *m_iconThemeListModel;
    ThemeListModel *m_plasmaStyleListModel;
    ThemeListModel *m_cursorThemeListModel;
    QString m_accentColor;

    QTime m_currentTime;
    QDate m_currentDate;
    bool m_useNtp;

    WebBrowserOptionModel *m_webBrowserOptionModel;
};

#endif // BIGSCREENSETTINGS_H
