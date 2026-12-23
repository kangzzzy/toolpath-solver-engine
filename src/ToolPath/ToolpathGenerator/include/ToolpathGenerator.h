#pragma once
#include <toolpath/Interfaces/Plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
const ToolpathModuleInfo* tp_ToolpathGenerator_info(void);
#ifdef __cplusplus
}
namespace toolpath {
struct ToolpathGenerator {
    static const ToolpathModuleInfo& info() { return *tp_ToolpathGenerator_info(); }
};
}
#endif
