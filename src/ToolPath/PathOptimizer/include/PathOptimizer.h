#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_PathOptimizer_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct PathOptimizer {
    static const ToolpathModuleInfo& info() { return *tp_PathOptimizer_info(); }
};
}
#endif
