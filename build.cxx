#urlinclude <https://raw.githubusercontent.com/mgorn/mgmake/refs/heads/main/mgmake.hxx>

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

int main() {
	dag::graph build_graph{};

	auto hello_world_src = build_graph.create_artifact(dag::artifact::kind::source, "example/hello_world.cxx");
	auto hello_world_exe = build_graph.create_artifact(dag::artifact::kind::generated, "example/hello_world.exe");
	auto compile_action = build_graph.create_action(
		std::string{ "Compile example/hello_world.cxx" }, std::string{ "Compiles example/hello_world.cxx as the build program." },
		std::vector<dag::artifact::id>{ hello_world_src }, std::vector<dag::artifact::id>{ hello_world_exe },
		true, sys::command_line{std::vector<std::string>{"clang-mg++", "example/hello_world.cxx", "-o", "example/hello_world.exe" }});

	backend::graphviz viz;
	viz.generate(build_graph);
	backend::ninja back;
	back.build(build_graph);

	return 0;
}