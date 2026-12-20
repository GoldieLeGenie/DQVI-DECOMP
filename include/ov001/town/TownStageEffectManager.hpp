#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "ov001/town/stage/effect/TownStageTinction.hpp"
#include "ov001/town/stage/effect/TownStageWrap.hpp"
#include "ov001/town/stage/effect/TownStageWireTrap.hpp"
#include "ov001/town/stage/effect/TownSpotlight.hpp"

namespace twn {
    struct TownStageLightning {
        int frame_;                                 // 0x00
        int counter_;                               // 0x04
        int lightCounter_;                          // 0x08
        int phase_;                                 // 0x0C
        int light_;                                 // 0x10
        int dark_;                                  // 0x14
        int enable_;                                // 0x18
        DataObject lightData_;                          // 0x1C
        DataObject lightData2_;                          // 0x2C

        TownStageLightning();
        ~TownStageLightning();
        void setup();
        void start(int first);
        void cleanup();
        void execute();
        void setEnable(bool enable);
    };

    struct TownStageNinePuzzle {
        static const int modelOffset = 500;
        static const int collisionOffset = 510;
        static const int distance_ = 0x8000;
        static const unsigned char defaultSection[3][3];

        int moveFrame_;                             // 0x00
        int phase_;                                 // 0x04
        int moveId_;                                // 0x08
        int enable_;                                // 0x0C
        int moveSection_;                           // 0x10
        int moveDirect_;                            // 0x14
        int ctrl_;                                  // 0x18

        TownStageNinePuzzle();
        ~TownStageNinePuzzle();
        void setup();
        void cleanup();
        void execute();
        bool checkMovable();
        void setSlideMove();
        void relocation(int id, int x, int z);
        void initPuzzle();
        bool checkPuzzleMove();
    };

    // DQ VI mirror room effect (iOS TownStageMirror), 0x14C bytes
    struct MIRROR_CHARACTER {
        int party;                                  // 0x00 party member (else a town character)
        int rect;                                   // 0x04 MirrorRect index showing it (-1: none)
        int chara;                                  // 0x08 TownCharacterManager index of the image
        int index;                                  // 0x0C party chara index / ctrl number
    };

    struct TownStageMirror {
        static const int MIRROR_CHARACTER_MAX = 18;
        static const int MIRROR_RECT_MAX = 8;

        MIRROR_CHARACTER chara_[18];                // 0x000
        int charaCount_;                            // 0x120
        int rect_[8];                               // 0x124
        int rectCount_;                             // 0x144
        int enable_;                                // 0x148

        TownStageMirror();
        ~TownStageMirror();
        void setup();
        void setupMirrorRect();
        void resetMirrorCharacter();
        void setPartyMirrorImage(int index);
        void setupMirrorParty();
        void addPlyaerMirrorImage(int index);
        void setupMirrorCharacter(int index);
        int isMirrorCharacterShow(int index);
        void cleanup();
        void execute();
    };

    // DQ VI 2D animation drawn over the town (ov001 0x021416e4), 0xC8 bytes
    struct TownStageSprite {
        int unused_00;                                 // 0x00
        DataObject data_;                           // 0x04
        DSSAObject2D object_;                       // 0x14
        LZDataObject lzData_;                    // 0xB4
        int unused_c4;                                 // 0xC4

        TownStageSprite();
        ~TownStageSprite();
        void setup();
        void load(void* texture, DataObject& archive, int index);
        void release();
        void cleanup();
        void draw();
        int isEnd();
    };

    struct TownStageEffectManager {
        static const int MAX_TORCH = 2;

        TownStageTinction tinct_;                   // 0x000
        TownSpotlight spotlight_;                // 0x024
        TownStageMirror mirror_;                    // 0x168
        TownStageSprite sprite_;                 // 0x2B4

        TownStageEffectManager();
        ~TownStageEffectManager();
        static TownStageEffectManager* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void loadStage();
        void setRGBRate(dss::Fix32Vector3& rate, int realTime);
        void setSpotlight(dss::Fix32Vector3* pos);
        void clearSpotlight();
        void setLightSize(int min, int size);
        void setLightAlpha(unsigned char alpha);
        void adjustLightAlpha(unsigned char alpha);
        void setBlindAlpha(unsigned char alpha);
    };
}
