#include "ov012/casino/CasinoSlotEffect.hpp"
#include "ov012/casino/CasinoStage.hpp"

const char* casino::CasinoSlotEffect5Reel::stageSlot100 = "e08din1";
const char* casino::CasinoSlotEffect5Reel::stageSlot10 = "e07din1";
const char* casino::CasinoSlotEffect5Reel::stageSlot1 = "e06din1";

THUMB void casino::CasinoSlotEffect5Reel::playLightAnim(int pos, int hitData, int bingoType)
{
    short data = hitData;
    short hitPanel = data + 0x233;
    short nmlPanel = data + 0x221;
    short bingoPanel = data + 0x245;
    short spPanel = data + 0x257;
    CasinoStage::getSingleton()->setObjectDraw(pos + 0x1f8, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(pos + 0x1f5, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw((short)(pos % 3) + 0x1f5, 0, 1);
    if (bingoType != 2) {
        CasinoStage::getSingleton()->setObjectDraw(hitPanel, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(nmlPanel, 0, 1);
        if (bingoType == 1) {
            CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
            CasinoStage::getSingleton()->setObjectDraw(0x201, 0, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(spPanel, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(bingoPanel, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x203, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x202, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21e, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21d, 0, 1);
    }
}

THUMB void casino::CasinoSlotEffect5Reel::playDarkAnim(int pos, int hitData, int bingoType)
{
    short data = hitData;
    short hitPanel = data + 0x233;
    short nmlPanel = data + 0x221;
    short bingoPanel = data + 0x245;
    short spPanel = data + 0x257;
    CasinoStage::getSingleton()->setObjectDraw(pos + 0x1f8, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw((short)(pos % 3) + 0x1f5, 1, 1);
    if (bingoType != 2) {
        CasinoStage::getSingleton()->setObjectDraw(hitPanel, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(nmlPanel, 1, 1);
        if (bingoType == 1) {
            CasinoStage::getSingleton()->setObjectDraw(0x202, 0, 1);
            CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(spPanel, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(bingoPanel, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x203, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21e, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
    }
}

THUMB char* casino::CasinoSlotEffect5Reel::getSlotStageName(int type)
{
    if (type <= 4) {
        return (char*)stageSlot1;
    }
    if (type <= 8) {
        return (char*)stageSlot10;
    }
    return (char*)stageSlot100;
}

THUMB void casino::CasinoSlotEffect5Reel::setLineLamp(int line, bool flag)
{
    if (flag) {
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f8, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f5, 0, 1);
    } else {
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f8, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f5, 1, 1);
    }
}

THUMB void casino::CasinoSlotEffect5Reel::setLampReelOff()
{
    for (int i = 0; i < 20; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x209, 0, 1);
    }
    setLampOff();
}

THUMB void casino::CasinoSlotEffect5Reel::setLampOff()
{
    for (int i = 0; i < 16; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x1f5, 0, 1);
    }
    for (int i = 0; i < 0x4a; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x21d, 0, 1);
    }
    for (int i = 0; i < 3; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x1f5, 1, 1);
    }
    for (int i = 0; i < 0x12; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x21f, 1, 1);
    }
    CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
}

THUMB int casino::CasinoSlotEffect5Reel::setBingoAnim(int image, int count)
{
    CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
    int base = image * 3;
    CasinoStage::getSingleton()->setObjectDraw(0x233 - (count - 2) + base, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x221 - (count - 2) + base, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
    return base - (count - 2);
}

THUMB void casino::CasinoSlotEffect5Reel::setBigBingoAnim()
{
    for (int i = 0; i < 16; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x1f5, 0, 1);
    }
    for (int i = 0; i < 0x4a; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x21d, 0, 1);
    }
    for (int i = 0; i < 3; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x1f5, 1, 1);
    }
    for (int i = 0; i < 0x12; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x243, 1, 1);
    }
    CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x204, 1, 1);
    CasinoStage::getSingleton()->stage_.eventAnim(1, 0);
}
