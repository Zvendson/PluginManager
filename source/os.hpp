#pragma once
#include <filesystem>
#include <string>

#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>

using dl_handle = HMODULE;
using dl_symbol = FARPROC;
#else
#include <dlfcn.h>

using dl_handle = void*;
using dl_symbol = void*;
#endif

namespace pluginapi
{
    inline dl_handle dl_open(const std::filesystem::path& path)
    {
#if defined(_WIN32)
        return ::LoadLibraryW(path.wstring().c_str());
#else
        return ::dlopen(path.string().c_str(), RTLD_NOW);
#endif
    }

    [[nodiscard]] inline dl_symbol dl_sym(dl_handle dl, const char* symbol)
    {
#if defined(_WIN32)
        return ::GetProcAddress(dl, symbol);
#else
        return ::dlsym(dl, symbol);
#endif
    }

    inline bool dl_close(dl_handle dl)
    {
#if defined(_WIN32)
        return ::FreeLibrary(dl) != 0;
#else
        return ::dlclose(dl) == 0; // 0 = success
#endif
    }

    inline std::string dl_last_error()
    {
#if defined(_WIN32)
        const DWORD code = ::GetLastError();
        if (code == 0) return {};

        LPSTR msg = nullptr;
        const DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
        ::FormatMessageA(flags, nullptr, code, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&msg, 0, nullptr);

        std::string out = msg ? msg : "";
        if (msg) ::LocalFree(msg);

        return "Win32 error " + std::to_string(code) + ": " + out;
#else
        const char* e = ::dlerror();
        return e ? std::string(e) : std::string{};
#endif
    }
}
