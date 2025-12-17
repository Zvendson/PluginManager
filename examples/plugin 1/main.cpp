#include "plugin1.hpp"
#include <plugin.hpp>

#include <cstdint>
#include <iostream>

// ---------- Optional: OS loader callbacks (diagnostics only) ----------
#if defined(_WIN32)
    #define NOMINMAX
    #include <windows.h>

    BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID)
    {
        if (reason == DLL_PROCESS_ATTACH)
        {
        }
        else if (reason == DLL_PROCESS_DETACH)
        {
        }

        return TRUE;
    }
#elif defined(__GNUC__) || defined(__clang__)
    __attribute__((constructor)) static void so_ctor()
    {
    }
    __attribute__((destructor)) static void so_dtor()
    {
    }
#endif

// ---------- Required exports (what the manager uses) ----------
PLUGINAPI_EXPORT pluginapi::Plugin* pluginapi_create()
{
    return new examples::Plugin1();
}

PLUGINAPI_EXPORT void pluginapi_destroy(pluginapi::Plugin* p)
{
    delete p;
}

PLUGINAPI_EXPORT std::uint32_t pluginapi_apiversion()
{
    return pluginapi::ApiVersion;
}
