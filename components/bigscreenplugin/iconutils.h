// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QHash>
#include <QObject>
#include <qqmlregistration.h>

/*!
   \qmltype IconUtils
   \inqmlmodule org.kde.bigscreen

   \brief Utilities for inspecting the icons rendered by the active icon theme.

   Focus contrast inversion should only recolour monochrome icons. Full-colour
   application, widget and device artwork must remain untouched.
 */
class BigscreenIconUtils : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(IconUtils)
    QML_SINGLETON

public:
    explicit BigscreenIconUtils(QObject *parent = nullptr);

    /*!
       Returns true when the named icon resolves to an icon whose visible
       pixels are grayscale (or white/black), and can safely be treated as a
       recolourable mask. Unknown or full-colour icons return false.
     */
    Q_INVOKABLE bool isMonochrome(const QString &iconName);

private:
    bool detectMonochrome(const QString &iconName) const;

    QHash<QString, bool> m_cache;
};
