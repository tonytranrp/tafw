#urlinclude <https://raw.githubusercontent.com/mgorn/mgmake/refs/heads/main/mgmake.hxx>

using hello_world = mgmk::executable
    ::name<"hello_world">
    ::sources<"example/hello_world.cxx">;

using tafw = mgmk::project
    ::name<"tafw">
    ::standard<"c++mg">
    ::targets<hello_world>;

BUILD_ENTRY(tafw)