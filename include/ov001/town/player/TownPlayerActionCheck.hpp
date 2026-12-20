#pragma once
#include <globaldefs.h>

namespace twn {
    struct TownStageManager;

    // DQ VI (iOS twn::TownPlayerActionCheck): the checks that start the town player's actions
    struct TownPlayerActionCheck {
        TownStageManager* stage_;               // 0x00

        void initialize();
        bool isActionIce();
        bool isActionKaidanUp();
        bool isActionRuraSuccess();
        bool isDoorAction();
        bool isFlallAction();
        bool isIkadaAction();
        bool isRopeAction();
        bool isRuraFailedAction();
        bool isShipAction();
        bool isSubeAction();
        bool isKaifukuAction();
        bool isGimmick();
        bool isClimbAction();
        bool isSpa();
        bool isJump();
    };

    extern TownPlayerActionCheck g_TownPlayerActionCheck;
}
