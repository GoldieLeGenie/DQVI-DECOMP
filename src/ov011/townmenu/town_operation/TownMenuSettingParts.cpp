#include "main/menu/MenuPartsDraw.hpp"

// Cursor parts of TownMenu_OPERATION_SETTING (x/y set by drawSettingCursors)
MenuParts g_TownMenuSettingParts[] __attribute__((aligned(4))) = {
    { 0x15, 0xb5, 0, 0, 0, 0x20, 0, 0 },
    { 0x15, 0xb5, 0, 0, 0, 0x3c, 0, 0 },
    { 0x15, 0xb5, 0, 0, 0, 0x4e, 0, 0 },
    { 0x15, 0xb4, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0, 0, 0, 0, 0, 0, 0 },
};
