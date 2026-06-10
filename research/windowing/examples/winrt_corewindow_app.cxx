// C++/WinRT UWP-style CoreWindow research sketch.
//
// This is intentionally separate from the Win32 example. CoreWindow belongs to
// the Windows Runtime app model, so building/running it needs the Windows SDK,
// C++/WinRT headers, and the app packaging/runtime setup expected by UWP-style
// applications. It is not a plain desktop exe smoke test.

#include <Windows.h>
#include <winrt/windows.applicationmodel.core.h>
#include <winrt/windows.foundation.h>
#include <winrt/windows.ui.core.h>

#include <chrono>
#include <cstdlib>
#include <cwchar>
#include <thread>

using namespace winrt;
using namespace Windows::ApplicationModel::Core;
using namespace Windows::Foundation;
using namespace Windows::UI::Core;

namespace {
unsigned parse_seconds(PWSTR command_line) {
    if (command_line == nullptr || std::wcsstr(command_line, L"--seconds") == nullptr) {
        return 0;
    }

    wchar_t* seconds_text = std::wcsstr(command_line, L"--seconds");
    seconds_text += std::wcslen(L"--seconds");

    while (*seconds_text == L' ' || *seconds_text == L'\t') {
        ++seconds_text;
    }

    int seconds = std::wcstol(seconds_text, nullptr, 10);
    return seconds > 0 ? static_cast<unsigned>(seconds) : 0;
}
}

struct App : implements<App, IFrameworkViewSource, IFrameworkView> {
    IFrameworkView CreateView() {
        return *this;
    }

    void Initialize(CoreApplicationView const&) {}

    void SetWindow(CoreWindow const& window) {
        window.Activate();
    }

    void Load(hstring const&) {}

    void Run() {
        CoreWindow window = CoreWindow::GetForCurrentThread();
        window.Dispatcher().ProcessEvents(CoreProcessEventsOption::ProcessUntilQuit);
    }

    void Uninitialize() {}
};

int __stdcall wWinMain(HINSTANCE, HINSTANCE, PWSTR command_line, int) {
    unsigned seconds = parse_seconds(command_line);

    init_apartment(apartment_type::single_threaded);

    if (seconds > 0) {
        std::thread([seconds] {
            std::this_thread::sleep_for(std::chrono::seconds(seconds));
            CoreApplication::Exit();
        }).detach();
    }

    CoreApplication::Run(make<App>());
    return 0;
}
