#include "main/script/ScriptTypesUtility.hpp"
#include "main/status/GameFlag.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"

THUMB int script::ScriptTypesUtility::scriptDirToProgramDir(int dir)
{
    switch (dir) {
    case 0:
        return 0;
    case 1:
        return -0x4000;
    case 2:
        return -0x8000;
    case 3:
        return 0x4000;
    case 4:
        return -0x2000;
    case 5:
        return -0x6000;
    case 7:
        return 0x2000;
    case 6:
        return 0x6000;
    }
    return -1;
}

THUMB int script::ScriptTypesUtility::typeToDirection(int type)
{
    switch (type) {
    case 1:
        return 3;
    case 3:
        return 1;
    case 4:
        return 7;
    case 5:
        return 6;
    case 7:
        return 5;
    case 6:
        return 5;
    }
    return type;
}

THUMB int script::ScriptTypesUtility::scriptMoveTypeToProgramMoveType(int type)
{
    switch (type) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 0;
    }
    return 0;
}

THUMB int script::ScriptTypesUtility::speedTableToSpeedValue(int speed)
{
    switch (speed) {
    case 0:
        return 0x800;
    case 1:
        return 0x1000;
    case 2:
        return 0x1800;
    case 3:
        return 0x2000;
    case 4:
        return 0x2333;
    case 5:
        return 0x2666;
    case 6:
        return 0x2999;
    case 7:
        return 0x2CCC;
    case 8:
        return 0x3000;
    case 9:
        return 0x3800;
    case 10:
        return 0x4000;
    case 11:
        return 0x5000;
    case 12:
        return 0x6000;
    case 13:
        return 0x8000;
    }
    return -1;
}

THUMB int script::ScriptTypesUtility::getScriptVoice(int voice)
{
    switch (voice) {
    case 0:
        return 0x30;
    case 1:
        return 0x31;
    case 2:
        return 0x32;
    case 3:
        return 0x33;
    case 4:
        return 0x39;
    }
    return 0x32;
}

THUMB void setFlagByType(unsigned int type, unsigned int index, unsigned int flag)
{
    switch (type) {
    case 0:
        if (flag) {
            g_AreaFlag.set(index);
        } else {
            g_AreaFlag.remove(index);
        }
        break;
    case 1:
        if (flag) {
            g_LocalFlag.set(index);
        } else {
            g_LocalFlag.remove(index);
        }
        break;
    case 2:
        if (flag) {
            g_GlobalFlag.set(index);
        } else {
            g_GlobalFlag.remove(index);
        }
        break;
    }
}
