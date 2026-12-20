#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/GameMonster.hpp"
#include "main/object/PaletteAnimationObject.hpp"

namespace btl {
    struct BattleMonster {
        static const unsigned int FLAG_ENABLE = 0x1;
        static const unsigned int FLAG_AIR_MONSTER = 0x2;
        static const unsigned int FLAG_PALETTE_LOOP = 0x4;  // DQ VI: the Astoron palette animation loops
        static const unsigned int FLAG_FRONT = 0x8;         // DQ VI: drawn 0x400 in front during an animation
        static const unsigned int FLAG_DEFENCE_END = 0x10;  // DQ VI: action 0x4c plays animation 0xd once

        GameMonster monsterDraw_;                       // 0x0000
        int monsterGroup_;                              // 0x1010
        int monsterIndex_;                              // 0x1014 changed by BaseActionStatus when the monster changes
        int screenPosition_;                            // 0x1018
        int screenWidth_;                               // 0x101C
        int actionindex_;                               // 0x1020
        int animindex_;                                 // 0x1024
        DataObject dataObject_;                         // 0x1028 palette animation file
        PaletteAnimationObject paletteAnimation_;       // 0x1038
        dss::Flag flag_;                                // 0x1058 FLAG_*

        BattleMonster();
        void setup(int monsterGroup, int monsterIndex);
        void cleanup();
        void draw();
        bool isEnable();
        void setAirMonster(bool flag);
        void setPosition(const dss::Fix32Vector3& position);
        dss::Fix32Vector3 getPosition();
        dss::Fix32Vector3 getNullPosition(int index, int no);
        bool isAirMonster();
        void startAnimation(int actionIndex, int animIndex);
        void startMosyasAnimation(int monsterId, int actionId);
        bool isLastFrame();
        void setCameraAnimation(int index);
        void startAnimation(int animIndex);
        void startAnimationWithLoop(int animIndex, int flag);
        void startAnimationCommon(int index, int nullIndex, int delay, int keep);   // DQ VI
        void startDefenceEndAnimation();
        bool isKingSlime();                             // DQ VI: monsters 0x84 and 0xa9
        int getMonsterIndex();
        bool startGattai();
        void disappearGattaiSlime();
        bool isAppearKingSlime2();
        void setPaletteAnim(int index);                 // DQ VI: MonsterAnim record (byte 0x17: pam suffix)
        void setPaletteAstoron(int flag);
        void setTransOfEnd();
        void setNextAnimationIndex(int index);
        void setupBossAnimation();                      // DQ VI
        bool isBossMonster();                           // DQ VI: monsters 0xf0..0xf3
        void setBossAnimation(int animIndex);           // DQ VI: DATA/MONSTER/BOSS/m%03d_%s.dssa.lz
        void setDefenceEnd(bool flag);                  // DQ VI
        bool isDefenceEnd();                            // DQ VI
    };
}
