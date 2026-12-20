#include "main/window/WorldMap.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/status/StageInfo.hpp"

inline dq6::level::FieldSymbol* dq6::level::FieldSymbol::getRecord(int index)
{
    return (FieldSymbol*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::FieldSymbol::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::FieldSymbol::getPosY()
{
    return posY;
}

inline unsigned short dq6::level::FieldSymbol::getPosX()
{
    return posX;
}

inline char dq6::level::FieldSymbol::getWorld()
{
    return byte_1 & 7;
}

inline int dq6::level::FieldSymbol::getSymbol()
{
    return (byte_1 & 0x78) >> 3;
}

THUMB window::WorldMap::WorldMap()
{
}

THUMB window::WorldMap::~WorldMap()
{
}

THUMB void window::WorldMap::symbolDraw(int world)
{
    for (unsigned int i = 0; i < dq6::level::FieldSymbol::getArraySize(); i++) {
        if (dq6::level::FieldSymbol::getRecord(i)->getWorld() == world &&
            (dq6::level::FieldSymbol::getRecord(i)->getSymbol() == 1 ||
             dq6::level::FieldSymbol::getRecord(i)->getSymbol() - 1 > status::g_StageInfo.fieldChangeIndex_) &&
            status::g_StageInfo.getSymbolFlag(i)) {
            int y = dq6::level::FieldSymbol::getRecord(i)->getPosY();
            int x = dq6::level::FieldSymbol::getRecord(i)->getPosX();
            symbolSprite_.setPosition(x - 1, y - 3);
            symbolSprite_.setColor(0x1f, dss::abs(blinkCount_ / 4), 0);
            symbolSprite_.draw();
        }
    }
    blinkCount_++;
    if (blinkCount_ >= 0x80) {
        blinkCount_ = -0x7f;
    }
}
