// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "appearancethemelistmodel.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDebug>
#include <algorithm>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QIcon>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QProcess>
#include <QProcessEnvironment>
#include <QStandardPaths>
#include <QTextStream>
#include <QUrl>

#include <KConfigGroup>
#include <KIconLoader>
#include <KIconTheme>
#include <KLocalizedString>
#include <KSvg/FrameSvg>

#include <X11/Xcursor/Xcursor.h>

namespace
{
QColor parseConfigColor(const QString &value)
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return {};
    }
    const QStringList parts = trimmed.split(QLatin1Char(','));
    if (parts.size() >= 3) {
        bool okR = false;
        bool okG = false;
        bool okB = false;
        const int r = parts.at(0).trimmed().toInt(&okR);
        const int g = parts.at(1).trimmed().toInt(&okG);
        const int b = parts.at(2).trimmed().toInt(&okB);
        if (okR && okG && okB) {
            return QColor(r, g, b);
        }
    }
    const QColor color(trimmed);
    return color.isValid() ? color : QColor();
}

QColor readConfigColor(const KSharedConfigPtr &config, const QString &groupName, const QString &key, const QColor &fallback)
{
    const KConfigGroup group(config, groupName);
    const QColor color = parseConfigColor(group.readEntry(key, QString()));
    return color.isValid() ? color : fallback;
}

QString resolvePlasmaAsset(const QString &themeDir, const QString &relativePath)
{
    const QString local = QDir(themeDir).filePath(relativePath);
    if (QFileInfo::exists(local)) {
        return local;
    }
    return QStandardPaths::locate(QStandardPaths::GenericDataLocation,
        QStringLiteral("plasma/desktoptheme/default/%1").arg(relativePath));
}

bool imageHasPixels(const QImage &image)
{
    if (image.isNull()) {
        return false;
    }
    const QImage argb = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < argb.height(); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(argb.constScanLine(y));
        for (int x = 0; x < argb.width(); ++x) {
            if (qAlpha(line[x]) > 0) {
                return true;
            }
        }
    }
    return false;
}

void paintThemeFrame(QPainter &painter, const QString &assetPath, const QString &prefix, const QRectF &rect, const QColor &fallback, qreal radius = 8.0)
{
    if (!assetPath.isEmpty()) {
        KSvg::FrameSvg frame;
        frame.setImagePath(assetPath);
        frame.setElementPrefix(prefix);
        frame.resizeFrame(rect.size());
        QImage probe(QSize(qMax(1, qRound(rect.width())), qMax(1, qRound(rect.height()))), QImage::Format_ARGB32_Premultiplied);
        probe.fill(Qt::transparent);
        {
            QPainter probePainter(&probe);
            frame.paintFrame(&probePainter, QRectF(QPointF(0, 0), rect.size()));
        }
        if (imageHasPixels(probe)) {
            painter.drawImage(rect, probe);
            return;
        }
    }
    painter.save();
    painter.setPen(QPen(QColor(128, 128, 128, 95), 1));
    painter.setBrush(fallback);
    painter.drawRoundedRect(rect, radius, radius);
    painter.restore();
}

void drawPreviewText(QPainter &painter, const QRectF &rect, const QString &text, const QColor &color, int pixelSize, bool bold = false, int alignment = Qt::AlignLeft | Qt::AlignVCenter)
{
    QFont font;
    font.setPixelSize(pixelSize);
    font.setBold(bold);
    painter.setFont(font);
    painter.setPen(color);
    painter.drawText(rect, alignment, text);
}

QString userConfigPath(const QString &fileName)
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)).filePath(fileName);
}

KSharedConfig::Ptr openUserConfig(const QString &fileName)
{
    return KSharedConfig::openConfig(userConfigPath(fileName), KConfig::SimpleConfig);
}

QProcessEnvironment environmentWithoutBigscreenOverlay()
{
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    const QString overlayDir = QDir(QDir::homePath() + QStringLiteral("/.config/plasma-bigscreen")).absolutePath();
    const QString defaultsDir = QDir(QDir::homePath() + QStringLiteral("/.config/kdedefaults")).absolutePath();
    QStringList configDirs = env.value(QStringLiteral("XDG_CONFIG_DIRS")).split(QLatin1Char(':'), Qt::SkipEmptyParts);
    configDirs.removeAll(overlayDir);
    configDirs.removeAll(defaultsDir);
    if (configDirs.isEmpty()) {
        env.remove(QStringLiteral("XDG_CONFIG_DIRS"));
    } else {
        env.insert(QStringLiteral("XDG_CONFIG_DIRS"), configDirs.join(QLatin1Char(':')));
    }
    return env;
}
}

