#pragma once
#include <plugin.hpp>

namespace examples
{
    class Plugin1 final : public pluginapi::Plugin
    {
    public:
        const char* name() const noexcept override { return "Plugin1"; }
        const char* id()   const noexcept override { return "example.plugin1"; }

        void on_load() noexcept override;
        void on_unload() noexcept override;
        void on_enable() noexcept override;
        void on_disable() noexcept override;
    };
}
