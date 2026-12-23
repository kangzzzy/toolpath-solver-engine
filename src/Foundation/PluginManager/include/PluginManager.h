#pragma once
#include <toolpath/Interfaces/Plugin.h>

#if defined(_WIN32) && defined(PluginManager_EXPORTS)
#define TP_MANAGER_API __declspec(dllexport)
#elif defined(_WIN32)
#define TP_MANAGER_API __declspec(dllimport)
#else
#define TP_MANAGER_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ToolpathPlugin ToolpathPlugin;
// Use an absolute UTF-8 path to a trusted plugin. Returns null on failure.
TP_MANAGER_API ToolpathPlugin* tp_open(const char* path, const char* expected_name);
TP_MANAGER_API const ToolpathModuleInfo* tp_info(const ToolpathPlugin* plugin);
TP_MANAGER_API void tp_close(ToolpathPlugin* plugin);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include <memory>
namespace toolpath {
using Plugin = std::unique_ptr<ToolpathPlugin, decltype(&tp_close)>;
inline Plugin load(const char* path, const char* name) {
    return Plugin(tp_open(path, name), &tp_close);
}
}
#endif
