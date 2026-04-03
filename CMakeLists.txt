cmake_minimum_required(VERSION 4.3.0)

project(ProjectTest
        VERSION 1.0.0
        LANGUAGES CXX
    )

#setting global setting for the compiler
set(CMAKE_CXX_EXTENSIONS false)


# adding modules that the other scripts will use
include(FetchContent)
include(GenerateExportHeader)
include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

option(BUILD_LIB "Will configure the project to build only the library projects" OFF)
option(BUILD_TEST "Flag to setup lib for testing or building tests" OFF)

if(BUILD_LIB)
    message(STATUS "Build libraries; In test mode: ${BUILD_TEST}")
    set(EXPORT_GENERATOR_HEADER_PATH "${CMAKE_CURRENT_BINARY_DIR}/include/${PROJECT_NAME}")
    get_filename_component(EXPORT_HEADER_DIR "${EXPORT_GENERATOR_HEADER_PATH}" DIRECTORY)
    file(MAKE_DIRECTORY "${EXPORT_GENERATOR_HEADER_PATH}")
    add_subdirectory(Lib)
elseif(BUILD_TEST)
    message(STATUS "Building test application")
    add_subdirectory(Test)
else()
    message(STATUS "Building application")
    add_subdirectory(Application)
endif()
# add_subdirectory(tools)