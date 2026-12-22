cmake_minimum_required(VERSION 3.20)

project(logfs
    VERSION 0.1.0
    DESCRIPTION "A portable log-structured filesystem running in user space"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core library. Today it carries only the BlockDevice contract; the concrete
# memory and file backends arrive during W1.
add_library(logfs STATIC
    src/block_device.cpp)
add_library(logfs::logfs ALIAS logfs)

target_include_directories(logfs PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

target_compile_features(logfs PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(logfs PRIVATE /W4 /permissive-)
else()
    target_compile_options(logfs PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
endif()
