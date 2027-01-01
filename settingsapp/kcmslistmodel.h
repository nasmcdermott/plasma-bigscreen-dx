/*
    SPDX-FileCopyrightText: 2024 Aditya Mehra <aix.m@outlook.com>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <KPluginMetaData>
#include <QAbstractListModel>
#include <QJSEngine>
#include <QList>
#include <QObject>
#include <QQmlEngine>
#include <qqmlregistration.h>

class QString;
class QFileSystemWatcher;

struct KcmData {
    QString name;
    QString description;
    QString iconName;
    QString id;
    QString path;
    QString category;
    QString categoryName;
    int categoryOrder = 999;
    QString keywords;
};

class KcmsListModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(bool showCategories READ showCategories NOTIFY showCategoriesChanged)
    Q_PROPERTY(bool defaultOrder READ defaultOrder NOTIFY defaultOrderChanged)

public:
    enum Roles {
        KcmIdRole = Qt::UserRole + 1,
        KcmIconNameRole,
        KcmDescriptionRole,
        KcmNameRole,
        KcmRole,
        KcmPathRole,
        KcmCategoryRole,
        KcmCategoryNameRole,
        KcmKeywordsRole
    };
    Q_ENUM(Roles)

    KcmsListModel(QObject *parent = nullptr);
    ~KcmsListModel() override;

    static KcmsListModel *instance();
    static KcmsListModel *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine);

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;

    Q_INVOKABLE void loadKcms();

    QString searchQuery() const;
    void setSearchQuery(const QString &query);

    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    bool showCategories() const;
    bool defaultOrder() const;

    QStringList appOrder() const;
    void setAppOrder(const QStringList &order);

    Q_INVOKABLE QVariantMap get(int index) const;

Q_SIGNALS:
    void countChanged();
    void appOrderChanged();
    void searchQueryChanged();
    void showCategoriesChanged();
    void defaultOrderChanged();

private:
    void rebuildVisibleKcms();
    void sortKcms();
    void loadSettingsAppConfig();
    void reloadSettingsAppConfig();

    QList<KcmData> m_allKcms;
    QList<KcmData> m_kcms;
    QString m_searchQuery;

    QString m_settingsConfigPath;
    QFileSystemWatcher *m_configWatcher = nullptr;
    bool m_showCategories = true;
    bool m_defaultOrder = false;

    QStringList m_appOrder;
    QHash<QString, int> m_appPositions;
};
