#pragma once
#include <globaldefs.h>
#include "main/global/GlobalGamePart.hpp"

namespace curling {
    // DQ VI: the curling minigame part (ov002)
    struct CurlingPart : args::GamePart {
        virtual void initialize();
        virtual void terminate();
        virtual void onExecutePart();
        virtual void onDrawPart();
        virtual void onWindowPart();
        virtual void onDebugPart();
        virtual void onSwapBuffersPart();
    };
}

extern curling::CurlingPart g_CurlingPart;
