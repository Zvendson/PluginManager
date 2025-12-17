#include "plugin_manager.hpp"

#include <cstring>
#include <unordered_map>

#include "os.hpp"

namespace pluginapi
{
    using FnCreate     = Plugin* (*)();
    using FnDestroy    = void (*)(Plugin*);
    using FnApiVersion = std::uint32_t (*)();

    struct Library
    {
        dl_handle handle = nullptr;

        FnCreate     create     = nullptr;
        FnDestroy    destroy    = nullptr;
        FnApiVersion apiversion = nullptr;

        bool open(const std::filesystem::path& path)
        {
            handle = dl_open(path);
            if (!handle)
                return false;

            create     = reinterpret_cast<FnCreate>(dl_sym(handle, "pluginapi_create"));
            destroy    = reinterpret_cast<FnDestroy>(dl_sym(handle, "pluginapi_destroy"));
            apiversion = reinterpret_cast<FnApiVersion>(dl_sym(handle, "pluginapi_apiversion"));

            return create && destroy && apiversion;
        }

        void close()
        {
            if (handle)
                dl_close(handle);

            handle     = nullptr;
            create     = nullptr;
            destroy    = nullptr;
            apiversion = nullptr;
        }

        ~Library() { close(); }
    };

    struct PluginRecord
    {
        std::filesystem::path    path     = {};
        std::unique_ptr<Library> lib      = nullptr;
        Plugin*                  instance = nullptr;
        bool                     enabled  = false;
    };

    static std::unordered_map<std::string, PluginRecord>& plugins()
    {
        static std::unordered_map<std::string, PluginRecord> s;
        return s;
    }

    PluginManager::Status PluginManager::load(const std::filesystem::path& path, std::string* out_plugin_id)
    {
        if (out_plugin_id)
            out_plugin_id->clear();

        if (path.empty())
            return Status::EmptyDlPath;

        if (!std::filesystem::exists(path))
            return Status::DlPathDoesNotExist;

        auto lib = std::make_unique<Library>();
        if (!lib->open(path))
            return Status::DlOpenCallFailed;

        if (lib->apiversion() != ApiVersion)
            return Status::VersionMismatch;

        Plugin* p = lib->create();
        if (!p)
            return Status::PluginFactoryCreateFailed;

        const char* id = p->id();
        if (!id || std::strlen(id) == 0)
        {
            lib->destroy(p);
            return Status::PluginEmptyId;
        }

        const char* nm = p->name();
        if (!nm || std::strlen(nm) == 0)
        {
            lib->destroy(p);
            return Status::PluginEmptyName;
        }

        std::string ident = id;
        if (plugins().contains(ident))
        {
            lib->destroy(p);
            return Status::PluginAlreadyLoaded;
        }

        PluginRecord rec{};
        rec.path = path;
        rec.lib = std::move(lib);
        rec.instance = p;
        rec.enabled = false;

        (void)plugins().emplace(ident, std::move(rec));

        p->on_load();

        if (out_plugin_id)
            *out_plugin_id = std::move(ident);

        return Status::Ok;
    }

    PluginManager::Status PluginManager::unload(std::string_view id)
    {
        auto it = plugins().find(std::string(id));
        if (it == plugins().end())
            return Status::PluginNotLoaded;

        auto& rec = it->second;
        if (rec.instance)
        {
            if (rec.enabled)
            {
                rec.instance->on_disable();
                rec.enabled = false;
            }

            rec.instance->on_unload();
            rec.lib->destroy(rec.instance);
        }

        (void)plugins().erase(it);
        return Status::Ok;
    }

    PluginManager::Status PluginManager::reload(std::string_view plugin_id)
    {
        auto it = plugins().find(std::string(plugin_id));
        if (it == plugins().end())
            return Status::PluginNotLoaded;

        const std::filesystem::path path = it->second.path;
        const bool was_enabled = it->second.enabled;

        it->second.instance->on_reload();

        Status st = unload(plugin_id);
        if (st != Status::Ok)
            return st;

        st = load(path, nullptr);
        if (st != Status::Ok)
            return st;

        if (was_enabled)
            return enable(plugin_id);

        return Status::Ok;
    }

    PluginManager::Status PluginManager::enable(std::string_view plugin_id)
    {
        return set_enable(plugin_id, true);
    }

    PluginManager::Status PluginManager::disable(std::string_view plugin_id)
    {
        return set_enable(plugin_id, false);
    }


    PluginManager::Status PluginManager::set_enable(std::string_view id, bool enable)
    {
        auto it = plugins().find(std::string(id));
        if (it == plugins().end())
            return Status::PluginNotLoaded;

        auto& rec = it->second;
        if (!rec.instance)
            return Status::PluginNotLoaded;

        if (enable == rec.enabled)
            return enable
                ? Status::PluginAlreadyEnabled
                : Status::PluginAlreadyDisabled;

        if (enable)
        {
            rec.instance->on_enable();
            rec.enabled = true;
        }
        else
        {
            rec.instance->on_disable();
            rec.enabled = false;
        }

        return Status::Ok;
    }


    PluginManager::Status PluginManager::reload_all()
    {
        std::vector<std::string> ids;
        ids.reserve(plugins().size());

        for (auto& [id, _] : plugins())
            ids.push_back(id);

        Status status = Status::Ok;
        for (const auto& id : ids)
        {
            const Status st = reload(id);
            if (st != Status::Ok)
                status = Status::PluginReloadAllFailed;
        }

        return status;
    }

    PluginManager::Status PluginManager::unload_all()
    {
        Status status = Status::Ok;
        while (!plugins().empty())
        {
            const Status st = unload(plugins().begin()->first);
            if (st != Status::Ok)
                status = Status::PluginUnloadAllFailed;
        }

        return status;
    }

    PluginManager::Status PluginManager::get_plugin(std::string_view plugin_id, Plugin** out_plugin) noexcept
    {
        if (!out_plugin)
            return Status::PluginNoOutBuffer;

        auto it = plugins().find(std::string(plugin_id));
        if (it == plugins().end())
        {
            *out_plugin = nullptr;
            return Status::PluginNotLoaded;
        }

        *out_plugin = it->second.instance;
        return Status::Ok;
    }

    bool PluginManager::is_loaded(std::string_view plugin_id) noexcept
    {
        return plugins().contains(std::string(plugin_id));
    }

    bool PluginManager::is_enabled(std::string_view plugin_id) noexcept
    {
        auto it = plugins().find(std::string(plugin_id));
        return (it != plugins().end()) ? it->second.enabled : false;
    }
}
