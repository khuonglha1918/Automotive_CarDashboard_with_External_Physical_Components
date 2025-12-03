cmake_minimum_required(VERSION 3.16)

project(infotainment-app VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia Quick3D SerialPort)

qt_add_executable(appinfotainment-app
    main.cpp
    controller/appcontroller.cpp
    controller/mediacontroller.cpp
    controller/navigationcontroller.cpp
    controller/climatecontroller.cpp
    controller/evdashboardcontroller.cpp
    controller/serialcontroller.cpp
    model/mediamodel.cpp
    model/navigationmodel.cpp
    model/climatemodel.cpp
    services/canbusservice.cpp
    services/bluetoothservice.cpp
    services/gpsservice.cpp
    model/playlistmodel.cpp
    rsc.qrc
)

# === Module QML ===
qt_add_qml_module(appinfotainment-app
    URI infotainment-app
    VERSION 1.0
    QML_FILES
        Main.qml
        view/HomeScreen.qml
        view/MediaScreen.qml
        view/NavigationScreen.qml
        view/ClimateScreen.qml
        view/SettingsScreen.qml
        view/Component/CustomProgressBar.qml
    SOURCES
        controller/appcontroller.h
        controller/mediacontroller.h
        controller/navigationcontroller.h
        controller/climatecontroller.h
        controller/evdashboardcontroller.h
        controller/serialcontroller.h
        model/mediamodel.h
        model/navigationmodel.h
        model/climatemodel.h
        services/canbusservice.h
        services/bluetoothservice.h
        services/gpsservice.h
        model/playlistmodel.h
        RESOURCES
)

# ==== Properties ====
set_target_properties(appinfotainment-app PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)

# ==== Link library ====
target_link_libraries(appinfotainment-app
    PRIVATE Qt6::Quick Qt6::Multimedia Qt6::SerialPort
)

# ==== Link directory ====
target_include_directories(appinfotainment-app
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/controller
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/model
)

# ==== Install ====
include(GNUInstallDirs)
install(TARGETS appinfotainment-app
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
