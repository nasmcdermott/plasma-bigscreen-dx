# SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
# SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
# SPDX-License-Identifier: GPL-2.0-or-later

pkg_check_modules(XCURSOR REQUIRED IMPORTED_TARGET xcursor)

set(bigscreensettings_SRCS
    bigscreensettings.cpp bigscreensettings.h
    colorschemelistmodel.cpp colorschemelistmodel.h
    appearancethemelistmodel.cpp appearancethemelistmodel.h
    timedated_interface.cpp timedated_interface.h
    webbrowseroptionmodel.cpp webbrowseroptionmodel.h
    launchpadoptionmodel.cpp launchpadoptionmodel.h
)

kcmutils_add_qml_kcm(kcm_mediacenter_bigscreen_settings SOURCES ${bigscreensettings_SRCS})

qt_add_resources(kcm_mediacenter_bigscreen_settings "bigscreen_bundled_colorschemes"
    PREFIX "/"
    BASE data
    FILES data/BigscreenAMOLED.colors
)

install(FILES data/BigscreenAMOLED.colors DESTINATION ${KDE_INSTALL_DATADIR}/color-schemes)

target_link_libraries(kcm_mediacenter_bigscreen_settings
    Qt::DBus
    Qt::Gui
    Qt::Quick
    Qt::Qml
    KF6::ConfigCore
    KF6::Svg
    Plasma::Plasma
    KF6::I18n
    KF6::KCMUtilsQuick
    KF6::ColorScheme
    KF6::IconThemes
    KF6::CoreAddons
    KF6::Service
    PkgConfig::XCURSOR
)
