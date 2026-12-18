cmake_minimum_required(VERSION 3.16)

project(3D-programmering VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL)

qt_add_executable(3D-programmering
    main.cpp
    logger.cpp
    logger.h
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    renderwindow.cpp
    renderwindow.h
    shader.cpp
    shader.h
    plainshader.frag
    plainshader.vert
)

target_link_libraries(3D-programmering PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
)

# Optional: standard GUI app properties (macOS bundle / Windows subsystem)
set_target_properties(3D-programmering PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

add_custom_command(TARGET 3D-programmering POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/plainshader.frag"
    "${CMAKE_CURRENT_SOURCE_DIR}/plainshader.vert"
    "$<TARGET_FILE_DIR:3D-programmering>"
)