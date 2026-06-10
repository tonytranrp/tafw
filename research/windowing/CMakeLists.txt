cmake_minimum_required(VERSION 3.25)

project(tafw_windowing_research C CXX)

include(FetchContent)

add_executable(win32_basic_window examples/win32_basic_window.cxx)
target_compile_features(win32_basic_window PRIVATE cxx_std_20)
target_link_libraries(win32_basic_window PRIVATE user32 gdi32)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.2.22.zip
)
FetchContent_MakeAvailable(SDL3)

add_executable(sdl3_basic_window examples/sdl3_basic_window.c)
target_link_libraries(sdl3_basic_window PRIVATE SDL3::SDL3)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
)
FetchContent_MakeAvailable(glfw)

add_executable(glfw_basic_window examples/glfw_basic_window.c)
target_link_libraries(glfw_basic_window PRIVATE glfw)
