#include <tafw/ui/common/label.hxx>
#include <tafw/ui/container/center_container.hxx>
#include <tafw/ui/container/root_container.hxx>
#include <tafw/ui/control.hxx>
#include <tafw/ui/screen.hxx>
#include <tafw/app.hxx>

static constexpr auto hello_world_screen = tafw::control.of(tafw::root_container).with<
    tafw::control.of(tafw::center_container).with<
        tafw::control.of(tafw::label.text<"Hello from TAFW!">())
    >();
>();

using hello_world = tafw::app<tafw::screen<hello_world_screen>>;

APP_ENTRY(hello_world);