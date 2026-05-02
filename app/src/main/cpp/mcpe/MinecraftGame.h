//
// Created by 35785 on 2024/4/14.
//

#ifndef MIX_CLIENT_MINECRAFTGAME_H
#define MIX_CLIENT_MINECRAFTGAME_H

#include "GuiData.h"
#include "ClientInstance.h"

class MinecraftGame;

typedef void (*_initMinecraftGame_t)(MinecraftGame *);

typedef GuiData *(*getPrimaryGuiData_t)(MinecraftGame *);

typedef ClientInstance* (*getPrimaryClientInstance_t)(MinecraftGame *);

class MinecraftGame {
private:
    static MinecraftGame *instance;

public:
    static _initMinecraftGame_t _initMinecraftGameOrigin;

    static void _initMinecraftGame(MinecraftGame *minecraftGame);

    static MinecraftGame *getInstance();

    GuiData *getPrimaryGuiData();

    ClientInstance *getPrimaryClientInstance();

};

#endif //MIX_CLIENT_MINECRAFTGAME_H
