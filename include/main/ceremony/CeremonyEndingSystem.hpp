#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/TextureObject.hpp"

namespace ceremony {
    // Staff roll of the ending (DQ VI: in main, no petals, parts from dq6ds_endroll_separate.dat)
    struct CeremonyEndingSystem : args::GameSystem {
        enum {
            DIVISION = 3,
            ROLL_MAX = 6,
        };
        enum {
            ENDING_PHASE_FADEIN = 0,
            ENDING_PHASE_KEYWAIT = 1,
            ENDING_PHASE_FADEOUT = 2,
            ENDING_PHASE_LASTROLL = 3,
            ENDING_PHASE_STOP = 4,
        };

        int lineY_[128];                        // 0x004
        int pageY_[DIVISION];                   // 0x204
        Sprite2D rollSprite_[DIVISION];         // 0x210
        LZDataObject rollData_[DIVISION];    // 0x2B8
        TextureObject* rollTexture_[DIVISION];  // 0x2E8
        int rollStart_[ROLL_MAX];               // 0x2F4
        int rollEnd_[ROLL_MAX];                 // 0x30C
        int index_;                             // 0x324
        int lineCount_;                         // 0x328
        int phase_;                             // 0x32C
        int counter_;                           // 0x330
        int endStaff_;                          // 0x334

        CeremonyEndingSystem();
        ~CeremonyEndingSystem();
        static CeremonyEndingSystem* getSingleton();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
        void setNextPhase(int phase);
        bool isEnd();
    };
}
