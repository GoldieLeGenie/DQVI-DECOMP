#pragma once
#include <globaldefs.h>
#include "main/cmn/CommonEffectResource.hpp"
#include "main/data/DataObject.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/object/GameMonster.hpp"
#include "main/object/PaletteAnimationObject.hpp"
#include "ov006/book/BookEffectGroup.hpp"

namespace book
{
    struct BookSystem;

    // monster of the monster book page, with its attack animations and effects
    struct BookMonsterDraw {
        int monsterIndex_;                      // 0x0000 DQ VI: the index (DQ V kept the MonsterData record)
        int actionIndex_;                       // 0x0004
        int defaultAnimation_;                  // 0x0008
        int counter_;                           // 0x000C
        BookSystem* system_;                    // 0x0010
        GameMonster character_;                 // 0x0014
        DataObject dataObject_;                 // 0x1024 palette animation file
        PaletteAnimationObject paletteAnim_;    // 0x1034
        BookEffectGroup effect_;                // 0x1054
        cmn::CommonEffectResource resource_;    // 0x1448
        int wait_;                              // 0x1D40
        int effectID_;                          // 0x1D44
        dss::Fix32Vector3 position_;            // 0x1D48 DQ VI
        unsigned short anim_[6];                // 0x1D54
        unsigned short action_[6];              // 0x1D60
        int animIndexCount_;                    // 0x1D6C

        BookMonsterDraw();
        ~BookMonsterDraw();
        static BookMonsterDraw& getSingleton();
        void initialize();
        void terminate();
        void setup(int index);
        void cleanup();
        void execute();
        void draw();
        void startAnimation(int animIndex);
        bool isActivate();
        void setPaletteAnim(int animNo);
        void setupEffect(int index);
        void cleanupEffect();
        int getMonsterAnimIndex(unsigned short monsterId, unsigned short actionId, unsigned short animId);
    };
} // namespace book
