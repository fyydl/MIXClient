#include <main.h>
#include "MinecraftGame.h"

MinecraftGame *MinecraftGame::instance = nullptr;
_initMinecraftGame_t MinecraftGame::_initMinecraftGameOrigin = nullptr;

void MinecraftGame::_initMinecraftGame(MinecraftGame *minecraftGame) {
    _initMinecraftGameOrigin(minecraftGame);
    instance = minecraftGame;
}

MinecraftGame *MinecraftGame::getInstance() {
    return instance;
}

GuiData *MinecraftGame::getPrimaryGuiData() {
    return ((getPrimaryGuiData_t) (Main::baseAddress + 0x5556A18))(this);
}

ClientInstance *MinecraftGame::getPrimaryClientInstance() {
    return ((getPrimaryClientInstance_t) (Main::baseAddress + 0x55265C0))(this);
}
