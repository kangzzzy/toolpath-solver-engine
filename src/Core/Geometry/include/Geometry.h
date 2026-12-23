#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_Geometry_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct Geometry {
    static const ToolpathModuleInfo& info() { return *tp_Geometry_info(); }
};
}
#endif
