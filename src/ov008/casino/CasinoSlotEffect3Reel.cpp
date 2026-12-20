#include "ov012/casino/CasinoSlotEffect.hpp"
#include "ov012/casino/CasinoStage.hpp"

const char* casino::CasinoSlotEffect3Reel::stageSlot = "e11din1";

THUMB void casino::CasinoSlotEffect3Reel::setLampOff()
{
    CasinoStage::getSingleton()->setObjectDraw(0x222, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x221, 1, 1);
    for (int i = 0; i < 8; i++) {
        CasinoStage::getSingleton()->setObjectDraw(i + 0x219, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(i + 0x1fb, 1, 1);
    }
}

THUMB void casino::CasinoSlotEffect3Reel::setLineLamp(int line, bool flag)
{
    if (flag) {
        CasinoStage::getSingleton()->setObjectDraw(line + 0x213, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f5, 0, 1);
    } else {
        CasinoStage::getSingleton()->setObjectDraw(line + 0x213, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + 0x1f5, 1, 1);
    }
}

THUMB int casino::CasinoSlotEffect3Reel::setBingoAnim(int image)
{
    if (image == 0) {
        CasinoStage::getSingleton()->stage_.eventAnim(1, 0);
        return 0x222;
    }
    return image;
}

THUMB void casino::CasinoSlotEffect3Reel::playLightAnim(int hitData)
{
    if (hitData == 0x222) {
        CasinoStage::getSingleton()->setObjectDraw(0x222, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x221, 0, 1);
        for (int i = 0; i < 8; i++) {
            CasinoStage::getSingleton()->setObjectDraw(i + 0x219, 1, 1);
            CasinoStage::getSingleton()->setObjectDraw(i + 0x1fb, 0, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(hitData + 0x219, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(hitData + 0x1fb, 0, 1);
    }
}

THUMB void casino::CasinoSlotEffect3Reel::playDarkAnim(int hitData)
{
    if (hitData == 0x222) {
        CasinoStage::getSingleton()->setObjectDraw(0x222, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x221, 1, 1);
        for (int i = 0; i < 8; i++) {
            CasinoStage::getSingleton()->setObjectDraw(i + 0x219, 0, 1);
            CasinoStage::getSingleton()->setObjectDraw(i + 0x1fb, 1, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(hitData + 0x219, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(hitData + 0x1fb, 1, 1);
    }
}
