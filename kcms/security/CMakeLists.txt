# SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
# SPDX-License-Identifier: GPL-2.0-or-later

set(securitykcm_SRCS
    securitysettings.cpp securitysettings.h
    ${CMAKE_SOURCE_DIR}/containments/homescreen/plugin/parentalcontrol.cpp
    ${CMAKE_SOURCE_DIR}/containments/homescreen/plugin/parentalcontrol.h
)

kcmutils_add_qml_kcm(kcm_mediacenter_security SOURCES ${securitykcm_SRCS})

target_link_libraries(kcm_mediacenter_security
    Qt::Gui
    Qt::Quick
    Qt::Qml
    KF6::I18n
    KF6::KCMUtilsQuick
    KF6::CoreAddons
)

target_include_directories(kcm_mediacenter_security PRIVATE
    ${CMAKE_SOURCE_DIR}/containments/homescreen/plugin
)
