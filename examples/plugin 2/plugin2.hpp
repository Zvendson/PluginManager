#pragma once
#include <plugin.hpp>

#include <cstdint>

namespace examples
{
    class Plugin2 final : public pluginapi::Plugin
    {
    public:
        const char* name() const noexcept override { return "Plugin2"; }
        const char* id()   const noexcept override { return "example.plugin2"; }

        void on_load() noexcept override;
        void on_unload() noexcept override;
        void on_enable() noexcept override;
        void on_disable() noexcept override;
    };
}
