# SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
# SPDX-License-Identifier: GPL-2.0-or-later

ecm_add_qml_module(controllerhandlerplugin URI org.kde.bigscreen.controllerhandler GENERATE_PLUGIN_SOURCE)

target_sources(controllerhandlerplugin PRIVATE
    controllerhandlerstatus.cpp
    controllerhandlerstatus.h
    cursornavigationshortcuts.cpp
    cursornavigationshortcuts.h
)

target_link_libraries(controllerhandlerplugin
    PUBLIC
        Qt::Core
        KF6::GlobalAccel
    PRIVATE
        Qt::Qml
        Qt::Quick
        Qt::DBus
        KF6::I18n
)

ecm_finalize_qml_module(controllerhandlerplugin)
