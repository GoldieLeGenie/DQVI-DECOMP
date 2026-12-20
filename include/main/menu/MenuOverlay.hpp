#pragma once
#include <globaldefs.h>
#include "main/dss/OverlaySlot.hpp"


void loadWindowOverlay(int type, int byChunks);  // DQ VI: 1 = ov011, 2 = ov010, 3 = ov012, 4 = ov013
void unloadWindowOverlay();                        // unload the menu overlay