ThemeListModel::ThemeListModel(Kind kind, QObject *parent)
    : QAbstractListModel(parent)
    , m_kind(kind)
{
    reload();
}

QHash<int, QByteArray> ThemeListModel::roleNames() const
{
    return {
        {DisplayNameRole, "displayNameRole"},
        {ThemeIdRole, "themeIdRole"},
    };
}

int ThemeListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_themes.count();
}

QVariant ThemeListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_themes.count()) {
        return {};
    }
    const ThemeInfo &theme = m_themes.at(index.row());
    switch (role) {
    case DisplayNameRole:
        return theme.displayName;
    case ThemeIdRole:
        return theme.id;
    default:
        return {};
    }
}

QString ThemeListModel::currentTheme() const
{
    return m_currentTheme;
}

QString ThemeListModel::readCurrentTheme() const
{
    switch (m_kind) {
    case IconThemes: {
        KSharedConfigPtr kdeglobals = openUserConfig(QStringLiteral("kdeglobals"));
        return KConfigGroup(kdeglobals, QStringLiteral("Icons")).readEntry("Theme", QStringLiteral("breeze"));
    }
    case PlasmaStyles: {
        KSharedConfigPtr plasmarc = openUserConfig(QStringLiteral("plasmarc"));
        return KConfigGroup(plasmarc, QStringLiteral("Theme")).readEntry("name", QStringLiteral("default"));
    }
    case CursorThemes: {
        KSharedConfigPtr kcminputrc = openUserConfig(QStringLiteral("kcminputrc"));
        QString theme = KConfigGroup(kcminputrc, QStringLiteral("Mouse")).readEntry("cursorTheme", QString());
        if (theme.isEmpty()) {
            theme = KConfigGroup(kcminputrc, QStringLiteral("KDE")).readEntry("cursorTheme", QStringLiteral("breeze_cursors"));
        }
        return theme;
    }
    }
    return {};
}

QString ThemeListModel::readIconThemeName(const QString &dir) const
{
    QFile indexFile(QDir(dir).filePath(QStringLiteral("index.theme")));
    if (!indexFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QFileInfo(dir).fileName();
    }
    if (m_kind == PlasmaStyles) {
        QFile metadataFile(QDir(dir).filePath(QStringLiteral("metadata.json")));
        if (metadataFile.open(QIODevice::ReadOnly)) {
            const QJsonObject kplugin = QJsonDocument::fromJson(metadataFile.readAll()).object().value(QStringLiteral("KPlugin")).toObject();
            const QString name = kplugin.value(QStringLiteral("Name")).toString();
            if (!name.isEmpty()) {
                return name;
            }
        }
        return QFileInfo(dir).fileName();
    }
    bool inIconTheme = false;
    QTextStream stream(&indexFile);
    while (!stream.atEnd()) {
        const QString line = stream.readLine().trimmed();
        if (line.startsWith(QLatin1Char('['))) {
            inIconTheme = line == QLatin1String("[Icon Theme]");
            continue;
        }
        if (inIconTheme && line.startsWith(QLatin1String("Name="))) {
            const QString name = line.mid(5).trimmed();
            if (!name.isEmpty()) {
                return name;
            }
        }
    }
    return QFileInfo(dir).fileName();
}

