#include <toolpath/RoboticsSolver.h>
#include <iostream>
int main() {
    auto& info = toolpath::RoboticsSolver::info();
    std::cout << info.name << " " << info.version << '\n';
    return info.abi_version != TOOLPATH_ABI_VERSION;
}
