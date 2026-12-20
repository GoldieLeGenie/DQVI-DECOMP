#pragma once
#include <globaldefs.h>

namespace btl
{
    struct BattleWindowSystem {
        int unused_00;                             // 0x00

        BattleWindowSystem();
        static BattleWindowSystem* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
    };
} // namespace btl
