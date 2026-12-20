#pragma once
#include <globaldefs.h>
#include "ov012/casino/CasinoMiniGameBase.hpp"

namespace casino {
    // DQ VI layout (0x90 bytes): 5 reel machines (types 0-9) and 3 reel machines (types 10..)
    struct CasinoSlot : CasinoMiniGameBase {
        static const char* stageSlot100;
        static const int reelMax = 5;

        int slotType_;                          // 0x08
        int waitTimer_;                         // 0x0C
        int stopFlag_;                          // 0x10
        int bingoType_;                         // 0x14
        int reelBase_;                          // 0x18 first reel object id (0x209 or 0x203)
        int reelImage_;                         // 0x1C reel objects per machine (5 or 3)
        int reelID[reelMax];                    // 0x20
        int lineBingo[9];                       // 0x34
        int bingoCounter[9];                    // 0x58
        int hitData_[reelMax];                  // 0x7C lamp panel per line

        CasinoSlot();
        static CasinoSlot* getSingleton();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
        virtual char* getStageName();
        void playLightAnim(int pos);
        void playDarkAnim(int pos);
        void setSlotType(int type, int reel);     // DQ VI: two arguments
        void rotReel(int index, unsigned short angle);
        char* getSlotStageName(int type);
        void stopEventAnim();
        void setUseReel(int type, int flag);
        void turnLampOff();                     // DQ VI (iOS setLampOff): 5 or 3 reel lamps
        void turnBigBingoAnim();                // DQ VI (iOS setBigBingoAnim): only the 5 reel machines
        void turnLineLamp(int line, bool flag); // DQ VI (iOS setLineLamp)
        void setLampReelOff();
        void setLineBingo(int line);
        int setBingoAnim(int image, int count, int line);   // DQ VI: the line (5 or 3 reel effect)
        void judgeBingoType(int type);
        void resetLineBingo();                  // DQ VI (iOS clearHitData)
        bool isSpecialBingo();                  // DQ VI (iOS isThreeSeven)
        void setBingoType(int type);
    };
}
