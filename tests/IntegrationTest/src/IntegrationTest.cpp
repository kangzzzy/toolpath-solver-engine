#include <PluginManager.h>
#include <RoboticsSolver.h>
#include <cstring>

int main(int argc, char** argv) {
    if (argc != 3) return 1;
    if (std::strcmp(toolpath::RoboticsSolver::info().name, "RoboticsSolver")) return 2;
    if (toolpath::load(argv[1], "WrongName") || toolpath::load("relative", argv[2])) return 3;
    auto plugin = toolpath::load(argv[1], argv[2]);
    if (!plugin || !tp_info(plugin.get())->version[0]) return 4;
    return 0;
}
