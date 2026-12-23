#include "PluginManager.h"
#include <cstring>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#define TP_EXPORT __declspec(dllexport)
#else
#include <dlfcn.h>
#define TP_EXPORT __attribute__((visibility("default")))
#endif

struct ToolpathPlugin {
#ifdef _WIN32
    HMODULE handle{};
    ~ToolpathPlugin() { if (handle) FreeLibrary(handle); }
#else
    void* handle{};
    ~ToolpathPlugin() { if (handle) dlclose(handle); }
#endif
    const ToolpathModuleInfo* info{};
};

extern "C" TP_EXPORT ToolpathPlugin* tp_open(const char* path, const char* expected)
{
    if (!path || !expected || !*expected) return nullptr;
    try {
        auto file = std::filesystem::u8path(path);
        if (!file.is_absolute()) return nullptr;
        auto plugin = std::make_unique<ToolpathPlugin>();
#ifdef _WIN32
        plugin->handle = LoadLibraryExW(file.c_str(), nullptr,
            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!plugin->handle) return nullptr;
        auto query = reinterpret_cast<ToolpathQuery>(
            GetProcAddress(plugin->handle, "toolpath_query_v1"));
#else
        plugin->handle = dlopen(file.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!plugin->handle) return nullptr;
        auto query = reinterpret_cast<ToolpathQuery>(
            dlsym(plugin->handle, "toolpath_query_v1"));
#endif
        if (!query) return nullptr;
        auto info = query();
        if (!info || info->abi_version != TOOLPATH_ABI_VERSION ||
            !info->name || !info->version || std::strcmp(info->name, expected))
            return nullptr;
        plugin->info = info;
        return plugin.release();
    } catch (...) {
        return nullptr;
    }
}

extern "C" TP_EXPORT const ToolpathModuleInfo* tp_info(const ToolpathPlugin* plugin)
{
    return plugin ? plugin->info : nullptr;
}

extern "C" TP_EXPORT void tp_close(ToolpathPlugin* plugin)
{
    delete plugin;
}
