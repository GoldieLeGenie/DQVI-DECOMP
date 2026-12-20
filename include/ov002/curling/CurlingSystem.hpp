#pragma once
#include <globaldefs.h>

namespace curling {
    // DQ VI (ov002): the curling minigame (iOS name)
    struct CurlingSystem {
        CurlingSystem();                        // defined at the end of CurlingStage.cpp, like the ROM
        ~CurlingSystem();
        static CurlingSystem* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void setupLevelData();
        void setDSSASetting();
    };
}
