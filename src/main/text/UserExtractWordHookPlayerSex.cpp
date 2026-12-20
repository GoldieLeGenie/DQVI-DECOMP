#include "main/text/TextHook.hpp"
#pragma always_inline off

THUMB int UserExtractWordHook::getPlayerSex(int playerIndex)
{
    int sex = 2;
    switch (playerIndex) {
        case 1: sex = 0; break;
        case 2: sex = 0; break;
        case 3: sex = 1; break;
        case 4: sex = 0; break;
        case 5: sex = 1; break;
        case 6: sex = 0; break;
        case 7: sex = 0; break;
        case 8: sex = 1; break;
        case 9: sex = 0; break;
        case 10: sex = 1; break;
        case 11: sex = 1; break;
        case 12: sex = 1; break;
        case 13: sex = 0; break;
        case 14: sex = 1; break;
        case 15: sex = 0; break;
        case 16: sex = 1; break;
        case 17: sex = 0; break;
        case 18: sex = 1; break;
        case 19: sex = 0; break;
        case 20: sex = 0; break;
        case 21: sex = 0; break;
        case 22: sex = 0; break;
        case 23: sex = 0; break;
        case 24: sex = 0; break;
        case 25: sex = 0; break;
        case 26: sex = 0; break;
        case 27: sex = 0; break;
        case 28: sex = 1; break;
        case 29: sex = 0; break;
    }
    return sex;
}
