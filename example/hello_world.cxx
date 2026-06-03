#include <tafw/ui/common/label.hxx>
#include <tafw/ui/container/center_container.hxx>
#include <tafw/ui/container/main_window.hxx>
#include <tafw/ui/control.hxx>
#include <tafw/ui/ui.hxx>
#include <tafw/app.hxx>

using namespace tafw;

// Create the window control
static constexpr auto hello_world_window = ctl.of<main_window>().with<
    ctl.of<center_container>().with<
        ctl.of<label.text<"Hello from TAFW!">()>()
    >()
>();

// Define the user interface of the app
using hello_world_ui = ui<hello_world_window>;
// Create the app with the UI
using hello_world = app<hello_world_ui>;

// The entrypoint for your app
APP_ENTRY(hello_world);