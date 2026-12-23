#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_CollisionChecker_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct CollisionChecker {
    static const ToolpathModuleInfo& info() { return *tp_CollisionChecker_info(); }
};
}
#endif
