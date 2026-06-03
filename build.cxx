#urlinclude <https://raw.githubusercontent.com/mgorn/mgmake/refs/heads/main/mgmake.hxx>

#include <iostream>

/*
using hello_world = mgmk::executable
    ::name<"hello_world">
    ::sources<"example/hello_world.cxx">;

using tafw = mgmk::project
    ::name<"tafw">
    ::standard<"c++mg">
    ::targets<hello_world>;

BUILD_ENTRY(tafw)
*/

using namespace mgmk;

int main(int argc, const char** argv) {
	auto args = sys::args_from_utf8(argc, argv);
	cli::options opts = cli::parse(args);
	build::request req{ build::tc_clang_mg, opts.m_build_dir, { "build" } };
	auto tafw = spec::library{"tafw", spec::library::kind::interface}.add_include_dir("include");
	auto hello_world = spec::executable{"hello_world"}.add_source("example/hello_world.cxx").link(tafw);
	auto proj = spec::project{"tafw"}.add_target(hello_world).add_target(tafw);
	auto graph = proj.graph(req);

	backend::graphviz viz;
	viz.generate(graph, req);
	
	backend::ninja be;
	auto result = be.build(graph, req);

	if (!result) {
		std::cerr << result.error() << std::endl;
	}

	return 0;
}