void ThemeListModel::reload()
{
    QList<ThemeInfo> themes;
    QStringList seenIds;

    auto addThemeDir = [&](const QString &basePath, bool requireCursors) {
        QDir baseDir(basePath);
        if (!baseDir.exists()) {
            return;
        }
        const QStringList dirs = baseDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        for (const QString &entry : dirs) {
            const QString dirPath = baseDir.filePath(entry);
            if (seenIds.contains(entry)) {
                continue;
            }
            if (requireCursors) {
                if (!QFileInfo::exists(QDir(dirPath).filePath(QStringLiteral("cursors/left_ptr")))) {
                    continue;
                }
            } else if (m_kind == IconThemes) {
                if (!QFileInfo::exists(QDir(dirPath).filePath(QStringLiteral("index.theme")))) {
                    continue;
                }
                const QStringList subDirs = QDir(dirPath).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
                const bool hasIconContent = std::any_of(subDirs.cbegin(), subDirs.cend(), [](const QString &sub) {
                    return !sub.startsWith(QLatin1String("cursors"));
                });
                if (!hasIconContent) {
                    continue;
                }
            } else if (m_kind == PlasmaStyles) {
                if (!QFileInfo::exists(QDir(dirPath).filePath(QStringLiteral("metadata.json")))
                    && !QFileInfo::exists(QDir(dirPath).filePath(QStringLiteral("metadata.desktop")))) {
                    continue;
                }
            }

            ThemeInfo info;
            info.id = entry;
            info.displayName = readIconThemeName(dirPath);
            info.path = dirPath;
            if (m_kind == CursorThemes && info.displayName == info.id) {
                info.displayName = entry;
            }
            themes.append(info);
            seenIds.append(entry);
        }
    };

    if (m_kind == IconThemes || m_kind == CursorThemes) {
        const QStringList locations = QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation);
        for (const QString &location : locations) {
            addThemeDir(QDir(location).filePath(QStringLiteral("icons")), m_kind == CursorThemes);
        }
        addThemeDir(QDir(QDir::homePath()).filePath(QStringLiteral(".icons")), m_kind == CursorThemes);
    } else {
        const QStringList locations = QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation);
        for (const QString &location : locations) {
            addThemeDir(QDir(location).filePath(QStringLiteral("plasma/desktoptheme")), false);
        }
    }

    std::sort(themes.begin(), themes.end(), [](const ThemeInfo &a, const ThemeInfo &b) {
        return QString::localeAwareCompare(a.displayName, b.displayName) < 0;
    });
    QStringList seenDisplayNames;
    themes.erase(std::remove_if(themes.begin(), themes.end(), [&](const ThemeInfo &theme) {
        if (seenDisplayNames.contains(theme.displayName)) {
            return true;
        }
        seenDisplayNames.append(theme.displayName);
        return false;
    }), themes.end());

    beginResetModel();
    m_themes = themes;
    endResetModel();
    m_previewCache.clear();
    updateCurrentTheme();
}

void ThemeListModel::updateCurrentTheme()
{
    const QString current = readCurrentTheme();
    if (current != m_currentTheme) {
        m_currentTheme = current;
        Q_EMIT currentThemeChanged();
    }
}

void ThemeListModel::applyIconTheme(const QString &themeId)
{
    KSharedConfigPtr kdeglobals = openUserConfig(QStringLiteral("kdeglobals"));
    KConfigGroup group(kdeglobals, QStringLiteral("Icons"));
    group.writeEntry("Theme", themeId, KConfigGroup::Notify);
    kdeglobals->sync();
    KIconTheme::reconfigure();
    KIconLoader::global()->reconfigure(QString());
    for (int group = KIconLoader::FirstGroup; group <= KIconLoader::Dialog; ++group) {
        KIconLoader::emitChange(static_cast<KIconLoader::Group>(group));
    }
}

void ThemeListModel::applyPlasmaStyle(const QString &themeId)
{
    QProcess process;
    process.setProcessEnvironment(environmentWithoutBigscreenOverlay());
    process.start(QStringLiteral("plasma-apply-desktoptheme"), {themeId});
    if (process.waitForStarted() && process.waitForFinished(15000) && process.exitCode() == 0) {
        return;
    }
    qWarning() << "plasma-apply-desktoptheme failed, writing config directly:" << themeId
               << process.readAllStandardError() << process.readAllStandardOutput();
    KSharedConfigPtr plasmarc = openUserConfig(QStringLiteral("plasmarc"));
    KConfigGroup group(plasmarc, QStringLiteral("Theme"));
    group.writeEntry("name", themeId, KConfigGroup::Notify);
    plasmarc->sync();
}

