cmake_minimum_required(VERSION 3.16)

project(infotainment-app VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia)


qt_add_executable(appinfotainment-app
    main.cpp
    rsc.qrc
)

qt_add_qml_module(appinfotainment-app
    URI infotainment-app
    VERSION 1.0
    QML_FILES
        Main.qml
        QML_FILES view/HomeScreen.qml
        QML_FILES view/MediaScreen.qml
        QML_FILES view/NavigationScreen.qml
        QML_FILES view/ClimateScreen.qml
        QML_FILES view/SettingsScreen.qml
        SOURCES controller/appcontroller.h controller/appcontroller.cpp
        SOURCES controller/mediacontroller.h controller/mediacontroller.cpp
        SOURCES controller/navigationcontroller.h controller/navigationcontroller.cpp
        SOURCES controller/climatecontroller.h controller/climatecontroller.cpp
        SOURCES model/mediamodel.h model/mediamodel.cpp
        SOURCES model/navigationmodel.h model/navigationmodel.cpp
        SOURCES model/climatemodel.h model/climatemodel.cpp
        SOURCES services/canbusservice.h services/canbusservice.cpp
        SOURCES services/bluetoothservice.h services/bluetoothservice.cpp
        SOURCES services/gpsservice.h services/gpsservice.cpp
        QML_FILES view/Component/CustomProgressBar.qml
        RESOURCES rsc.qrc
        SOURCES model/playlistmodel.h model/playlistmodel.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appinfotainment-app PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appinfotainment-app
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appinfotainment-app
    PRIVATE Qt6::Quick Qt6::Multimedia
)

include(GNUInstallDirs)
install(TARGETS appinfotainment-app
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
