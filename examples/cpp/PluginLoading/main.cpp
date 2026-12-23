#include <toolpath/PluginManager.h>
#include <iostream>
int main(int argc, char** argv) {
    if (argc != 3) return 2;
    auto plugin = toolpath::load(argv[1], argv[2]);
    if (!plugin) return 1;
    std::cout << tp_info(plugin.get())->name << '\n';
}
