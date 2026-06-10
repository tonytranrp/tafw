# Windowing API research

This directory is research-only. The goal is to learn the smallest useful shape
for creating a basic window across platform APIs and helper libraries before
TAFW grows a real backend abstraction.

## Current API map

| API | Platform | File | Window creation call | Notes |
| --- | --- | --- | --- | --- |
| Win32 / Windows API | Windows desktop | `examples/win32_basic_window.cxx` | `RegisterClassExW`, `CreateWindowExW`, `ShowWindow` | Compiles and smoke-runs on the current Windows machine with `clang++`. |
| WinRT / C++/WinRT CoreWindow | UWP-style Windows app model | `examples/winrt_corewindow_app.cxx` | `CoreApplication::Run`, `CoreWindow::GetForCurrentThread` | Research sketch. This is not the same deployment/build model as a normal Win32 `.exe`. |
| X11 / Xlib | Linux X server | `examples/x11_basic_window.c` | `XOpenDisplay`, `XCreateSimpleWindow`, `XMapWindow` | Needs X11 development headers and `-lX11`. |
| Wayland + xdg-shell | Linux Wayland compositor | `examples/wayland_xdg_toplevel_skeleton.c` | `wl_compositor_create_surface`, `xdg_wm_base_get_xdg_surface`, `xdg_surface_get_toplevel` | Raw Wayland needs generated xdg-shell protocol headers and buffer setup. |
| Cocoa / AppKit | macOS | `examples/cocoa_basic_window.mm` | `NSApplication`, `NSWindow` | Needs Objective-C++ and AppKit framework. |
| SDL3 | Cross-platform library | `examples/sdl3_basic_window.c` | `SDL_Init`, `SDL_CreateWindow` | Simplest cross-platform windowing candidate. |
| GLFW | Cross-platform library | `examples/glfw_basic_window.c` | `glfwInit`, `glfwCreateWindow` | Creates a window plus graphics context. |
| raylib | Cross-platform game/app library | `examples/raylib_basic_window.c` | `InitWindow` | Very small API, but brings rendering/game-loop assumptions. |

## Windows verification

Current local build commands:

```powershell
cmake -S research\windowing -B build\windowing -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
cmake --build build\windowing --target win32_basic_window sdl3_basic_window glfw_basic_window

cmake -S research\windowing\raylib -B build\windowing-raylib -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build\windowing-raylib --target raylib_basic_window
```

Win32 direct smoke command:

```powershell
clang++ -std=c++20 -Wall -Wextra -pedantic research\windowing\examples\win32_basic_window.cxx -o build\win32_basic_window.exe -luser32 -lgdi32
.\build\win32_basic_window.exe --smoke
```

`--smoke` creates a hidden Win32 window, destroys it, and exits. Running without
`--smoke` opens a visible window and stays in the message loop until closed.
Use `--seconds 5` to open the visible window and close it automatically after
five seconds.

```powershell
.\build\win32_basic_window.exe --seconds 5
```

Use the helper script to run the locally verified Windows windows one at a time:

```powershell
powershell -ExecutionPolicy Bypass -File research\windowing\run_windows_visible.ps1 -Seconds 5
```

Latest local status:

| Example | Result on current Windows machine |
| --- | --- |
| Win32 | Built and ran visibly for 5 seconds, exit 0. |
| SDL3 | Built from local CMake FetchContent source and ran visibly for 5 seconds, exit 0. |
| GLFW | Built from local CMake FetchContent source and ran visibly for 5 seconds, exit 0. |
| raylib | Built from local CMake FetchContent source and ran visibly for 5 seconds, exit 0. |
| WinRT / CoreWindow | Compiles and links with Windows SDK C++/WinRT headers, but launching `winrt_corewindow_app.exe --seconds 5` exits with `-1073740791`. Needs a real UWP/Windows app packaging project to run correctly. |
| X11 | Not runnable here: WSL compile fails on missing `X11/Xlib.h`, and sudo requires a password to install headers. |
| Wayland | Not runnable here: WSL compile fails on missing `wayland-client.h`, and sudo requires a password to install headers. |
| Cocoa | Not runnable here: Windows compile fails on missing `Cocoa/Cocoa.h`; requires macOS and AppKit. |

## Sources

- Win32 window creation: https://learn.microsoft.com/en-us/windows/win32/learnwin32/creating-a-window
- Win32 `CreateWindowExW`: https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-createwindowexw
- WinRT `CoreWindow`: https://learn.microsoft.com/en-us/uwp/api/windows.ui.core.corewindow
- Cocoa `NSWindow`: https://developer.apple.com/documentation/appkit/nswindow
- Cocoa `NSApplication`: https://developer.apple.com/documentation/appkit/nsapplication
- Xlib window creation: https://www.x.org/releases/current/doc/libX11/libX11/libX11.html
- Wayland xdg-shell basics: https://wayland-book.com/xdg-shell-basics.html
- SDL3 `SDL_CreateWindow`: https://wiki.libsdl.org/SDL3/SDL_CreateWindow
- GLFW window guide: https://www.glfw.org/docs/latest/window_guide.html
- raylib cheatsheet: https://www.raylib.com/cheatsheet/cheatsheet.html
