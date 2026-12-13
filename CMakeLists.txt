cmake_minimum_required(VERSION 3.20)
project(ace-raytracing VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(EXE_NAME main)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.h src/*.hpp)

set(TF_BUILD_TESTS OFF)
set(TF_BUILD_EXAMPLES OFF)

set(ENKITS_BUILD_EXAMPLES OFF)
set(ENKITS_BUILD_C_INTERFACE OFF)

add_executable(${EXE_NAME} ${SOURCE_FILES})

# raylib
include(cmake/raylib.cmake)

add_subdirectory(external/spdlog)
add_subdirectory(external/taskflow)
add_subdirectory(external/argparse)
add_subdirectory(external/magic_enum)

# raygui
add_compile_definitions(RAYGUI_IMPLEMENTATION TRUE)
add_subdirectory(external/raygui/projects/CMake)


# stb
target_include_directories(${EXE_NAME} PRIVATE external/stb)

target_link_libraries(${EXE_NAME} spdlog)
target_link_libraries(${EXE_NAME} Taskflow)
target_link_libraries(${EXE_NAME} raylib)
target_link_libraries(${EXE_NAME} argparse)
target_link_libraries(${EXE_NAME} raygui)
target_link_libraries(${EXE_NAME} magic_enum)

if (APPLE)
    include(cmake/macos.cmake)
endif()
