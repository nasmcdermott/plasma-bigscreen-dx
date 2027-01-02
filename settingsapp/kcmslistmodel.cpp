/*
    SPDX-FileCopyrightText: 2024 Aditya Mehra <aix.m@outlook.com>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "kcmslistmodel.h"
#include <KJsonUtils>
#include <KLocalizedString>
#include <KPluginMetaData>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QJsonObject>
#include <QSettings>
#include <QStandardPaths>

namespace {
struct CategoryInfo {
    const char *id;
    const char *name;
    int order;
};

const CategoryInfo s_categories[] = {
    {"appearance", "Appearance", 10},
    {"networksettings", "Connectivity", 20},
    {"network", "Connectivity", 20},
    {"connectivity", "Connectivity", 20},
    {"display", "System", 30},
    {"audio-and-video", "System", 30},
    {"hardware", "System", 30},
    {"input-devices", "System", 30},
    {"keyboard", "System", 30},
    {"system", "System", 30},
    {"system-administration", "System", 30},
    {"security-privacy", "System", 30},
};

void applyCategory(KcmData &data, const QString &category)
{
    data.category = category;
    data.categoryName = QStringLiteral("System");
    data.categoryOrder = 30;
    for (const auto &entry : s_categories) {
        if (category == QLatin1String(entry.id)) {
            data.categoryName = QString::fromUtf8(entry.name);
            data.categoryOrder = entry.order;
            return;
        }
    }
}
}

KcmsListModel::KcmsListModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_settingsConfigPath(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
          + QStringLiteral("/plasma-bigscreen-dx/settingsapprc"))
    , m_configWatcher(new QFileSystemWatcher(this))
{
    QDir().mkpath(QFileInfo(m_settingsConfigPath).absolutePath());
    loadSettingsAppConfig();

    if (QFile::exists(m_settingsConfigPath)) {
        m_configWatcher->addPath(m_settingsConfigPath);
    }
    m_configWatcher->addPath(QFileInfo(m_settingsConfigPath).absolutePath());
    connect(m_configWatcher, &QFileSystemWatcher::fileChanged, this, &KcmsListModel::reloadSettingsAppConfig);
    connect(m_configWatcher, &QFileSystemWatcher::directoryChanged, this, &KcmsListModel::reloadSettingsAppConfig);
}

KcmsListModel::~KcmsListModel() = default;

KcmsListModel *KcmsListModel::instance()
{
    static KcmsListModel *singleton = new KcmsListModel();
    return singleton;
}

KcmsListModel *KcmsListModel::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine);
    Q_UNUSED(jsEngine);
    auto *model = instance();
    QQmlEngine::setObjectOwnership(model, QQmlEngine::CppOwnership);
    return model;
}

QVariantMap KcmsListModel::get(int index) const
{
    if (index < 0 || index >= m_kcms.count()) {
        return QVariantMap();
    }

    QVariantMap map;
    map["kcmId"] = m_kcms.at(index).id;
    map["kcmIconName"] = m_kcms.at(index).iconName;
    map["kcmDescription"] = m_kcms.at(index).description;
    map["kcmName"] = m_kcms.at(index).name;
    map["kcmPath"] = m_kcms.at(index).path;
    map["kcmCategory"] = m_kcms.at(index).category;
    map["kcmCategoryName"] = m_kcms.at(index).categoryName;
    map["kcmKeywords"] = m_kcms.at(index).keywords;
    return map;
}

QHash<int, QByteArray> KcmsListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[KcmIdRole] = "kcmId";
    roles[KcmIconNameRole] = "kcmIconName";
    roles[KcmDescriptionRole] = "kcmDescription";
    roles[KcmNameRole] = "kcmName";
    roles[KcmRole] = "kcm";
    roles[KcmPathRole] = "kcmPath";
    roles[KcmCategoryRole] = "kcmCategory";
    roles[KcmCategoryNameRole] = "kcmCategoryName";
    roles[KcmKeywordsRole] = "kcmKeywords";
    return roles;
}

int KcmsListModel::count() const
{
    return m_kcms.count();
}

bool KcmsListModel::showCategories() const
{
    return m_showCategories;
}

bool KcmsListModel::defaultOrder() const
{
    return m_defaultOrder;
}

void KcmsListModel::loadSettingsAppConfig()
{
    QSettings settings(m_settingsConfigPath, QSettings::IniFormat);
    settings.beginGroup(QStringLiteral("Sidebar"));
    m_showCategories = settings.value(QStringLiteral("showCategories"), true).toBool();
    m_defaultOrder = settings.value(QStringLiteral("defaultOrder"), false).toBool();
}

void KcmsListModel::reloadSettingsAppConfig()
{
    if (!m_allKcms.isEmpty() && !m_configWatcher->files().contains(m_settingsConfigPath) && QFile::exists(m_settingsConfigPath)) {
        m_configWatcher->addPath(m_settingsConfigPath);
    }

    const bool oldShowCategories = m_showCategories;
    const bool oldDefaultOrder = m_defaultOrder;
    loadSettingsAppConfig();

    if (oldShowCategories != m_showCategories) {
        Q_EMIT showCategoriesChanged();
    }
    if (oldDefaultOrder != m_defaultOrder) {
        Q_EMIT defaultOrderChanged();
    }
    if (oldShowCategories != m_showCategories || oldDefaultOrder != m_defaultOrder) {
        sortKcms();
        rebuildVisibleKcms();
    }
}

QString KcmsListModel::searchQuery() const
{
    return m_searchQuery;
}

void KcmsListModel::setSearchQuery(const QString &query)
{
    if (m_searchQuery == query) {
        return;
    }
    m_searchQuery = query;
    Q_EMIT searchQueryChanged();
    rebuildVisibleKcms();
}

void KcmsListModel::rebuildVisibleKcms()
{
    beginResetModel();
    m_kcms.clear();

    const QStringList tokens = m_searchQuery.simplified().toLower().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    for (const KcmData &data : std::as_const(m_allKcms)) {
        if (!tokens.isEmpty()) {
            const QString haystack = (data.name + QLatin1Char(' ') + data.description + QLatin1Char(' ')
                + data.keywords + QLatin1Char(' ') + data.categoryName + QLatin1Char(' ') + data.id).toLower();
            bool matches = true;
            for (const QString &token : tokens) {
                if (!haystack.contains(token)) {
                    matches = false;
                    break;
                }
            }
            if (!matches) {
                continue;
            }
        }
        m_kcms.append(data);
    }

    endResetModel();
    Q_EMIT countChanged();
}

void KcmsListModel::loadKcms()
{
    m_allKcms.clear();

    auto filter = [](const KPluginMetaData &data) {
        return data.formFactors().contains("mediacenter");
    };

    QList<KPluginMetaData> kcms = KPluginMetaData::findPlugins("kcms", filter);
    kcms << KPluginMetaData::findPlugins("plasma/kcms", filter);
    kcms << KPluginMetaData::findPlugins("plasma/kcms/systemsettings", filter);

    for (const auto &kcm : kcms) {
        KcmData kcmData;
        kcmData.name = kcm.name();
        kcmData.description = kcm.description();
        kcmData.iconName = kcm.iconName();
        kcmData.id = kcm.pluginId();
        kcmData.path = kcm.fileName();

        const QJsonObject raw = kcm.rawData();
        QString category = raw.value(QStringLiteral("X-KDE-System-Settings-Parent-Category")).toString();
        if (category.isEmpty()) {
            category = raw.value(QStringLiteral("X-KDE-System-Settings-Parent-Category-V2")).toString();
        }
        const QString translatedKeywords = KJsonUtils::readTranslatedString(raw, QStringLiteral("X-KDE-Keywords"));
        kcmData.keywords = raw.value(QStringLiteral("X-KDE-Keywords")).toString();
        if (!translatedKeywords.isEmpty()) {
            kcmData.keywords += QStringLiteral(", ") + translatedKeywords;
        }

        if (kcmData.name == QLatin1String("On-Screen Keyboard")
            || kcmData.id == QLatin1String("kcm_virtualkeyboard")) {
            kcmData.keywords += QStringLiteral(", onscreen, on-screen, osk, virtual keyboard");
            // Match the Quick Settings toggle's symbolic keyboard icon instead of
            // the KCM's full-colour `input-keyboard-virtual` icon.
            kcmData.iconName = QStringLiteral("input-keyboard-virtual-symbolic");
        }
        if (kcmData.id.contains(QLatin1String("kdeconnect"), Qt::CaseInsensitive)
            || kcmData.id.contains(QLatin1String("bluetooth"), Qt::CaseInsensitive)
            || kcmData.name.contains(QLatin1String("Bluetooth"), Qt::CaseInsensitive)) {
            category = QStringLiteral("connectivity");
        }
        applyCategory(kcmData, category);
        m_allKcms.append(kcmData);
    }

    // Fake KCM for opening "desktop settings", if systemsettings is installed
    if (!QStandardPaths::findExecutable(QStringLiteral("systemsettings")).isEmpty()) {
        KcmData fakeSettingsKcm;
        fakeSettingsKcm.name = i18n("Desktop Settings");
        fakeSettingsKcm.description = i18n("Open the full desktop settings application");
        fakeSettingsKcm.iconName = "settings-configure";
        fakeSettingsKcm.id = "open-desktop-settings";
        fakeSettingsKcm.keywords = QStringLiteral("desktop settings systemsettings plasma appearance");
        applyCategory(fakeSettingsKcm, QStringLiteral("system"));
        m_allKcms.append(fakeSettingsKcm);
    }

    sortKcms();

    if (!m_searchQuery.isEmpty()) {
        m_searchQuery.clear();
        Q_EMIT searchQueryChanged();
    }
    rebuildVisibleKcms();
}

void KcmsListModel::sortKcms()
{
    auto connectivityRank = [](const KcmData &data) {
        if (data.categoryName != QLatin1String("Connectivity")) {
            return 0;
        }
        if (data.id.contains(QLatin1String("wifi"), Qt::CaseInsensitive)
            || data.name.contains(QLatin1String("Wi-Fi"), Qt::CaseInsensitive)) {
            return 1;
        }
        if (data.id.contains(QLatin1String("bluetooth"), Qt::CaseInsensitive)
            || data.name.contains(QLatin1String("Bluetooth"), Qt::CaseInsensitive)) {
            return 2;
        }
        if (data.id.contains(QLatin1String("kdeconnect"), Qt::CaseInsensitive)
            || data.name.contains(QLatin1String("KDE Connect"), Qt::CaseInsensitive)) {
            return 3;
        }
        return 4;
    };

    const bool useDefaultFlatOrder = !m_showCategories || m_defaultOrder;
    std::sort(m_allKcms.begin(), m_allKcms.end(), [&](const KcmData &k1, const KcmData &k2) {
        const bool k1Desktop = k1.id == QLatin1String("open-desktop-settings");
        const bool k2Desktop = k2.id == QLatin1String("open-desktop-settings");
        if (k1Desktop != k2Desktop) {
            return !k1Desktop;
        }
        if (m_showCategories && k1.categoryOrder != k2.categoryOrder) {
            return k1.categoryOrder < k2.categoryOrder;
        }
        if (!useDefaultFlatOrder) {
            const int rank1 = connectivityRank(k1);
            const int rank2 = connectivityRank(k2);
            if (rank1 != rank2) {
                return rank1 < rank2;
            }
        }
        return QString::compare(k1.name, k2.name, Qt::CaseInsensitive) < 0;
    });
}

QVariant KcmsListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }

    switch (role) {
    case Qt::DisplayRole:
    case KcmIdRole:
        return m_kcms.at(index.row()).id;
    case KcmIconNameRole:
        return m_kcms.at(index.row()).iconName;
    case KcmDescriptionRole:
        return m_kcms.at(index.row()).description;
    case KcmNameRole:
        return m_kcms.at(index.row()).name;
    case KcmRole:
        return m_kcms.at(index.row()).id;
    case KcmPathRole:
        return m_kcms.at(index.row()).path;
    case KcmCategoryRole:
        return m_kcms.at(index.row()).category;
    case KcmCategoryNameRole:
        return m_kcms.at(index.row()).categoryName;
    case KcmKeywordsRole:
        return m_kcms.at(index.row()).keywords;
    default:
        return QVariant();
    }
}

int KcmsListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_kcms.count();
}

Qt::ItemFlags KcmsListModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    return Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled | Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

QStringList KcmsListModel::appOrder() const
{
    return m_appOrder;
}

void KcmsListModel::setAppOrder(const QStringList &order)
{
    if (m_appOrder == order) {
        return;
    }

    m_appOrder = order;
    m_appPositions.clear();
    int i = 0;
    for (const auto &app : std::as_const(m_appOrder)) {
        m_appPositions[app] = i;
        ++i;
    }
    Q_EMIT appOrderChanged();
}
