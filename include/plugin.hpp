#pragma once

#include <cstdint>

#if defined(_WIN32)
    #define PLUGINAPI_EXPORT extern "C" __declspec(dllexport)
#elif defined(__GNUC__) || defined(__clang__)
    #define PLUGINAPI_EXPORT extern "C" __attribute__((visibility("default")))
#else
    #define PLUGINAPI_EXPORT extern "C"
#endif

namespace pluginapi
{
    class Plugin
    {
    public:
        virtual ~Plugin() = default;

        virtual const char* name() const noexcept = 0;
        virtual const char* id()   const noexcept = 0;

        virtual void on_load() noexcept {}
        virtual void on_unload() noexcept {}
        virtual void on_reload() noexcept {}

        virtual void on_enable() noexcept {}
        virtual void on_disable() noexcept {}
    };

    inline constexpr std::uint32_t ApiVersion = 1;
}
