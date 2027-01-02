# SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
# SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
# SPDX-License-Identifier: GPL-2.0-or-later

kde_enable_exceptions()

add_definitions(-DTRANSLATION_DOMAIN=\"biglauncherhomescreen\")

set(homescreen_SRCS
    biglauncherhomescreen.cpp biglauncherhomescreen.h
    biglauncher_dbus.cpp biglauncher_dbus.h
    appartworkprovider.cpp appartworkprovider.h
    applicationlistmodel.cpp applicationlistmodel.h
    favslistmodel.cpp favslistmodel.h
    shortcuts.cpp shortcuts.h
    parentalcontrol.cpp parentalcontrol.h
    watchnextfeedmodel.cpp watchnextfeedmodel.h
    watchnextkindfiltermodel.cpp watchnextkindfiltermodel.h
)

# DBus Interface
qt_generate_dbus_interface(
    ${CMAKE_CURRENT_SOURCE_DIR}/biglauncher_dbus.h
    org.kde.biglauncher.xml
    OPTIONS -s -m -P
)
qt_add_dbus_adaptor(homescreen_SRCS ${CMAKE_CURRENT_BINARY_DIR}/org.kde.biglauncher.xml
                    ${CMAKE_CURRENT_SOURCE_DIR}/biglauncher_dbus.h BigLauncherDbusAdapterInterface)
qt_add_dbus_interface(homescreen_SRCS ${CMAKE_CURRENT_BINARY_DIR}/org.kde.biglauncher.xml biglauncherinterface)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.kde.biglauncher.xml DESTINATION ${KDE_INSTALL_DBUSINTERFACEDIR})
# ---

kcoreaddons_add_plugin(org.kde.bigscreen.homescreen INSTALL_NAMESPACE "plasma/applets")
target_sources(org.kde.bigscreen.homescreen PRIVATE ${homescreen_SRCS})


find_package(PlasmaQuick REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(KF6Package REQUIRED)

add_executable(plasma-bigscreen-launchpad-host launchpadhost.cpp)
target_link_libraries(plasma-bigscreen-launchpad-host
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Qml
    Qt6::Quick
    KF6::CoreAddons
    KF6::I18n
    KF6::Package
    Plasma::Plasma
    Plasma::PlasmaQuick
)
install(TARGETS plasma-bigscreen-launchpad-host ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})

find_package(LibTaskManager REQUIRED)

target_link_libraries(org.kde.bigscreen.homescreen
    Qt::Gui
    Qt::Core
    Qt::Qml
    Qt::DBus
    Qt::Network
    Qt::Quick
    KF6::DNSSD
    Plasma::Plasma
    KF6::I18n
    KF6::Notifications
    KF6::Service
    KF6::KIOWidgets
    KF6::KCMUtilsQuick
    KF6::GlobalAccel
    Plasma::Activities
    PW::LibTaskManager
    PW::KWorkspace
    Plasma::ActivitiesStats
)

if(BUILD_TESTING)
    find_package(Qt6 ${QT_MIN_VERSION} CONFIG REQUIRED COMPONENTS Test)
    add_executable(test_appartworkprovider
        ${CMAKE_SOURCE_DIR}/tests/test_appartworkprovider.cpp
        appartworkprovider.cpp appartworkprovider.h
    )
    target_include_directories(test_appartworkprovider PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(test_appartworkprovider
        Qt::Core
        Qt::Network
        Qt::Test
        KF6::Service
    )
    add_test(NAME app-artwork-provider COMMAND test_appartworkprovider)
endif()
