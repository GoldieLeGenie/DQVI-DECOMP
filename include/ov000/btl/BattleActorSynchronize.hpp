#pragma once
#include <globaldefs.h>

namespace btl {
    // DQ VI (iOS name): animations started together on other monsters (MonsterSynchronize)
    struct BattleActorSynchronize {
        static void startSynchronize(int monster, int action);
        static void setSynchronize(int index);
    };
}
