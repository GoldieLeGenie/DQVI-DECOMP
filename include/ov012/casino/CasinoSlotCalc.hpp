#pragma once
#include <globaldefs.h>

namespace casino {
    struct Casino_SlotMachine;

    // DQ VI (iOS names): slot machine rules by machine type (types 10.. are the 3 reel machines, 0xe has 32 images)
    struct CasinoSlotCalc {
        static int getResultCoin(Casino_SlotMachine& machine, int type, int bet);
        static int getResult5Reel(Casino_SlotMachine& machine, int type, int bet);
        static int getResult3Reel(Casino_SlotMachine& machine, int type, int bet);
        static int getResult5ReelLine(Casino_SlotMachine& machine, int line);
        static int getResult3ReelLine(Casino_SlotMachine& machine, int type, int line);
        static int getDiameter(int type);
        static int get3DrumData(int type, int image, int reel);
        static int get5DrumData(int table, int image, int reel);
        static bool isReel3Slot(int type);
        static int getReelCount(int type);
        static int getMaxBetCoin(int type);
        static int getImageSize(int type);
        static int getMaxReelImage(int type);
        static int getBingoLineMax(int type);
    };
}
