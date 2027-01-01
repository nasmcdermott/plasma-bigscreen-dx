// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QAbstractListModel>
#include <QImage>
#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>

#include <KSharedConfig>

class ThemeListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(QString currentTheme READ currentTheme NOTIFY currentThemeChanged)

public:
    enum Kind {
        IconThemes,
        PlasmaStyles,
        CursorThemes,
    };
    Q_ENUM(Kind)

    enum Roles {
        DisplayNameRole = Qt::UserRole + 1,
        ThemeIdRole,
    };

    explicit ThemeListModel(Kind kind, QObject *parent = nullptr);

    QHash<int, QByteArray> roleNames() const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    QString currentTheme() const;

    Q_INVOKABLE void reload();
    Q_INVOKABLE bool setTheme(const QString &themeId);
    Q_INVOKABLE int indexOfTheme(const QString &themeId) const;
    Q_INVOKABLE QString themeIdAt(int row) const;
    Q_INVOKABLE QString displayNameAt(int row) const;
    Q_INVOKABLE QString previewImage(const QString &themeId);

Q_SIGNALS:
    void currentThemeChanged();

private:
    struct ThemeInfo {
        QString id;
        QString displayName;
        QString path;
    };

    QString readCurrentTheme() const;
    QString readIconThemeName(const QString &dir) const;
    void applyIconTheme(const QString &themeId);
    void applyPlasmaStyle(const QString &themeId);
    bool applyCursorTheme(const QString &themeId);
    void updateCurrentTheme();
    QImage renderIconPreview(const QString &themeDir, const QString &themeId) const;
    QImage renderPlasmaStylePreview(const QString &themeDir, const QString &themeId) const;
    QImage renderCursorPreview(const QString &themeDir, const QString &themeId) const;
    QString cachePreviewImage(const QString &themeId, const QImage &image) const;

    Kind m_kind;
    QList<ThemeInfo> m_themes;
    QString m_currentTheme;
    QHash<QString, QString> m_previewCache;
};
