// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "launchpadoptionmodel.h"

#include <KLocalizedString>
#include <KPluginMetaData>

#include <QCollator>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QSet>
#include <QStandardPaths>

#include <algorithm>

namespace
{
QStringList launcherProvides(const KPluginMetaData &metaData)
{
    const QJsonValue provides = metaData.rawData().value(QStringLiteral("X-Plasma-Provides"));
    QStringList result;
    if (provides.isArray()) {
        const QJsonArray array = provides.toArray();
        for (const QJsonValue &value : array) {
            if (value.isString()) {
                result.append(value.toString());
            }
        }
    } else if (provides.isString()) {
        result.append(provides.toString());
    }
    return result;
}

bool isLauncherPlasmoid(const KPluginMetaData &metaData)
{
    if (!metaData.isValid()) {
        return false;
    }

    const QJsonObject raw = metaData.rawData();
    if (raw.value(QStringLiteral("KPackageStructure")).toString() != QLatin1String("Plasma/Applet")) {
        return false;
    }
    if (raw.contains(QStringLiteral("X-Plasma-ContainmentType"))) {
        return false;
    }

    const QString id = metaData.pluginId();
    if (id.isEmpty() || id == QLatin1String("org.kde.bigscreen.homescreen")) {
        return false;
    }

    // Full launcher/launchpad plasmoids declare the launchermenu service;
    // ordinary menu-bar launchers only share the "Application Launchers"
    // category, so key off the service instead of the broad category.
    return launcherProvides(metaData).contains(QLatin1String("org.kde.plasma.launchermenu"));
}
}

LaunchpadOptionModel::LaunchpadOptionModel(QObject *parent)
    : QAbstractListModel(parent)
{
    beginResetModel();

    m_applications.clear();

    // Built-in Bigscreen search is always the first option.
    addApplication(i18n("Bigscreen Search"), QStringLiteral("search"), QString(), i18n("Built-in Bigscreen search"));

    // Scan the XDG data dirs directly instead of KPluginMetaData::findPlugins:
    // the latter only sees binary C++ plugins, while user-installed QML
    // plasmoids live under ~/.local/share/plasma/plasmoids.
    QList<QVariantMap> launchers;
    QSet<QString> seenIds;
    const QStringList dataDirs = QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation);
    for (const QString &dataDir : dataDirs) {
        const QDir plasmoidsDir(dataDir + QLatin1String("/plasma/plasmoids"));
        if (!plasmoidsDir.exists()) {
            continue;
        }

        const QStringList entries = plasmoidsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        for (const QString &entry : entries) {
            const QString metadataFile = plasmoidsDir.filePath(entry + QLatin1String("/metadata.json"));
            if (!QFileInfo::exists(metadataFile)) {
                continue;
            }

            const KPluginMetaData metaData = KPluginMetaData::fromJsonFile(metadataFile);
            if (!isLauncherPlasmoid(metaData)) {
                continue;
            }

            const QString storageId = metaData.pluginId();
            if (seenIds.contains(storageId)) {
                continue;
            }
            seenIds.insert(storageId);

            const QString name = metaData.name().isEmpty() ? storageId : metaData.name();
            const QString icon = metaData.iconName().isEmpty() ? QStringLiteral("application-x-executable") : metaData.iconName();

            QVariantMap application;
            application[QStringLiteral("name")] = name;
            application[QStringLiteral("icon")] = icon;
            application[QStringLiteral("storageId")] = storageId;
            application[QStringLiteral("description")] = metaData.description().simplified();
            launchers.append(application);
        }
    }

    QCollator collator;
    collator.setCaseSensitivity(Qt::CaseInsensitive);
    std::sort(launchers.begin(), launchers.end(), [&collator](const QVariantMap &a, const QVariantMap &b) {
        return collator.compare(a[QStringLiteral("name")].toString(), b[QStringLiteral("name")].toString()) < 0;
    });

    for (const QVariantMap &application : std::as_const(launchers)) {
        m_applications.append(application);
    }

    endResetModel();
}

void LaunchpadOptionModel::addApplication(const QString &name,
                                          const QString &iconName,
                                          const QString &storageId,
                                          const QString &description)
{
    QVariantMap application;
    application[QStringLiteral("name")] = name;
    application[QStringLiteral("icon")] = iconName;
    application[QStringLiteral("storageId")] = storageId;
    application[QStringLiteral("description")] = description;
    m_applications += application;
}

int LaunchpadOptionModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_applications.length();
}

QVariant LaunchpadOptionModel::data(const QModelIndex &index, int role) const
{
    if (!isValid(index)) {
        return {};
    }

    const auto map = m_applications.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
        return map[QStringLiteral("name")];
    case Icon:
        return map[QStringLiteral("icon")];
    case StorageId:
        return map[QStringLiteral("storageId")];
    case Description:
        return map[QStringLiteral("description")];
    default:
        return {};
    }
}

bool LaunchpadOptionModel::isValid(const QModelIndex &index) const
{
    return index.column() == 0 && index.row() >= 0 && index.row() < m_applications.length();
}

int LaunchpadOptionModel::findByStorageId(const QString &storageId) const
{
    for (int i = 0; i < m_applications.length(); ++i) {
        if (m_applications.at(i)[QStringLiteral("storageId")].toString() == storageId) {
            return i;
        }
    }
    return 0;
}

QString LaunchpadOptionModel::nameForStorageId(const QString &storageId) const
{
    for (const auto &application : m_applications) {
        if (application[QStringLiteral("storageId")].toString() == storageId) {
            return application[QStringLiteral("name")].toString();
        }
    }
    return {};
}

QHash<int, QByteArray> LaunchpadOptionModel::roleNames() const
{
    return {
        {Qt::DisplayRole, QByteArrayLiteral("name")},
        {Icon, QByteArrayLiteral("icon")},
        {StorageId, QByteArrayLiteral("storageId")},
        {Description, QByteArrayLiteral("description")}
    };
}

#include "moc_launchpadoptionmodel.cpp"
