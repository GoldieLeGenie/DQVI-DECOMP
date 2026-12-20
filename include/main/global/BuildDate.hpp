#pragma once
#include <globaldefs.h>

// DQ V: build date and time of the game. DQ VI: the constructor is empty (0x0202b8c4) and the object is 0x20 bytes
struct BuildDate {
    char unused_00[0x20];                          // 0x00

    BuildDate();
};
