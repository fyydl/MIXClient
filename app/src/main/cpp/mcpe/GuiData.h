//
// Created by 35785 on 2024/4/14.
//

#ifndef MIX_CLIENT_GUIDATA_H
#define MIX_CLIENT_GUIDATA_H

#include <string>

class GuiData {
public:
    void displayClientMessage(std::string const &message);
};

typedef void (*displayClientMessage_t)(GuiData *, std::string const &);

#endif //MIX_CLIENT_GUIDATA_H
