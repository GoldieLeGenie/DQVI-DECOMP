#pragma once
#include <globaldefs.h>
#include "ov001/town/riseup/TownRiseupIcon.hpp"
#include "ov001/town/riseup/TownRiseupSprite.hpp"
#include "ov001/town/riseup/TownRiseupModel.hpp"
#include "ov001/town/riseup/TownRiseupScriptMove.hpp"
#include "ov001/town/riseup/TownRiseupMedal.hpp"
#include "ov001/town/riseup/TownRiseupExhibit.hpp"

namespace twn {
    struct TownRiseupStorage {
        static const unsigned int RISEUP_ICON_MAX = 6;
        static const unsigned int RISEUP_SPRITE_MAX = 16;
        static const unsigned int RISEUP_MODEL_MAX = 1;
        static const unsigned int RISEUP_SCRIPT_MOVE_MAX = 2;
        static const unsigned int RISEUP_MEDAL_MAX = 1;

        // DQ VI has no exhibit containers
        TownRiseupIcon icon_[RISEUP_ICON_MAX];                  // 0x0000
        TownRiseupSprite sprite_[RISEUP_SPRITE_MAX];            // 0x0138
        TownRiseupModel model_[RISEUP_MODEL_MAX];               // 0x1378
        TownRiseupScriptMove script_[RISEUP_SCRIPT_MOVE_MAX];   // 0x16D8
        TownRiseupMedal medal_[RISEUP_MEDAL_MAX];               // 0x1750
        int iconCounter_;                                       // 0x1850
        int spriteCounter_;                                     // 0x1854
        int modelCounter_;                                      // 0x1858
        int scriptCounter_;                                     // 0x185C
        int medalCounter_;                                      // 0x1860

        TownRiseupStorage();
        ~TownRiseupStorage();
        void initialize();
        void terminate();
        TownRiseupBase* getContainer(int type);
        void restoreContainer(int type);
        int getSpriteNum();
    };
}
