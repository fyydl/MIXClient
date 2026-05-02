#include "GuiData.h"
#include "main.h"

void GuiData::displayClientMessage(const std::string &message) {
    ((displayClientMessage_t) (Main::baseAddress + 0x3DA3F10))(this, message);
}
