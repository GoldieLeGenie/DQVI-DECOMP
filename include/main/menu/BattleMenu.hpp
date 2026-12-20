#pragma once
#include <globaldefs.h>

namespace menu {
    void BattleMenu_setHoppingNumber(int x, int y, int value, int delay, int* digits);   // DQ VI: digits gets the digit indexes
    void BattleMenu_setHoppingDigitPosition(int index, int x, int y, int value, int pos);  // DQ VI
    int BattleMenu_isHoppingDigitFree(int index);                                         // DQ VI
}
