# CMake generated Testfile for 
# Source directory: /home/nostoid/projects/plasma-bigscreen-dx
# Build directory: /home/nostoid/projects/plasma-bigscreen-dx/build-cn
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[appstreamtest]=] "/usr/bin/cmake" "-DAPPSTREAMCLI=/usr/bin/appstreamcli" "-DINSTALL_FILES=/home/nostoid/projects/plasma-bigscreen-dx/build-cn/install_manifest.txt" "-P" "/usr/share/ECM/kde-modules/appstreamtest.cmake")
set_tests_properties([=[appstreamtest]=] PROPERTIES  _BACKTRACE_TRIPLES "/usr/share/ECM/kde-modules/KDECMakeSettings.cmake;177;add_test;/usr/share/ECM/kde-modules/KDECMakeSettings.cmake;195;appstreamtest;/usr/share/ECM/kde-modules/KDECMakeSettings.cmake;0;;/home/nostoid/projects/plasma-bigscreen-dx/CMakeLists.txt;28;include;/home/nostoid/projects/plasma-bigscreen-dx/CMakeLists.txt;0;")
subdirs("bin")
subdirs("containments")
subdirs("kcms")
subdirs("components")
subdirs("sounds")
subdirs("envmanager")
subdirs("uvcviewer")
subdirs("settingsapp")
subdirs("webapp-viewer")
subdirs("inputhandler")
subdirs("kded")
subdirs("linkredirector")
