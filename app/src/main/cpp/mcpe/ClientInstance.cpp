//
// Created by 35785 on 2024/4/14.
//

#include "ClientInstance.h"
#include "main.h"

void ClientInstance::setClientGameMode(GameType gameType) {
    ((setClientGameMode_t) (Main::baseAddress + 0x551F844))(this, gameType);
}