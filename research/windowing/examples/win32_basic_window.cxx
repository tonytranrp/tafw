#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace {
constexpr wchar_t kWindowClassName[] = L"TAFWResearchWin32Window";
constexpr wchar_t kWindowTitle[] = L"TAFW Win32 research window";

bool has_arg(int argc, char** argv, const char* expected) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], expected) == 0) {
            return true;
        }
    }

    return false;
}

unsigned parse_seconds_arg(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::strcmp(argv[i], "--seconds") == 0) {
            int seconds = std::atoi(argv[i + 1]);
            return seconds > 0 ? static_cast<unsigned>(seconds) : 0;
        }
    }

    return 0;
}

void print_last_error(const char* action) {
    std::fprintf(stderr, "%s failed with GetLastError=%lu\n", action, GetLastError());
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_TIMER:
        KillTimer(hwnd, wparam);
        DestroyWindow(hwnd);
        return 0;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, message, wparam, lparam);
    }
}

bool register_window_class(HINSTANCE instance) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = kWindowClassName;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    if (RegisterClassExW(&wc) != 0) {
        return true;
    }

    return GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}
}

int main(int argc, char** argv) {
    const bool smoke = has_arg(argc, argv, "--smoke");
    const unsigned seconds = parse_seconds_arg(argc, argv);
    HINSTANCE instance = GetModuleHandleW(nullptr);

    if (!register_window_class(instance)) {
        print_last_error("RegisterClassExW");
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0,
        kWindowClassName,
        kWindowTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        800,
        480,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (hwnd == nullptr) {
        print_last_error("CreateWindowExW");
        UnregisterClassW(kWindowClassName, instance);
        return 1;
    }

    if (smoke) {
        DestroyWindow(hwnd);
        UnregisterClassW(kWindowClassName, instance);
        return 0;
    }

    ShowWindow(hwnd, SW_SHOWDEFAULT);
    UpdateWindow(hwnd);

    if (seconds > 0) {
        SetTimer(hwnd, 1, seconds * 1000, nullptr);
    }

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    UnregisterClassW(kWindowClassName, instance);
    return static_cast<int>(message.wParam);
}
