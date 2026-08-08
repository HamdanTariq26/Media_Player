cmake_minimum_required(VERSION 3.19)
project(MediaPlayer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Multimedia MultimediaWidgets)


qt_standard_project_setup()

set(CMAKE_AUTORCC ON)

qt_add_executable(MediaPlayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    background.h background.cpp background.ui
    Backgrounds.qrc
    thumbnails.qrc
    Icon.qrc
    userdata.h userdata.cpp




)

target_link_libraries(MediaPlayer
    PRIVATE
    Qt::Core
    Qt::Widgets
    Qt::Multimedia
    Qt::MultimediaWidgets
)

include(GNUInstallDirs)

install(TARGETS MediaPlayer
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MediaPlayer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

if(WIN32)
    list(APPEND SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/app_icon.rc")
endif()


install(SCRIPT ${deploy_script})

