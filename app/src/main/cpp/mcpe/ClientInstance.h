//
// Created by 35785 on 2024/4/14.
//

#ifndef MIX_CLIENT_CLIENTINSTANCE_H
#define MIX_CLIENT_CLIENTINSTANCE_H

#include "GameType.h"

class ClientInstance {
public:
    void setClientGameMode(GameType gameType);
};

typedef void(*setClientGameMode_t)(ClientInstance *, GameType);

#endif //MIX_CLIENT_CLIENTINSTANCE_H
