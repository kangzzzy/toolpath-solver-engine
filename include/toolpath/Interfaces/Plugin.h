#pragma once
#include <stdint.h>

#define TOOLPATH_ABI_VERSION 1u

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ToolpathModuleInfo {
    uint32_t abi_version;
    const char* name;
    const char* version;
} ToolpathModuleInfo;

// Strings and metadata are valid only while the library remains loaded.
typedef const ToolpathModuleInfo* (*ToolpathQuery)(void);

#ifdef __cplusplus
}
#endif
