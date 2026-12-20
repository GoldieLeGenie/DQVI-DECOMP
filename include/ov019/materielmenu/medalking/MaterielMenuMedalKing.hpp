#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // medal king: takes the small medals and gives the prizes (code in ov019, instance in ov013)
    struct MaterielMenuMedalKing : MenuBase {
        enum MEDALKING_MODE {
            MODE_JUDGE = 0,
            MODE_ALL_REWARD = 1,
            MODE_END = 2,
        };

        int soundFlag_;                         // 0x1C the fanfare was started
        int rewardGiven_;                       // 0x20
        short medal_;                           // 0x24 medals given to the king
        short playerMedal_;                     // 0x26 medals the party brings
        signed char mode_;                      // 0x28 MEDALKING_MODE
        signed char rewardIndex_;               // 0x29 next MedalPrize record

        virtual void menuSetup();
        virtual void menuUpdate();
        void selectMessage();
        void kingJudge();
        void getReward();
        void haveAllReward();
        bool judgeReward();
        void openMessage(int index1, int index2, int index3, int index4);
    };

    extern MaterielMenuMedalKing gMaterielMenuMedalKing;
}
