#pragma once
#include <globaldefs.h>
#include "main/fld/FldStage.hpp"

namespace btl {
    struct BattleStage {
        FldStage stage_;                            // 0x000
        dss::Fix32Vector3 prev_;                    // 0x928
        dss::Fix32Vector3 next_;                    // 0x934
        int frame_;                                 // 0x940
        int counter_;                               // 0x944
        char mapName_[32];                          // 0x948
        int fadeInUid_;                             // 0x968 map object fading in (0: none)
        int fadeInCounter_;                         // 0x96C

        static const int FADE_IN_FRAME = 30;

        BattleStage();
        ~BattleStage();
        static BattleStage* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void setMapUidFadeIn(int uid);
        void execFade();
        bool isFade();
        void setRGBRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    };
}
