#include <toolpath/Interfaces/Plugin.h>

#ifdef _WIN32
#define TP_EXPORT __declspec(dllexport)
#else
#define TP_EXPORT __attribute__((visibility("default")))
#endif

static const ToolpathModuleInfo* module_info()
{
    static const ToolpathModuleInfo info{TOOLPATH_ABI_VERSION, TP_NAME, TP_VERSION};
    return &info;
}

extern "C" TP_EXPORT const ToolpathModuleInfo* TP_QUERY()
{
    return module_info();
}

extern "C" TP_EXPORT const ToolpathModuleInfo* toolpath_query_v1()
{
    return module_info();
}
