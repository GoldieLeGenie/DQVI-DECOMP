#pragma once
#include <globaldefs.h>

namespace casino {
    // DQ VI (iOS names): lamps and panels of the 5 reel machines (DQ V CasinoSlot code, made static)
    struct CasinoSlotEffect5Reel {
        static const char* stageSlot10;
        static const char* stageSlot100;
        static const char* stageSlot1;

        static void playLightAnim(int pos, int hitData, int bingoType);
        static void playDarkAnim(int pos, int hitData, int bingoType);
        static char* getSlotStageName(int type);
        static void setLineLamp(int line, bool flag);
        static void setLampReelOff();
        static void setLampOff();
        static int setBingoAnim(int image, int count);
        static void setBigBingoAnim();
    };

    // lamps of the 3 reel machines (types 10..)
    struct CasinoSlotEffect3Reel {
        static const char* stageSlot;

        static void setLampOff();
        static void setLineLamp(int line, bool flag);
        static int setBingoAnim(int image);
        static void playLightAnim(int hitData);
        static void playDarkAnim(int hitData);
    };
}
