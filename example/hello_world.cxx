#include <tafw/ui/common/label.hxx>
#include <tafw/ui/container/center_container.hxx>
#include <tafw/ui/container/main_window.hxx>
#include <tafw/ui/control.hxx>
#include <tafw/ui/screen.hxx>
#include <tafw/app.hxx>

using namespace tafw;

static constexpr auto hello_world_screen = ctl.of<main_window>().with<
    ctl.of<center_container>().with<
        ctl.of<label.text<"Hello from TAFW!">()>()
    >()
>();

using hello_world = app<screen<hello_world_screen>>;

APP_ENTRY(hello_world);