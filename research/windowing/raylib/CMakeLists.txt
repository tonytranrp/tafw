cmake_minimum_required(VERSION 3.25)

project(tafw_raylib_windowing_research C)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
)
FetchContent_MakeAvailable(raylib)

add_executable(raylib_basic_window ../examples/raylib_basic_window.c)
target_link_libraries(raylib_basic_window PRIVATE raylib)

