#pragma once
#include <globaldefs.h>
#include "ov000/btl/BattleTransformAnimation.hpp"

namespace btl {
    // DQ VI (iOS name): monster transformation in battle
    struct BattleTransformManager {
        BattleTransformAnimation animation_;        // 0x000

        BattleTransformManager();
        ~BattleTransformManager();
        static BattleTransformManager* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void start(int a, int b, int c, int d);
        int isEnd();
    };
}
