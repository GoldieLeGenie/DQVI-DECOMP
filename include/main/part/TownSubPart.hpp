#pragma once
#include <globaldefs.h>
#include "main/global/GlobalGamePart.hpp"

#include "ov001/town/TownSystem.hpp"   // twn::TownSubSystem

// DQ VI: second town part (GAME_PART 12), same setup as twn::TownPart without the DS Protect checks
struct TownSubPart : args::GamePart {
    int swapMode_;                              // 0x04 onSwapBuffersPart uses manual sorting when 0

    virtual void initialize();
    virtual void terminate();
    virtual void onExecutePart();
    virtual void onDrawPart();
    virtual void onWindowPart();
    virtual void onDebugPart();
    virtual void onSwapBuffersPart();
};

extern TownSubPart g_TownSubPart;
