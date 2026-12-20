#pragma once
#include <globaldefs.h>
#include "ov001/town/character/TownCharacterDraw.hpp"
#include "ov001/town/character/TownMonsterDraw.hpp"
#include "ov001/town/character/TownModelDraw.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCharacterStorage): the draws of the town characters, 0x8928 bytes
    struct TownCharacterStorage {
        enum {
            STORAGE_CHARACTER_NONE = 0,
            STORAGE_CHARACTER_NORMAL = 1,
            STORAGE_CHARACTER_SPRITE = 2,
            STORAGE_CHARACTER_MODEL = 3,
        };

        static const int CHARACTER_MAX = 32;
        static const int SPRITE_MAX = 3;
        static const int MODEL_MAX = 1;

        int characterCount_;                    // 0x0000
        int monsterCount_;                      // 0x0004
        int modelCount_;                        // 0x0008
        int unused_0c;                             // 0x000C
        TownCharacterDraw normal_[CHARACTER_MAX];       // 0x0010
        TownMonsterDraw monster_[SPRITE_MAX];           // 0x5410
        TownModelDraw model_[MODEL_MAX];                // 0x8614

        TownCharacterStorage();
        ~TownCharacterStorage();
        void initialize();
        void terminate();
        TownCharacterDrawBase* getContainer(int type);
        void restoreContainer(int type);
    };
}
