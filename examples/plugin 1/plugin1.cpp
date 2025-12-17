#include "plugin1.hpp"
#include <iostream>
#include <format>

void examples::Plugin1::on_load() noexcept
{
    std::cout << std::format("[{}] loaded!\n", name());
}

void examples::Plugin1::on_unload() noexcept
{
    std::cout << std::format("[{}] unloaded!\n", name());
}

void examples::Plugin1::on_enable() noexcept
{
    std::cout << std::format("[{}] enabled!\n", name());
}

void examples::Plugin1::on_disable() noexcept
{
    std::cout << std::format("[{}] disabled!\n", name());
}
