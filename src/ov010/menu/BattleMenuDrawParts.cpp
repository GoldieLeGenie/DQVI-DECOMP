#pragma ipa file
#include "ov018/menu/BattleMenuDraw.hpp"
#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMonsterNamePlate.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"

using menu::MenuStatusInfo;

// strings of the value tables (4-byte aligned in the ROM, so arrays padded to 4)
static char s_str_0217eb20[4] = ":";
static char s_str_0217eb54[8] = "\xff\xfe\xa6\x24";
static char s_str_0217eb4c[8] = "\xff\xfe\xa6\x24";
static char s_str_0217eb2c[8] = "\xff\xfe\xa7\x24";
static char s_str_0217eb34[8] = "\xff\xfe\xa6\x24";
static char s_str_0217eb3c[8] = "\xff\xfe\xa7\x24";
static char s_str_0217eb24[8] = "\xff\xfe\xbe\x24";
static char s_str_0217eb44[8] = "\xff\xfe\xa6\x24";
static char s_str_0217eb5c[8] = "\xff\xfe\xa7\x24";
// parts lists (their definition order sets the .data layout)
static MenuParts s_parts_0217ebb8[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 0x0, 0x0, 0xbe, 0x18 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ebf0[] = {
    { 0x0c, 0xf4, 0x0, 0, 0x0, 0x0, 0x18, 0x18 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ebd4[] = {
    { 0x09, 0x00, 0x2, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ed40[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x6, 0x7, 0x60, 0xa },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec0c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 0x68, 0x48, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec28[] = {
    { 0x09, 0x00, 0x1, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec44[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0x8, 0x60, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217eb9c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x70, 0x100, 0x30 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec60[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x60, 0x42, 0x18, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec7c[] = {
    { 0x15, 0xb5, 0x0, 0, 0x0, 0x10, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ec98[] = {
    { 0x09, 0x00, 0x3, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ecd0[] = {
    { 0x0e, 0x09, (short)0xf000, 0, 0x2, 0x8, 0x3e, 0x30 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ecec[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 0x8, 0x10, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ed08[] = {
    { 0x0c, 0xf4, 0x0, 0, 0xe0, 0xa0, 0x18, 0x18 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ed24[] = {
    { 0x0a, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ecb4[] = {
    { 0x09, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217eb64[] = {
    { 0x15, 0xb4, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217eb80[] = {
    { 0x0a, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ed5c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x40, 0x48 },
    { 0x17, 0x00, (short)0xf000, 1, 0x0, 0x10, 0x40, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ed86[] = {
    { 0x0d, 0x08, (short)0xf000, 4, 0x14, 0x34, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x18, 0x34, 0x20, 0xa },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217edb0[] = {
    { 0x0d, 0x08, (short)0xf000, 4, 0x14, 0x34, 0x10, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 7, 0x18, 0x34, 0x20, 0xa },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217edda[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, -2, 0x0, 0x10, 0x12 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x0, 0x0, 0xa, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ee04[] = {
    { 0x0f, 0x0a, (short)0xf000, 2, 0xc, 0x0, 0x12, 0x10 },
    { 0x0c, 0xf4, 0x0, 3, 0x8, 0x8, 0x18, 0x18 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ee2e[] = {
    { 0x0d, 0x08, (short)0xf000, 13, 0x2c, 0x27, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x30, 0x27, 0x18, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ee58[] = {
    { 0x0d, 0x08, (short)0xf000, 13, 0x2c, 0x27, 0x10, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 7, 0x30, 0x27, 0x18, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ee82[] = {
    { 0x14, 0xc2, 0x0, 0, 0x4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0x0, 0, 0x0, 0x0, 0x20, 0x20 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217eeac[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x58, 0x20 },
    { 0x07, 0x00, (short)0xf000, 25, 0x50, 0x8, 0x8, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217eed6[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x1c, 0x8, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x13, 0xa, 0xa },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ef38[] = {
    { 0x0e, 0x09, (short)0xf000, 0, 0x2, 0x0, 0x3e, 0x14 },
    { 0x0d, 0x09, (short)0xf000, 1, 0x2, 0x14, 0x3e, 0xa },
    { 0x0e, 0x09, (short)0xf000, 2, 0x2, 0x20, 0x3e, 0x20 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ef70[] = {
    { 0x0f, 0x0a, (short)0xf000, 2, 0xc, 0x0, 0x12, 0x10 },
    { 0x0c, 0xf4, 0x0, 3, 0x8, 0x8, 0x18, 0x18 },
    { 0x0c, 0xf4, 0x0, 4, -24, 0x8, 0x18, 0x18 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217efa8[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x8, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0xd8, 0x8, 0x8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xe0, 0x8, 0x18, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217ef00[] = {
    { 0x0c, 0xf4, 0x0, 0, 0x28, 0x0, 0x18, 0x18 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x8, 0xa, 0x40, 0x10 },
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x48, 0x20 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static union {
    MenuParts parts[5];
    int align;
} s_parts_0217efe0 = { {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x40, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 0, 0x8, 0x6, 0x30, 0x10 },
    { 0x07, 0x00, (short)0xf000, 17, 0x8, 0x0, 0x30, 0x8 },
    { 0x11, 0x00, 0x0, 1, 0x0, 0x10, 0x0, 0x0 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
} };
static union {
    MenuParts parts[5];
    int align;
} s_parts_0217f028 = { {
    { 0x14, 0xc0, 0x0, -1, 0x0, 0xc, 0x68, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 0, 0x8, 0xc, 0x40, 0x18 },
    { 0x0c, 0xf0, 0x0, 1, 0x48, 0x0, 0x20, 0x20 },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x3e, 0x18, 0x10, 0xc },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
} };
static union {
    MenuParts parts[5];
    int align;
} s_parts_0217f070 = { {
    { 0x0d, 0x08, (short)0xf000, 0, 0x8, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x10, 0xa, 0x20, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x30, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x30, 0xa, 0x20, 0xa },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
} };
static union {
    MenuParts parts[7];
    int align;
} s_parts_0217f0b8 = { {
    { 0x0d, 0x08, (short)0xf000, 0, 0x8, 0x8, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x8, 0x1a, 0x18, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x8, 0x26, 0x18, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x8, 0x34, 0x30, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 5, 0x18, 0x1a, 0x20, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0x18, 0x26, 0x20, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
} };
static union {
    MenuParts parts[14];
    int align;
} s_parts_0217f11c = { {
    { 0x14, 0xc0, 0x0, -1, 0x0, 0x0, 0x70, 0x38 },
    { 0x0c, 0xf1, 0x0, 0, -4, 0x10, 0x20, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x3, 0x50, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0x27, 0x38, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x20, 0x10, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 4, 0x44, 0x10, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x20, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 6, 0x44, 0x1a, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 8, 0x30, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 9, 0x50, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 10, 0x30, 0x1a, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 11, 0x50, 0x1a, 0x18, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 12, 0x0, 0x3, 0x20, 0x10 },
    { 0xff, 0x00, 0x0, 0, 0x0, 0x0, 0x0, 0x0 },
} };

inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }
inline int BattleMenuPlayerControl::getPartyHP(int memberNum) { return statusData_[memberNum].hp; }
inline int BattleMenuPlayerControl::getHPColor(int memberNum)
{
    if (memberNum < 0) {
        return 0;
    }
    return statusData_[memberNum].color;
}
inline int BattleMenuPlayerControl::getCondition(int memberNum) { return statusData_[memberNum].condition; }
inline int BattleMenuPlayerControl::isConditionChange(int memberNum) { return statusData_[memberNum].conditionFlag; }

THUMB void drawBattleCommandIcons(int command0, int command1, int command2, int command3)
{
    drawBattleCommandIcon(command0, 0x40, 0x80, 1);
    drawBattleCommandIcon(command1, 0x88, 0x80, 1);
    drawBattleCommandIcon(command2, 0x40, 0xa0, 1);
    drawBattleCommandIcon(command3, 0x88, 0xa0, 1);
}

THUMB void drawBattleMemberHpPercent(int x, int y, int hp, status::HaveStatusInfo* info)
{
    int index = info->haveStatus_.playerIndex_;
    MenuStatusInfo::getPlayerSortIndex(index);
    int hpMax = info->getHpMax();
    int param[2];
    param[0] = index + 0x50000000;
    param[1] = hp * 100 / hpMax;
    if (param[1] <= 0 && hp > 0) {
        param[1] = 1;
    }
    if (!info->isNearDeath() && param[1] < 26) {
        param[1] = 26;
    }
    if (hp == 0) {
        param[1] = 0;
    }
    drawMenuPartsIndexAt(s_parts_0217efe0.parts, param, x, y, BattleDrawParts_getStatusColor(*info));
}

THUMB void drawBattleActiveMember(status::HaveStatusInfo* info, int hp, int flag)
{
    drawBattleMemberHpPercent(0, 0xa0, hp, info);
    drawBattleMemberFace(8, 0x72, info, flag);
}

THUMB void drawMonsterNamePlates(int group)
{
    int plateGroup;
    int count = BattleMonsterNamePlate::getSingleton().addCount_;
    if (count == 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        BattleMonsterNamePlate::Monster_DATA& data = BattleMonsterNamePlate::getSingleton().getMonsterData(i);
        int drawID = data.drawID;
        int y = data.height;
        plateGroup = data.group;
        int x = data.center - data.leng / 2;
        if (group == plateGroup || group == -1) {
            showNamePlate(i, x, y, drawID, 1);
            if (group == plateGroup) {
                drawMenuPartsAtDefault(s_parts_0217eb64, 0, x, y + 8);
            }
        } else {
            showNamePlate(i, x, y, drawID, 0);
        }
    }
}

THUMB void drawBattleCommandIcon(int command, int x, int y, int flag)
{
    int param[2] = { -1, 0 };
    switch (command) {
    case 0x01:
        param[0] = 6;
        param[1] = 0xf51e1;
        break;
    case 0x02:
        param[0] = 1;
        param[1] = 0xf51e2;
        break;
    case 0x04:
        param[0] = 9;
        param[1] = 0xf51e3;
        break;
    case 0x08:
        param[0] = 10;
        param[1] = 0xf51e4;
        break;
    case 0x10:
        param[0] = 6;
        param[1] = 0xf51e5;
        break;
    case 0x20:
        param[0] = 2;
        param[1] = 0xf51e6;
        break;
    case 0x100:
        param[0] = 2;
        param[1] = 0xf51e6;
        break;
    case 0x40:
        param[0] = 3;
        param[1] = 0xf51e7;
        break;
    case 0x80:
        param[0] = 7;
        param[1] = 0xf51e8;
        break;
    default:
        return;
    }
    if (flag == 0 && param[0] != -1) {
        drawMenuPartsIndexAt(s_parts_0217ef00, param, x, y, 0);
        drawMenuPartsAtDefault(s_parts_0217ec7c, 0, x, y);
    } else {
        drawMenuPartsIndexAt(s_parts_0217ef00, param, x, y, 0);
    }
}

THUMB void drawBattleHelpMessage(int x, int y, int message)
{
    drawMenuPartsIndexAt(s_parts_0217ebb8, &message, x, y, 0);
}

THUMB void drawBattlePageNumber(int x, int y, int max, int page, int flag)
{
    if (max != 0) {
        int digits = 0;
        int n = max + 1;
        if (n >= 10) {
            while (n / 10 != 0) {
                n /= 10;
                digits++;
            }
        }
        int param[5] = { 0, (int)s_str_0217eb5c, 0, 0xd, 0xc };
        param[0] = page + 1;
        param[2] = max + 1;
        drawMenuPartsIndexAt(s_parts_0217edda, param, x - (digits * 8 + 2), y - 8, 0);
        if (flag) {
            drawMenuPartsIndexAt(s_parts_0217ef70, param, x, y - 8, 0);
        } else {
            drawMenuPartsIndexAt(s_parts_0217ee04, param, x, y - 8, 0);
        }
    }
}

// not in the ROM (dead-stripped), keeps its table in .rodata
THUMB void unusedDrawBattlePageNumber(int index, int x, int y)
{
    int page[4] = { 0, (int)s_str_0217eb2c, 0, 0xd };
    page[0] = index;
    drawMenuPartsIndexAt(s_parts_0217ec44, page, x, y, 0);
    drawMenuPartsIndexAt(s_parts_0217ec60, 0, x, y, 0);
    drawMenuPartsIndexAt(s_parts_0217ecec, 0, x, y, 0);
}

THUMB void drawBattleItemEntry(int x, int y, int item, int flag)
{
    int param[3] = { 0, 0, (int)s_str_0217eb44 };
    param[0] = item + 0x40000000;
    param[1] = item;
    if (flag) {
        param[2] = 0xf521c;
    }
    drawMenuPartsIndexAt(s_parts_0217f028.parts, param, x, y, 0);
}

// not in the ROM (dead-stripped), keeps its tables and parts lists
THUMB void unusedDrawBattleNameKind(int index, int x, int y)
{
    int name[3] = { 0, (int)s_str_0217eb20, 0 };
    int kind[7] = { 2, 3, 4, 5, 6, 0, 1 };
    name[0] = index;
    drawMenuPartsIndexAt(s_parts_0217ec0c, name, x, y, kind[index]);
    drawMenuPartsIndexAt(s_parts_0217ed24, 0, x, y, 0);
    drawMenuPartsIndexAt(s_parts_0217edb0, 0, x, y, 0);
    drawMenuPartsIndexAt(s_parts_0217ee58, 0, x, y, 0);
    drawMenuPartsIndexAt(s_parts_0217efa8, 0, x, y, 0);
}

THUMB void drawBattleActionName(int x, int y, int action)
{
    int param = action + 0x70000000;
    drawMenuPartsIndexAt(s_parts_0217ed40, &param, x, y, 0);
}

THUMB void drawBattleMemberStatusPanel(status::HaveStatusInfo* info, int index)
{
    int playerIndex = info->haveStatus_.playerIndex_;
    int param[14];
    param[0] = info->getIconIndex();
    param[1] = playerIndex + 0x50000000;
    param[2] = 0xf51f6;
    param[3] = 0xf51f7;
    param[4] = (int)"\xff\xfe\xa7\x24";
    param[5] = 0xf51f8;
    param[6] = param[4];
    param[7] = info->haveStatus_.level_;
    param[8] = info->haveStatus_.getHp();
    param[9] = info->getHpMax();
    param[10] = info->haveStatus_.getMp();
    param[11] = info->getMpMax();
    param[12] = index + 1;
    param[13] = (int)":";
    param[2] = BattleMenuPlayerControl::getSingleton()->getCondition(index);
    int color = BattleMenuPlayerControl::getSingleton()->getHPColor(index);
    int x = (index % 2) * 120 + 12;
    int y = (index / 2) * 64 + 20;
    drawMenuPartsIndexAt(s_parts_0217f11c.parts, param, x, y, color);
    if (!BattleMenuPlayerControl::getSingleton()->isConditionChange(index)) {
        drawMenuPartsIndexAt(s_parts_0217ee2e, param, x, y, color);
    }
}

THUMB void drawBattleMemberSelectList(int* list, int count, int page)
{
    drawMenuPartsDefault(s_parts_0217eb9c, 0);
    int pageMax = (count - 1) / 4;
    int num = (count - 1) % 4 + 1;
    if (pageMax != page) {
        num = 4;
    }
    for (int i = 0; i < num; i++) {
        int x = i * 40 + 16;
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(list[page * 4 + i]);
        drawBattleMemberIcon(x, 0x70, info.getIconIndex());
        drawBattleMemberConditionMarks(&info, x, 0x70);
    }
    int param = 0xd;
    if (pageMax > 0) {
        drawMenuPartsIndexAt(s_parts_0217ebf0, &param, 0xc4, 0x80, 0);
    }
}

THUMB void drawBattleMemberConditionMarks(status::HaveStatusInfo* info, int x, int y)
{
    int param[3] = { (int)s_str_0217eb4c, (int)s_str_0217eb34, (int)s_str_0217eb54 };
    int sort = MenuStatusInfo::getPlayerSortIndex(info->haveStatus_.playerIndex_);
    if (info->isDeath()) {
        param[0] = 0xf5217;
    } else {
        if (info->getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU) || info->getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
            param[0] = 0xf5218;
        }
        if (MenuStatusInfo::isPlayerCondition(sort, (MenuStatusInfo::PLAYER_CONDITION)5)) {
            param[1] = 0xf5219;
        }
    }
    drawMenuPartsIndexAt(s_parts_0217eed6, param, x, y, BattleDrawParts_getStatusColor(*info));
}

THUMB void drawBattleCancelButton()
{
    int param = 5;
    drawMenuPartsDefault(s_parts_0217ed08, &param);
}

THUMB void drawBattleTopStatusWindow(status::HaveStatusInfo* info, int a, int b, int c, int index)
{
    resetMenuDrawOffset();
    int x = index * 64;
    drawMenuPartsAtDefault(s_parts_0217ed5c, 0, x, 0x78);
    int param[8] = { 0 };
    for (int i = 0; i < 8; i++) param[i] = 0;
    int color = BattleMenuPlayerControl::getSingleton()->getHPColor(index);
    param[0] = info->haveStatus_.playerIndex_ + 0x50000000;
    param[1] = 0xf51f4;
    param[2] = 0xf51f5;
    param[3] = 0xf51f6;
    param[4] = (int)":";
    param[5] = a;
    param[6] = b;
    param[7] = c;
    param[3] = BattleMenuPlayerControl::getSingleton()->getCondition(index);
    if (!BattleMenuPlayerControl::getSingleton()->isConditionChange(index)) {
        drawMenuPartsIndexAt(s_parts_0217ed86, param, x, 0x78, color);
    }
    drawMenuPartsIndexAt(s_parts_0217f0b8.parts, param, x, 0x78, color);
}

THUMB void drawBattleActionHistory(int index, int value, int message, int color)
{
    resetMenuDrawOffset();
    int x = index * 64;
    if (message != -1) {
        int param[3] = { 0, (int)s_str_0217eb24, 0 };
        param[2] = message;
        param[0] = value;
        drawMenuPartsIndexAt(s_parts_0217ef38, param, x, 0x10, color);
    } else if (value != -1) {
        drawMenuPartsIndexAt(s_parts_0217ecd0, &value, x, 0x10, color);
    }
}

THUMB void drawBattleMemberIconInSlot(int x, int y, int value, int type)
{
    switch (type) {
    case 0:
        drawMenuPartsAtDefault(s_parts_0217ecb4, &value, x, y);
        break;
    case 1:
        drawMenuPartsAtDefault(s_parts_0217ec28, &value, x, y);
        break;
    case 2:
        drawMenuPartsAtDefault(s_parts_0217ebd4, &value, x, y);
        break;
    case 3:
        drawMenuPartsAtDefault(s_parts_0217ec98, &value, x, y);
        break;
    }
}

THUMB void drawBattleMpCost(int mp, int useMp)
{
    drawMenuPartsAtDefault(s_parts_0217eeac, 0, 0x88, 0xa0);
    int param[4] = { 0xf51f8, 0, (int)s_str_0217eb3c, 0 };
    param[1] = useMp;
    param[3] = mp;
    drawMenuPartsIndexAt(s_parts_0217f070.parts, param, 0x88, 0xa0, 0);
}

THUMB void drawBattleMemberIcon(int x, int y, int icon)
{
    drawMenuPartsAtDefault(s_parts_0217ee82, &icon, x, y);
}

THUMB void drawBattleMemberFace(int x, int y, status::HaveStatusInfo* info, int flag)
{
    if (flag == 1) {
        int icon = info->getIconIndex();
        drawMenuPartsAtDefault(s_parts_0217eb80, &icon, x, y);
    }
}

THUMB int BattleDrawParts_getStatusColor(status::HaveStatusInfo& statusInfo)
{
    statusInfo.getHp();
    if (statusInfo.isDeath()) {
        return 2;
    }
    if (statusInfo.isNearDeath() != false) {
        return 1;
    }
    return 0;
}

THUMB void drawBattleRootMenu()
{
    drawBattleCommandIcons(1, 2, 4, 8);
}

THUMB void drawBattleActionMenu(int flag)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(&info, BattleMenuPlayerControl::getSingleton()->getPartyHP(chara), 1);
    int command0 = (flag & 0x10) ? 0x10 : 0;
    int command1 = (flag & 0x20) ? 0x20 : 0;
    if (flag & 0x100) {
        command1 = 0x100;
    }
    int command2 = (flag & 0x40) ? 0x40 : 0;
    int command3 = (flag & 0x80) ? 0x80 : 0;
    drawBattleCommandIcons(command0, command1, command2, command3);
    drawMonsterNamePlates(-1);
    drawBattleCancelButton();
}
