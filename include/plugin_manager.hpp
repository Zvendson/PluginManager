#pragma once

#include "plugin.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace pluginapi
{
    class PluginManager final
    {
    public:
        enum class Status
        {
            Ok,
            EmptyDlPath,
            DlPathDoesNotExist,
            DlOpenCallFailed,
            VersionMismatch,
            PluginFactoryCreateFailed,
            PluginEmptyId,
            PluginEmptyName,
            PluginAlreadyLoaded,
            PluginNotLoaded,
            PluginAlreadyEnabled,
            PluginAlreadyDisabled,
            PluginReloadAllFailed,
            PluginUnloadAllFailed,
            PluginNoOutBuffer,
        };

        static const char* get_status_string(Status s)
        {
            using S = pluginapi::PluginManager::Status;
            switch (s)
            {
                case S::Ok:                        return "Ok";
                case S::EmptyDlPath:               return "EmptyDlPath";
                case S::DlPathDoesNotExist:        return "DlPathDoesNotExist";
                case S::DlOpenCallFailed:          return "DlOpenCallFailed";
                case S::VersionMismatch:           return "VersionMismatch";
                case S::PluginFactoryCreateFailed: return "PluginFactoryCreateFailed";
                case S::PluginEmptyId:             return "PluginEmptyId";
                case S::PluginEmptyName:           return "PluginEmptyName";
                case S::PluginAlreadyLoaded:       return "PluginAlreadyLoaded";
                case S::PluginNotLoaded:           return "PluginNotLoaded";
                case S::PluginAlreadyEnabled:      return "PluginAlreadyEnabled";
                case S::PluginAlreadyDisabled:     return "PluginAlreadyDisabled";
                case S::PluginReloadAllFailed:     return "PluginReloadAllFailed";
                case S::PluginUnloadAllFailed:     return "PluginUnloadAllFailed";
                case S::PluginNoOutBuffer:         return "PluginNoOutBuffer";
            }
            return "Unknown";
        }

    public:
        static Status load(const std::filesystem::path& library_path, std::string* out_plugin_id);
        static Status unload(std::string_view plugin_id);
        static Status reload(std::string_view plugin_id);

        static Status enable(std::string_view plugin_id);
        static Status disable(std::string_view plugin_id);
        static Status set_enable(std::string_view plugin_id, bool enable);

        static Status reload_all();
        static Status unload_all();

        static Status get_plugin(std::string_view plugin_id, Plugin** out_plugin) noexcept;

        [[nodiscard]] static bool is_loaded(std::string_view plugin_id) noexcept;
        [[nodiscard]] static bool is_enabled(std::string_view plugin_id) noexcept;


    private:
        PluginManager() = default;
        PluginManager(const PluginManager&) = delete;
        PluginManager(PluginManager&&) noexcept = delete;
        PluginManager& operator=(const PluginManager&) = delete;
        PluginManager& operator=(PluginManager&&) noexcept = delete;
    };
}
