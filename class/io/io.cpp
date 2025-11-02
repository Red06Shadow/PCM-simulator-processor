#include "io.hpp"

controlermicrochips IOManager::chips[8] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
bool IOManager::singals[8] = {false, false, false, false, false, false, false, false};

void IOManager::conect(controlermicrochips controler, u8 id)
{
    if (id >= 8)
        throw std::runtime_error("Error out of range");
    chips[id] = controler;
}

void IOManager::access(u8 id, IOcontainer &container)
{
    chips[id](container);
}

void IOManager::disconect(u8 id)
{
    if (id >= 8)
        throw std::runtime_error("Error out of range");
    chips[id] = nullptr;
}