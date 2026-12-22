cmake_minimum_required(VERSION 3.20)
project(ace-raytracing VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(EXE_NAME main)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp)

set(TF_BUILD_TESTS OFF)
set(TF_BUILD_EXAMPLES OFF)

set(ENKITS_BUILD_EXAMPLES OFF)
set(ENKITS_BUILD_C_INTERFACE OFF)

add_executable(${EXE_NAME} ${SOURCE_FILES})

include(cmake/raylib.cmake)
include(cmake/rlimgui.cmake)

add_subdirectory(external/spdlog)
add_subdirectory(external/taskflow)
add_subdirectory(external/argparse)
add_subdirectory(external/magic_enum)
add_subdirectory(external/raygui/projects/CMake)

# stb
target_include_directories(${EXE_NAME} PRIVATE
    external/stb
    external/rlImGui
)

target_include_directories(${EXE_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(${EXE_NAME} spdlog)
target_link_libraries(${EXE_NAME} Taskflow)
target_link_libraries(${EXE_NAME} argparse)
target_link_libraries(${EXE_NAME} raygui)
target_link_libraries(${EXE_NAME} magic_enum)
target_link_libraries(${EXE_NAME} rlimgui)

if (APPLE)
    include(cmake/macos.cmake)
endif()