bool ThemeListModel::applyCursorTheme(const QString &themeId)
{
    QProcess process;
    process.setProcessEnvironment(environmentWithoutBigscreenOverlay());
    process.start(QStringLiteral("plasma-apply-cursortheme"), {themeId});
    const bool applied = process.waitForStarted() && process.waitForFinished(15000) && process.exitCode() == 0;
    if (!applied) {
        qWarning() << "plasma-apply-cursortheme failed, writing config directly:" << themeId
                   << process.readAllStandardError() << process.readAllStandardOutput();
    }
    // Keep the user's config authoritative even if the helper refused because
    // a stale overlay or default made it think nothing changed.
    KSharedConfigPtr kcminputrc = openUserConfig(QStringLiteral("kcminputrc"));
    KConfigGroup mouseGroup(kcminputrc, QStringLiteral("Mouse"));
    mouseGroup.writeEntry("cursorTheme", themeId, KConfigGroup::Notify);
    KConfigGroup kdeGroup(kcminputrc, QStringLiteral("KDE"));
    kdeGroup.writeEntry("cursorTheme", themeId, KConfigGroup::Notify);
    kcminputrc->sync();
    // Notify KWin/Plasma the same way plasma-apply-cursortheme does, so the
    // live cursor updates even when the helper short-circuits on "already set".
    QDBusMessage message = QDBusMessage::createSignal(QStringLiteral("/KGlobalSettings"),
                                                      QStringLiteral("org.kde.KGlobalSettings"),
                                                      QStringLiteral("notifyChange"));
    message.setArguments({5, 0});
    QDBusConnection::sessionBus().send(message);
    return true;
}

bool ThemeListModel::setTheme(const QString &themeId)
{
    if (themeId.isEmpty()) {
        return false;
    }
    bool found = false;
    for (const ThemeInfo &theme : std::as_const(m_themes)) {
        if (theme.id == themeId) {
            found = true;
            break;
        }
    }
    if (!found) {
        return false;
    }

    switch (m_kind) {
    case IconThemes:
        applyIconTheme(themeId);
        break;
    case PlasmaStyles:
        applyPlasmaStyle(themeId);
        break;
    case CursorThemes:
        applyCursorTheme(themeId);
        break;
    }
    updateCurrentTheme();
    return true;
}


int ThemeListModel::indexOfTheme(const QString &themeId) const
{
    for (int i = 0; i < m_themes.size(); ++i) {
        if (m_themes.at(i).id == themeId) {
            return i;
        }
    }
    return -1;
}

QString ThemeListModel::themeIdAt(int row) const
{
    if (row < 0 || row >= m_themes.size()) {
        return {};
    }
    return m_themes.at(row).id;
}

QString ThemeListModel::displayNameAt(int row) const
{
    if (row < 0 || row >= m_themes.size()) {
        return {};
    }
    return m_themes.at(row).displayName;
}

QString ThemeListModel::previewImage(const QString &themeId)
{
    if (m_previewCache.contains(themeId)) {
        return m_previewCache.value(themeId);
    }
    const auto it = std::find_if(m_themes.cbegin(), m_themes.cend(), [&](const ThemeInfo &theme) {
        return theme.id == themeId;
    });
    if (it == m_themes.cend()) {
        return {};
    }

    QImage preview;
    switch (m_kind) {
    case IconThemes:
        preview = renderIconPreview(it->path, it->id);
        break;
    case PlasmaStyles:
        preview = renderPlasmaStylePreview(it->path, it->id);
        break;
    case CursorThemes:
        preview = renderCursorPreview(it->path, it->id);
        break;
    }
    const QString url = cachePreviewImage(themeId, preview);
    m_previewCache.insert(themeId, url);
    return url;
}

