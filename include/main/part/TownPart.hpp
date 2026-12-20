#pragma once
#include <globaldefs.h>
#include "main/global/GlobalGamePart.hpp"

namespace twn
{
    struct TownPart : args::GamePart {
        int swapMode_;                          // 0x04 DQ VI: onSwapBuffersPart uses manual sorting when 0

        virtual void initialize();
        virtual void terminate();
        virtual void onExecutePart();
        virtual void onDrawPart();
        virtual void onWindowPart();
        virtual void onDebugPart();
        virtual void onSwapBuffersPart();
    };
} // namespace twn

extern twn::TownPart g_TownPart;
