# Install script for directory: /home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "0")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so"
         RPATH "\$ORIGIN/../../../../lib64")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE MODULE FILES "/home/nostoid/projects/plasma-bigscreen-dx/build-cn/bin/org/kde/bigscreen/libbigscreenplugin.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so"
         OLD_RPATH ":::::::::::::::::::::::::"
         NEW_RPATH "\$ORIGIN/../../../../lib64")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen/libbigscreenplugin.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE FILES "/home/nostoid/projects/plasma-bigscreen-dx/build-cn/bin/org/kde/bigscreen/qmldir")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE FILES "/home/nostoid/projects/plasma-bigscreen-dx/build-cn/bin/org/kde/bigscreen/bigscreenplugin.qmltypes")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "Button.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/Button.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "ButtonDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/ButtonDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "ComboBoxDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/ComboBoxDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "DelegateBackground.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/DelegateBackground.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "Dialog.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/Dialog.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "DialogButtonBox.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/DialogButtonBox.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "ItemDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/ItemDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "PopupBackground.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/PopupBackground.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "ScrollablePage.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/ScrollablePage.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "SidebarOverlay.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/SidebarOverlay.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "SidebarOverlayHeader.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/SidebarOverlayHeader.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "SwitchDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/SwitchDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "TextDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/TextDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "TextField.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/TextField.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "Units.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/controls/Units.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "AbstractDelegate.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/AbstractDelegate.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "NavigationSoundEffects.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/NavigationSoundEffects.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "NavigationRumble.qml" FILES "/home/nostoid/projects/plasma-bigscreen-dx/components/bigscreenplugin/qml/NavigationRumble.qml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "plasma-bigscreen" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/qt6/qml/org/kde/bigscreen" TYPE FILE RENAME "kde-qmlmodule.version" FILES "/home/nostoid/projects/plasma-bigscreen-dx/build-cn/components/bigscreenplugin/bigscreenplugin-kde-qmlmodule.version")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/nostoid/projects/plasma-bigscreen-dx/build-cn/components/bigscreenplugin/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