QString ThemeListModel::cachePreviewImage(const QString &themeId, const QImage &image) const
{
    if (image.isNull()) {
        return {};
    }
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    if (cacheDir.isEmpty()) {
        cacheDir = QDir::tempPath() + QStringLiteral("/plasma-bigscreen-settings");
    }
    cacheDir += QStringLiteral("/theme-previews");
    QDir().mkpath(cacheDir);

    QString safeId = themeId;
    for (QChar &ch : safeId) {
        if (!ch.isLetterOrNumber() && ch != QLatin1Char('-') && ch != QLatin1Char('_')) {
            ch = QLatin1Char('_');
        }
    }
    QString kindName;
    switch (m_kind) {
    case IconThemes:
        kindName = QStringLiteral("icons");
        break;
    case PlasmaStyles:
        kindName = QStringLiteral("plasma");
        break;
    case CursorThemes:
        kindName = QStringLiteral("cursors");
        break;
    }
    const QString filePath = QDir(cacheDir).filePath(QStringLiteral("v3-%1-%2.png").arg(kindName, safeId));
    image.save(filePath, "PNG");
    return QUrl::fromLocalFile(filePath).toString();
}

QImage ThemeListModel::renderIconPreview(const QString &themeDir, const QString &themeId) const
{
    Q_UNUSED(themeDir)
    QImage image(600, 240, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    painter.setPen(QPen(QColor(255, 255, 255, 38), 1));
    painter.setBrush(QColor(42, 43, 46, 240));
    painter.drawRoundedRect(QRectF(2, 2, 596, 236), 18, 18);

    QStringList themeIds = {themeId};
    {
        KIconTheme primaryTheme(themeId);
        const QStringList inheritedThemes = primaryTheme.inherits();
        for (const QString &inherited : inheritedThemes) {
            if (!inherited.isEmpty() && !themeIds.contains(inherited)) {
                themeIds.append(inherited);
            }
        }
    }
    const QStringList iconNames = {
        QStringLiteral("system-file-manager"),
        QStringLiteral("utilities-terminal"),
        QStringLiteral("preferences-system"),
        QStringLiteral("user-home"),
        QStringLiteral("folder"),
        QStringLiteral("audio-volume-high"),
        QStringLiteral("network-wireless"),
        QStringLiteral("battery-good"),
        QStringLiteral("text-editor"),
        QStringLiteral("web-browser"),
        QStringLiteral("package-x-generic"),
        QStringLiteral("dialog-information"),
        QStringLiteral("video-display"),
        QStringLiteral("camera-photo"),
        QStringLiteral("media-playback-start"),
        QStringLiteral("document-open"),
    };

    struct IconPreview {
        QPixmap pixmap;
    };
    QList<IconPreview> icons;
    for (const QString &candidateId : themeIds) {
        if (icons.size() >= 8) {
            break;
        }
        KIconTheme iconTheme(candidateId);
        for (const QString &name : iconNames) {
            if (icons.size() >= 8) {
                break;
            }
            const QString path = iconTheme.iconPathByName(name, 96, KIconLoader::MatchBest);
            if (path.isEmpty() || !QFileInfo::exists(path)) {
                continue;
            }
            const QPixmap pixmap = QIcon(path).pixmap(96, 96);
            if (!pixmap.isNull()) {
                icons.append({pixmap});
            }
        }
        if (icons.size() < 8) {
            const QString example = iconTheme.example();
            if (!example.isEmpty()) {
                const QString path = iconTheme.iconPathByName(example, 96, KIconLoader::MatchBest);
                if (!path.isEmpty() && QFileInfo::exists(path)) {
                    const QPixmap pixmap = QIcon(path).pixmap(96, 96);
                    if (!pixmap.isNull()) {
                        icons.append({pixmap});
                    }
                }
            }
        }
        if (icons.isEmpty()) {
            const QStringList paths = iconTheme.queryIcons(64, KIconLoader::Any);
            for (const QString &path : paths) {
                if (icons.size() >= 8) {
                    break;
                }
                const QPixmap pixmap = QIcon(path).pixmap(96, 96);
                if (!pixmap.isNull()) {
                    icons.append({pixmap});
                }
            }
        }
    }

    if (icons.isEmpty()) {
        drawPreviewText(painter, QRectF(0, 0, 600, 240), QStringLiteral("No icon preview available"),
            QColor(220, 220, 220), 20, false, Qt::AlignCenter);
        return image;
    }

    const int columns = 4;
    const qreal cellWidth = 576.0 / columns;
    const qreal cellHeight = 104.0;
    const qreal startX = 12.0;
    const qreal startY = 16.0;
    for (int i = 0; i < icons.size(); ++i) {
        const int col = i % columns;
        const int row = i / columns;
        const QRectF cell(startX + col * cellWidth, startY + row * cellHeight, cellWidth, cellHeight);
        const QPixmap scaled = icons.at(i).pixmap.scaled(QSize(82, 82), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        const QRectF target(cell.center().x() - scaled.width() / 2.0,
            cell.center().y() - scaled.height() / 2.0,
            scaled.width(), scaled.height());
        painter.drawPixmap(target, scaled, QRectF(scaled.rect()));
    }
    return image;
}

QImage ThemeListModel::renderPlasmaStylePreview(const QString &themeDir, const QString &themeId) const
{
    Q_UNUSED(themeId)
    QImage image(600, 240, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);

    const QString colorsPath = QDir(themeDir).filePath(QStringLiteral("colors"));
    const bool useThemeAssets = QFileInfo::exists(QDir(themeDir).filePath(QStringLiteral("widgets/background.svgz")));
    auto themeAsset = [&](const QString &relativePath) {
        return useThemeAssets ? resolvePlasmaAsset(themeDir, relativePath) : QString();
    };
    const KSharedConfigPtr config = QFileInfo::exists(colorsPath)
        ? KSharedConfig::openConfig(colorsPath, KConfig::SimpleConfig)
        : KSharedConfig::openConfig(QStringLiteral("kdeglobals"));

    const QColor windowBg = readConfigColor(config, QStringLiteral("Colors:Window"), QStringLiteral("BackgroundNormal"), QColor(32, 33, 36));
    const QColor viewBg = readConfigColor(config, QStringLiteral("Colors:View"), QStringLiteral("BackgroundNormal"), QColor(42, 43, 46));
    const QColor buttonBg = readConfigColor(config, QStringLiteral("Colors:Button"), QStringLiteral("BackgroundNormal"), QColor(55, 57, 61));
    const QColor selectionBg = readConfigColor(config, QStringLiteral("Colors:Selection"), QStringLiteral("BackgroundNormal"), QColor(61, 174, 233));
    const QColor text = readConfigColor(config, QStringLiteral("Colors:Window"), QStringLiteral("ForegroundNormal"), QColor(245, 245, 245));
    const QColor viewText = readConfigColor(config, QStringLiteral("Colors:View"), QStringLiteral("ForegroundNormal"), text);
    const QColor buttonText = readConfigColor(config, QStringLiteral("Colors:Button"), QStringLiteral("ForegroundNormal"), text);

    QPainter painter(&image);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QPainterPath clipPath;
    clipPath.addRoundedRect(QRectF(0, 0, 600, 240), 18, 18);
    painter.setClipPath(clipPath);
    painter.fillRect(image.rect(), windowBg.darker(135));

    const QRectF panelRect(12, 194, 576, 36);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/panel-background.svgz")),
        QStringLiteral("south"), panelRect, windowBg.darker(110), 10);
    drawPreviewText(painter, QRectF(32, 194, 120, 36), QStringLiteral("12:30"), text, 16, true);
    drawPreviewText(painter, QRectF(436, 194, 132, 36), QStringLiteral("Desktop"), text, 14, false,
        Qt::AlignRight | Qt::AlignVCenter);

    const QRectF windowRect(24, 16, 552, 166);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/background.svgz")),
        QString(), windowRect, windowBg, 14);
    drawPreviewText(painter, QRectF(48, 28, 420, 34), QStringLiteral("Plasma style"), text, 22, true);

    const QRectF rowRect(44, 72, 512, 48);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/listitem.svgz")),
        QStringLiteral("normal"), rowRect, viewBg, 8);
    drawPreviewText(painter, QRectF(64, 72, 300, 48), QStringLiteral("Selected item"), viewText, 18);

    const QRectF buttonRect(44, 132, 148, 34);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/button.svgz")),
        QStringLiteral("normal"), buttonRect, buttonBg, 8);
    drawPreviewText(painter, buttonRect, QStringLiteral("Button"), buttonText, 16, false, Qt::AlignCenter);

    const QRectF switchRect(212, 136, 64, 26);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/switch.svgz")),
        QStringLiteral("active"), switchRect, selectionBg, 13);
    painter.setPen(QPen(QColor(255, 255, 255, 70), 1));
    painter.setBrush(QColor(240, 240, 240));
    painter.drawEllipse(QPointF(switchRect.right() - 16, switchRect.center().y()), 10, 10);

    const QRectF grooveRect(300, 147, 190, 8);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/slider.svgz")),
        QStringLiteral("groove"), grooveRect, QColor(255, 255, 255, 45), 4);
    const QRectF highlightRect(300, 147, 112, 8);
    paintThemeFrame(painter, themeAsset(QStringLiteral("widgets/slider.svgz")),
        QStringLiteral("groove-highlight"), highlightRect, selectionBg, 4);
    painter.setPen(QPen(QColor(255, 255, 255, 90), 1));
    painter.setBrush(selectionBg);
    painter.drawEllipse(QPointF(highlightRect.right(), grooveRect.center().y()), 8, 8);

    painter.end();
    return image;
}

