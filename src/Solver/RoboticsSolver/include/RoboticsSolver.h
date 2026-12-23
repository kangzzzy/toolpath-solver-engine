#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_RoboticsSolver_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct RoboticsSolver {
    static const ToolpathModuleInfo& info() { return *tp_RoboticsSolver_info(); }
};
}
#endif
