#pragma once
#include <globaldefs.h>

// Game region of the build (sets the game code)
struct RegionInitializer {
    RegionInitializer();
};

void initRegion();                               // DQ VI 0x020201d4: region 3, then setRegionGameCode
void setRegionGameCode();                        // set the game code of the region
int getGameRegion();                         // game region (1: JP, 2: NA, 3: EU)
int getGgid();                         // region code

extern const char* g_gameCode;               // game code (DQ VI)
