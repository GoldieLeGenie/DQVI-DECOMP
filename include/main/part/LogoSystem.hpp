#pragma once
#include <globaldefs.h>

// DQ VI (0x020895ac..0x02089884): the boot logos that DQ V's MenuPart drew itself, run by a small script
// (s_script: 1 start the opening, 2-4 show/hide logo 0-2, 5 fade in, 6 fade out, 7-9 wait 30/60/120 frames)
struct LogoSystem {
    // no fields: the state is in static variables of LogoSystem.cpp

    static LogoSystem* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
};
