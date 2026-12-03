cmake_minimum_required(VERSION 3.14)
project(GraphLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# By default the project is fully self-contained: yaml-cpp sources live in
# vendor/yaml-cpp, so no vcpkg/system package is required.
# Pass -DGRAPHLAB_USE_SYSTEM_YAML=ON to link against an installed yaml-cpp instead.
option(GRAPHLAB_USE_SYSTEM_YAML "Use an installed yaml-cpp instead of the vendored copy" OFF)

if(GRAPHLAB_USE_SYSTEM_YAML)
    find_package(yaml-cpp CONFIG QUIET)
    if(NOT yaml-cpp_FOUND)
        find_package(yaml-cpp REQUIRED)
    endif()
    if(TARGET yaml-cpp::yaml-cpp)
        set(YAML_CPP_TARGET yaml-cpp::yaml-cpp)
    else()
        set(YAML_CPP_TARGET yaml-cpp)
    endif()
else()
    set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_BUILD_CONTRIB OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_INSTALL OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_FORMAT_SOURCE OFF CACHE BOOL "" FORCE)
    add_subdirectory(vendor/yaml-cpp)
    set(YAML_CPP_TARGET yaml-cpp::yaml-cpp)
    set(GRAPHLAB_VENDORS_YAML ON)
endif()

# Static builds of yaml-cpp need this macro (its headers mark symbols as
# dllimport otherwise). The vendored CMakeLists.txt already sets it; do it
# here as well so the system-package path is covered too.
# Use the real (non-alias) target name for compile definitions.
if(GRAPHLAB_VENDORS_YAML)
    set(_yaml_real_target yaml-cpp)
else()
    set(_yaml_real_target ${YAML_CPP_TARGET})
endif()
get_target_property(_yaml_type ${_yaml_real_target} TYPE)
if(_yaml_type STREQUAL "STATIC_LIBRARY")
    target_compile_definitions(${_yaml_real_target} INTERFACE YAML_CPP_STATIC_DEFINE)
endif()

add_executable(GraphLab
    src/main.cpp
    src/Graph.cpp
    src/YamlLoader.cpp
    src/algorithms.cpp
)

target_include_directories(GraphLab PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(GraphLab PRIVATE ${YAML_CPP_TARGET})

if(MSVC)
    target_compile_options(GraphLab PRIVATE /W4 /utf-8)
    # yaml-cpp also needs /utf-8 for its own sources on Windows.
    if(GRAPHLAB_VENDORS_YAML)
        target_compile_options(yaml-cpp PRIVATE /utf-8)
    endif()
else()
    target_compile_options(GraphLab PRIVATE -Wall -Wextra -pedantic)
endif()
