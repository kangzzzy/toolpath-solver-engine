#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_MachineSolver_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct MachineSolver {
    static const ToolpathModuleInfo& info() { return *tp_MachineSolver_info(); }
};
}
#endif
