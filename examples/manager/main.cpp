#include <plugin_manager.hpp>

#include <filesystem>
#include <iostream>
#include <string>
#include <format>
#include <vector>

#if defined(_WIN32)
    #define NOMINMAX
    #include <windows.h>
#else
    #include <unistd.h>
    #include <limits.h>
#endif



static std::filesystem::path get_executable_dir()
{
    #if defined(_WIN32)

        wchar_t buf[MAX_PATH]{};
        DWORD len = GetModuleFileNameW(nullptr, buf, MAX_PATH);
        return std::filesystem::path(std::wstring(buf, buf + len)).parent_path();

    #else

        char buf[PATH_MAX]{};
        ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
        if (len <= 0) return std::filesystem::current_path();
        buf[len] = '\0';
        return std::filesystem::path(buf).parent_path();

    #endif
}



static bool is_plugin(const std::filesystem::path& path)
{
    #if defined(_WIN32)
        return path.extension() == ".dll";
    #else
        return path.extension() == ".so";
    #endif
}



static std::vector<std::filesystem::path> get_plugins(const std::filesystem::path& path)
{
    std::vector<std::filesystem::path> dlls;

    if (!std::filesystem::exists(path) or !std::filesystem::is_directory(path))
    {
        return dlls;
    }

    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        if (!entry.is_regular_file())
            continue;

        const std::filesystem::path& p = entry.path();
        if(is_plugin(p))
        {
            dlls.push_back(p);
        }
    }

    return dlls;
}



int main()
{
    using namespace pluginapi;

    const std::filesystem::path exe_dir = get_executable_dir();
    const std::filesystem::path plugins_dir = exe_dir / "Plugins";

    std::vector<std::filesystem::path> dlls = get_plugins(plugins_dir);

    // 1) Load plugins
    std::cout << "[Info] ======= { Loading Plugins } =======\n";

    std::vector<std::string> loaded_ids;
    loaded_ids.reserve(dlls.size());

    for (const auto& p : dlls)
    {
        std::string id;
        auto st = PluginManager::load(p, &id);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to load plugin '{}'. Reason: {}\n",
                p.filename().string(), PluginManager::get_status_string(st)
            );
            continue;
        }

        Plugin* plugin;
        st = PluginManager::get_plugin(id, &plugin);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to get plugin '{}'. Reason: {}\n",
                p.filename().string(), PluginManager::get_status_string(st)
            );
            continue;
        }

        std::cout << std::format("[Info] Loaded plugin '{}' (id: '{}').\n",
            plugin->name(), id
        );

        loaded_ids.push_back(std::move(id));
    }

    // 2) Enable them explicitly
    std::cout << "\n\n[Info] ======= { Enabling Plugins } =======\n";
    for (const auto& id : loaded_ids)
    {
        Plugin* plugin;
        auto st = PluginManager::get_plugin(id, &plugin);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to get plugin '{}'. Reason: {}\n",
                id, PluginManager::get_status_string(st)
            );
            continue;
        }

        st = PluginManager::enable(id);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to enable plugin '{}'. Reason: {}\n",
                plugin->name(), PluginManager::get_status_string(st)
            );
        }
        else
        {
            std::cout << std::format("[Info] Enable plugin '{}' (id: '{}').\n", plugin->name(), id);
        }
    }

    // 3) Disable + unload all (clean shutdown)
    std::cout << "\n\n[Info] ======= { Disabling Plugins } =======\n";
    for (const auto& id : loaded_ids)
    {
        Plugin* plugin;
        auto st = PluginManager::get_plugin(id, &plugin);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to get plugin '{}'. Reason: {}\n",
                id, PluginManager::get_status_string(st)
            );
            continue;
        }

        st = PluginManager::disable(id);
        if (st != PluginManager::Status::Ok)
        {
            std::cerr << std::format("[Error] Failed to disable plugin '{}'. Reason: {}\n",
                plugin->name(), PluginManager::get_status_string(st)
            );
        }
        else
        {
            std::cout << std::format("[Info] Disabled plugin '{}' (id: '{}').\n", plugin->name(), id);
        }
    }

    (void)PluginManager::unload_all();

    return 0;
}
