cmake_minimum_required(VERSION 3.20)

project(PluginManager VERSION 0.1.0 LANGUAGES CXX)

option(PLUGINMANAGER_BUILD_EXAMPLES "Build examples" ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/$<CONFIG>")

file(GLOB_RECURSE PLUGINMANAGER_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

file(GLOB_RECURSE PLUGINMANAGER_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
)

add_library(PluginManager)
target_sources(PluginManager
    PUBLIC
        "${PLUGINMANAGER_HEADERS}"
    PRIVATE
        "${PLUGINMANAGER_SOURCES}"
)

target_include_directories(PluginManager
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(PluginManager PUBLIC cxx_std_23)

set_target_properties(PluginManager PROPERTIES
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

if (MSVC)
    target_compile_options(PluginManager PRIVATE /W4 /permissive-)
else()
    target_compile_options(PluginManager PRIVATE -Wall -Wextra -Wpedantic)
endif()

if (PLUGINMANAGER_BUILD_EXAMPLES)
    add_subdirectory(examples)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ExamplePluginManager)
endif()
