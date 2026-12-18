cmake_minimum_required(VERSION 3.21)

project(OpenGLinQt
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    OpenGL
)

qt_standard_project_setup()

include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)

FetchContent_MakeAvailable(glm)

add_executable(${PROJECT_NAME}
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
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        glm::glm
)

set(SHADER_FILES
    plainshader.frag
    plainshader.vert
)

set(COPY_COMMANDS "")
foreach(SHADER ${SHADER_FILES})
    list(APPEND COPY_COMMANDS
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${SHADER}"
    )
endforeach()

#This copies the shaders to where the .exe file is
add_custom_target(ShaderFiles ALL
    ${COPY_COMMANDS}
    SOURCES ${SHADER_FILES}
    COMMENT "Checking/copying shader files"
)