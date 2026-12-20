#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/PaletteAnimationObject.hpp"

namespace btl {
    // DQ VI: split monster animation of a transformation (data/monster/split/m%03d*)
    struct BattleTransformEffect {
        FileDataObject textureData_;             // 0x000 m%03d.tex.lz
        TextureObject* texture_;                    // 0x010
        DataObject dssaData_;                       // 0x014 m%03d_%02d.dssa
        DSSAObjectWithCamera dssa_;                 // 0x024
        DataObject paletteData_;                    // 0x0C8 m%03d.pam
        PaletteAnimationObject palette_;            // 0x0D8
        int id_;                                    // 0x0F8 split monster id
        int index_;                                 // 0x0FC MonsterTransform record
        int frame_;                                 // 0x100
        int part_;                                  // 0x104 next dssa file
        int z_;                                     // 0x108
        int enable_;                                // 0x10C
        int reverse_;                               // 0x110

        BattleTransformEffect();
        ~BattleTransformEffect();
        void setup(int id, int z, int reverse);
        void execute();
        void cleanup();
        bool loadNext();
        bool isEnd();
    };

    // DQ VI (iOS name): monster transformation animation
    struct BattleTransformAnimation {
        int enable_;                                // 0x000
        int step_;                                  // 0x004
        BattleTransformEffect effect_;              // 0x008
        int monster1_;                              // 0x11C monster shown first
        int monster2_;                              // 0x120 monster shown after the split animation
        int monster3_;                              // 0x124 monster added at the end (0xf2: also 0xf5 and 0xf4)
        int effectId_;                              // 0x128 first split animation
        int frame_;                                 // 0x12C
        int wait_;                                  // 0x130
        int count_;                                 // 0x134
        int monster_;                               // 0x138 monster party index
        int unused_13c;                                // 0x13C

        BattleTransformAnimation();
        ~BattleTransformAnimation();
        void setup(int monster1, int monster2, int monster3, int effectId);
        void draw();
        void execute();
        void cleanup();
        bool isEnd();
    };
}
