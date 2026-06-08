include(/home/ad/Documents/CPP/QT/AMS/build/Desktop_Qt_6_5_3_GCC_64bit-Debug/.qt/QtDeploySupport.cmake)
include("${CMAKE_CURRENT_LIST_DIR}/AMS-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_ALL_MODULES_FOUND_VIA_FIND_PACKAGE "Core;DBus;Gui;Widgets")

qt6_deploy_runtime_dependencies(
    EXECUTABLE /home/ad/Documents/CPP/QT/AMS/build/Desktop_Qt_6_5_3_GCC_64bit-Debug/AMS
    GENERATE_QT_CONF
)
