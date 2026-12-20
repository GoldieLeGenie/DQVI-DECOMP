#pragma once
#include <globaldefs.h>
#include "ov012/casino/Casino_SlotReel.hpp"

namespace casino {
    // DQ VI layout (0x138 bytes): 3 or 5 reels depending on the machine type
    struct Casino_SlotMachine {
        static const int REEL_MAX = 5;

        int slotTable_;                         // 0x00
        int unused_04;                             // 0x04
        int reelCount_;                         // 0x08
        Casino_SlotReel reel_[REEL_MAX];        // 0x0C

        Casino_SlotMachine();
        ~Casino_SlotMachine();
        void setupSlot(int table, int type);    // DQ VI: the machine type
        void setReelCount(int count);
        void resetSlot();
        bool scrollSlot();
        void setCoordinateImage(int type);      // DQ VI: the machine type
        int getResult(int reel, Casino_SlotReel::REEL_POS pos);
        int getTotalCoin(int type, int bet);    // DQ VI: normal or special machine
    };
}