QImage ThemeListModel::renderCursorPreview(const QString &themeDir, const QString &themeId) const
{
    Q_UNUSED(themeId)
    QImage image(600, 240, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    painter.setPen(QPen(QColor(255, 255, 255, 38), 1));
    painter.setBrush(QColor(42, 43, 46, 240));
    painter.drawRoundedRect(QRectF(2, 2, 596, 236), 18, 18);

    struct CursorSample {
        const char *name;
        const char *fallbackName;
        const char *label;
    };
    const CursorSample samples[] = {
        {"left_ptr", "default", "Pointer"},
        {"hand2", "hand1", "Hand"},
        {"text", "ibeam", "Text"},
        {"wait", "watch", "Loading"},
        {"size_hor", "size_ver", "Resize"},
        {"move", "fleur", "Move"},
    };

    const QDir cursorsDir(QDir(themeDir).filePath(QStringLiteral("cursors")));
    const int columns = 3;
    const qreal cellWidth = 188.0;
    const qreal cellHeight = 104.0;
    const qreal startX = 12.0;
    const qreal startY = 12.0;

    int drawn = 0;
    for (const CursorSample &sample : samples) {
        QString cursorPath = cursorsDir.filePath(QString::fromLatin1(sample.name));
        if (!QFileInfo::exists(cursorPath)) {
            cursorPath = cursorsDir.filePath(QString::fromLatin1(sample.fallbackName));
        }
        if (!QFileInfo::exists(cursorPath)) {
            continue;
        }
        const QString canonical = QFileInfo(cursorPath).canonicalFilePath();
        const QString loadPath = canonical.isEmpty() ? cursorPath : canonical;
        XcursorImage *cursorImage = XcursorFilenameLoadImage(loadPath.toLocal8Bit().constData(), 80);
        if (!cursorImage) {
            continue;
        }
        QImage decoded(reinterpret_cast<const uchar *>(cursorImage->pixels),
            static_cast<int>(cursorImage->width), static_cast<int>(cursorImage->height),
            static_cast<int>(cursorImage->width * 4), QImage::Format_ARGB32_Premultiplied);
        const QImage cursor = decoded.copy();
        XcursorImageDestroy(cursorImage);

        const int col = drawn % columns;
        const int row = drawn / columns;
        const QRectF cell(startX + col * cellWidth, startY + row * cellHeight, cellWidth, cellHeight);
        painter.setPen(QPen(QColor(255, 255, 255, 22), 1));
        painter.setBrush(QColor(255, 255, 255, 14));
        painter.drawRoundedRect(cell, 10, 10);

        const QSize targetSize = cursor.size().scaled(QSize(68, 62), Qt::KeepAspectRatio);
        const QRectF targetRect(cell.center().x() - targetSize.width() / 2.0,
            cell.top() + 12 + (62 - targetSize.height()) / 2.0,
            targetSize.width(), targetSize.height());
        painter.drawImage(targetRect, cursor);
        drawPreviewText(painter, QRectF(cell.left(), cell.bottom() - 28, cell.width(), 24),
            QString::fromLatin1(sample.label), QColor(225, 225, 225), 15, false, Qt::AlignCenter);
        ++drawn;
    }

    if (drawn == 0) {
        drawPreviewText(painter, QRectF(0, 0, 600, 240), QStringLiteral("No cursor preview available"),
            QColor(220, 220, 220), 20, false, Qt::AlignCenter);
    }
    painter.end();
    return image;
}
