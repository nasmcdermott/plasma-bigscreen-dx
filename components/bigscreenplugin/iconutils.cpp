// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "iconutils.h"

#include <QFile>
#include <QIcon>
#include <QImage>
#include <QUrl>
#include <algorithm>

#include <KIconLoader>

BigscreenIconUtils::BigscreenIconUtils(QObject *parent)
    : QObject(parent)
{
}

bool BigscreenIconUtils::isMonochrome(const QString &iconName)
{
    if (iconName.isEmpty()) {
        return false;
    }

    const QString cacheKey = QIcon::themeName() + QLatin1Char('\n') + iconName;
    const auto it = m_cache.constFind(cacheKey);
    if (it != m_cache.constEnd()) {
        return it.value();
    }

    const bool result = detectMonochrome(iconName);
    m_cache.insert(cacheKey, result);
    return result;
}

bool BigscreenIconUtils::detectMonochrome(const QString &iconName) const
{
    QIcon icon = KIconLoader::global()->loadIcon(iconName, KIconLoader::NoGroup, 64);
    if (icon.isNull()) {
        icon = QIcon::fromTheme(iconName);
    }
    if (icon.isNull()) {
        QString path = iconName;
        if (path.startsWith(QLatin1String("file:"))) {
            path = QUrl(path).toLocalFile();
        }
        if (QFile::exists(path)) {
            icon = QIcon(path);
        }
    }
    if (icon.isNull()) {
        return false;
    }

    const QImage image = icon.pixmap(64, 64).toImage().convertToFormat(QImage::Format_ARGB32);
    if (image.isNull()) {
        return false;
    }

    int opaquePixels = 0;
    int minGray = 255;
    int maxGray = 0;
    for (int y = 0; y < image.height(); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(image.constScanLine(y));
        for (int x = 0; x < image.width(); ++x) {
            const QRgb pixel = line[x];
            if (qAlpha(pixel) < 24) {
                continue;
            }
            ++opaquePixels;
            const int red = qRed(pixel);
            const int green = qGreen(pixel);
            const int blue = qBlue(pixel);
            const int maxChannel = std::max({red, green, blue});
            const int minChannel = std::min({red, green, blue});
            if (maxChannel - minChannel > 24) {
                return false;
            }
            // A true mask/symbolic icon uses one foreground colour. Reject
            // greyscale artwork with multiple tones/gradients (for example the
            // full-colour keyboard icon used for the On-Screen Keyboard KCM),
            // which would lose its shading if turned into a single-colour mask.
            const int gray = (red + green + blue) / 3;
            minGray = std::min(minGray, gray);
            maxGray = std::max(maxGray, gray);
            if (maxGray - minGray > 24) {
                return false;
            }
        }
    }
    return opaquePixels > 0;
}
