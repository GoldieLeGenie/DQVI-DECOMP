#pragma ipa file
#include "main/menu/MenuStatusDraw.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/DssUtils.hpp"

#define PARTS_END {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00}


// The initializers of the local arrays are namespace objects copied by struct assignment (same code as a local
// initializer, which mwcc also reads from .rodata). Each object is defined where the ROM has it in the .rodata order:
// the definition position (not the user) decides its slot, so some are defined before another function.
struct Int2 { int a[2]; };
struct Int3 { int a[3]; };
struct Int4 { int a[4]; };
struct Int5 { int a[5]; };
struct Int7 { int a[7]; };
struct Int8 { int a[8]; };
struct Int15 { int a[15]; };
struct Parts2 { MenuParts a[2]; };
namespace {
    extern const Int7 s_init_detailParam;
    extern const Int2 s_init_job;
    extern const Int15 s_init_statusParam;
    extern const Int3 s_init_pageParam;
    extern const Int5 s_init_partyList;
    extern const Int5 s_init_item;
    extern const Parts2 s_init_itemParts;
    extern const Int2 s_init_money;
    extern const Int8 s_init_member;
    extern const Parts2 s_init_mark;
    extern const Int3 s_init_level;
    extern const Int5 s_init_actionPage;
    extern const Int4 s_init_master;
    extern const Int3 s_init_star;
    extern const Int3 s_init_abilityParam;
    extern const Parts2 s_init_frameLine;
    extern const Int7 s_init_order;
    extern const Int8 s_init_hpMp;
}

static char s_statusColon1[4] = ":";
static char s_statusColon2[4] = ":";
static char s_levelColon[4] = ":";
static char s_memberColon[4] = ":";
static char s_masterStar[8] = "\xff\xfe\xa9\x24";
static char s_statusSlash1[8] = "\xff\xfe\xa7\x24";
static char s_jobStar[8] = "\xff\xfe\xa9\x24";
static char s_pageAt[8] = "\xff\xfe\xac\x24";
static char s_spellPageSlash[8] = "\xff\xfe\xa7\x24";
static char s_pageSlash[8] = "\xff\xfe\xa7\x24";
static char s_statusSlash2[8] = "\xff\xfe\xa7\x24";
static MenuParts s_coinParts[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x00, 0xaa, 0x40, 0x0c},
    PARTS_END,
};
static MenuParts s_statusAltParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xca, 0x08, 0x38, 0x0a},
    PARTS_END,
};
static MenuParts s_hpEmptyParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x30, 0x08},
    PARTS_END,
};
static MenuParts s_jobTitleParts[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0xa4, 0x8a, 0x50, 0x10},
    PARTS_END,
};
static MenuParts s_frameParts[] = {
    {0x01, 0x00, (short)0xf000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};
static MenuParts s_jobLevelParts[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0xa4, 0xa8, 0x50, 0x10},
    PARTS_END,
};
static MenuParts s_faceParts[] = {
    {0x0a, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};
static MenuParts s_conditionParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x20, 0x00, 0x0e, 0x0a},
    PARTS_END,
};
static MenuParts s_unusedParts1[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x08, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_spellParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x20, 0x0c, 0x80, 0x10},
    PARTS_END,
};
static MenuParts s_jobMasterMarkParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x12, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_jobNameParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x12, 0x50, 0x10},
    PARTS_END,
};
static MenuParts s_unusedParts2[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x14, 0x08, 0x60, 0x10},
    PARTS_END,
};
static MenuParts s_unusedParts3[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x68, 0x48, 0x10},
    PARTS_END,
};
static MenuParts s_goldParts[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x00, 0xaa, 0x40, 0x0c},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x0c},
    PARTS_END,
};
static MenuParts s_equipParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x6a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x60, 0x10},
    PARTS_END,
};
static MenuParts s_spellTitleParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x5a, 0xa8, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xd0, 0x5a, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_partySlotParts[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_iconParts[] = {
    {0x14, 0xc0, 0x0000, -1, 0x04, 0x10, 0x20, 0x18},
    {0x0c, 0xf1, 0x0000, 0, 0x00, 0x00, 0x20, 0x20},
    PARTS_END,
};
static MenuParts s_detailJobParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x3a, 0x38, 0x50, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x42, 0x44, 0x50, 0x10},
    PARTS_END,
};
static MenuParts s_spellNoneParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x5a, 0x68, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x80, 0x5a, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_hpParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x06, 0x30, 0x08},
    {0x07, 0x00, (short)0xf000, 17, 0x08, 0x00, 0x30, 0x08},
    {0x11, 0x00, 0x0000, 1, 0x00, 0x10, 0x00, 0x00},
    PARTS_END,
};
static MenuParts s_expParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x6a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xc0, 0x6a, 0x38, 0x10},
    PARTS_END,
};
static MenuParts s_statusParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xd0, 0x08, 0x10, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0xdc, 0x08, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0xdc, 0x08, 0x18, 0x0a},
    PARTS_END,
};
static MenuParts s_spellPageParts[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0xdc, 0x5a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_jobStarParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x60, 0x12, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};
static MenuParts s_abilityParts[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x08, 0x30, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0xd8, 0x08, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xe0, 0x08, 0x18, 0x10},
    PARTS_END,
};
static union { MenuParts a[5]; int align; } s_jobMasterPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0xb8, 0xa8, 0x50, 0x10},
    {0x0d, 0x09, (short)0xf000, 1, 0xa4, 0xa8, 0x50, 0x10},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 3, 0x00, 0x00, 0x08, 0x10},
    PARTS_END,
}};
#define s_jobMasterParts (s_jobMasterPartsU.a)
static union { MenuParts a[5]; int align; } s_partyListPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x30, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x00, 0x0c, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0b, (short)0xf000, 3, 0x03, 0x00, 0x10, 0x10},
    PARTS_END,
}};
#define s_partyListParts (s_partyListPartsU.a)
static union { MenuParts a[6]; int align; } s_actionPagePartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x58, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x64, 0x0a, 0x10, 0x10},
    {0x0f, 0x08, (short)0xf000, 2, 0x70, 0x0a, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 3, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0b, (short)0xf000, 4, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
}};
#define s_actionPageParts (s_actionPagePartsU.a)
static union { MenuParts a[7]; int align; } s_memberAltPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x20, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0x10, 0x20, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 3, 0x08, 0x2e, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 4, 0x10, 0x2e, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 5, 0x08, 0x3c, 0x30, 0x0a},
    PARTS_END,
}};
#define s_memberAltParts (s_memberAltPartsU.a)
static union { MenuParts a[8]; int align; } s_statusDetailPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x50, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x58, 0x08, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x68, 0x08, 0x28, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x3a, 0x20, 0x58, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x42, 0x2c, 0x28, 0x10},
    {0x0d, 0x0b, (short)0xf000, 5, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 6, 0x68, 0x2c, 0x10, 0x10},
    PARTS_END,
}};
#define s_statusDetailParts (s_statusDetailPartsU.a)
static union { MenuParts a[9]; int align; } s_detailHpMpPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x3a, 0x41, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x4a, 0x41, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x6a, 0x41, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0x3a, 0x4e, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 5, 0x4a, 0x4e, 0x20, 0x10},
    {0x0d, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 7, 0x6a, 0x4e, 0x20, 0x10},
    PARTS_END,
}};
#define s_detailHpMpParts (s_detailHpMpPartsU.a)
static union { MenuParts a[9]; int align; } s_memberPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x20, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0x10, 0x20, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 3, 0x08, 0x2e, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 4, 0x10, 0x2e, 0x28, 0x0a},
    {0x0d, 0x08, (short)0xf000, 5, 0x08, 0x3c, 0x10, 0x0a},
    {0x0d, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 7, 0x10, 0x3c, 0x28, 0x0a},
    PARTS_END,
}};
#define s_memberParts (s_memberPartsU.a)
static union { MenuParts a[16]; int align; } s_statusBigPartsU = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x98, 0x08, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf000, 1, 0x9c, 0x20, 0x18, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 2, 0xb4, 0x20, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 3, 0xd4, 0x20, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 4, 0xd4, 0x20, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 5, 0x9c, 0x2e, 0x18, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 6, 0xb4, 0x2e, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 7, 0xd4, 0x2e, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 8, 0xd4, 0x2e, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 9, 0x9c, 0x42, 0x38, 0x0a},
    {0x0d, 0x08, (short)0xf000, 10, 0xd4, 0x42, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 11, 0xd4, 0x42, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 12, 0x9c, 0x50, 0x38, 0x0a},
    {0x0d, 0x08, (short)0xf000, 13, 0xd4, 0x50, 0x08, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 14, 0xd4, 0x50, 0x20, 0x0a},
    PARTS_END,
}};
#define s_statusBigParts (s_statusBigPartsU.a)

#pragma thumb on

void drawMenuFrame(int x, int y, int w, int h, int lineY, int lineY2)
{
    s_frameParts[0].x_ = x;
    s_frameParts[0].y_ = y;
    s_frameParts[0].w_ = w;
    s_frameParts[0].h_ = h;
    drawMenuPartsDefault(s_frameParts, NULL);
    if (lineY > 0) {
        drawMenuFrameLine(x, lineY, w);
    }
    if (lineY2 > 0) {
        drawMenuFrameLine(x, lineY2, w);
    }
}

namespace {
    extern const Int7 s_init_detailParam = {{ -1 }};
}
void drawMenuFrameLine(int x, int y, int w)
{
    MenuParts parts[2];
    *(Parts2*)parts = s_init_frameLine;
    parts[0].x_ = x;
    parts[0].y_ = y;
    parts[0].w_ = w;
    drawMenuPartsDefault(parts, NULL);
}

void drawPartyStatusWindows()
{
    unsigned int mode = menu::MenuStatusInfo::getMode();
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::BATTLE_MODE);
    int count = menu::MenuStatusInfo::getPartyCount(menu::MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        drawPartyMemberWindow(i, i);
        drawMenuFrame(i * 0x40, 0, 0x40, 0x50, 0x18, -1);
    }
    menu::MenuStatusInfo::setMode((menu::MenuStatusInfo::ACCESS_MODE)mode);
}

int getActorConditionColor(int actor)
{
    int color = 0;
    if (menu::MenuStatusInfo::isPlayerCondition(actor, menu::MenuStatusInfo::CONDITION_DEATH) == true) {
        color = 2;
    } else if (menu::MenuStatusInfo::isPlayerCondition(actor, menu::MenuStatusInfo::CONDITION_NEARDEATH) == true) {
        color = 1;
    }
    return color;
}

namespace {
    extern const Int2 s_init_job = {{ -1 }};
}
void drawMoneyWindow(int x, int y, int type)
{
    MenuParts* parts = s_goldParts;
    int param[2];
    *(Int2*)param = s_init_money;
    param[0] = menu::MenuStatusInfo::getGold();
    if (type == 1) {
        param[0] = menu::MenuStatusInfo::getCoin();
        param[1] = 0;
        parts = s_coinParts;
    }
    if (type == 2) {
        param[0] = menu::MenuStatusInfo::getMedal();
        param[1] = 0;
        parts = s_coinParts;
    }
    if (x == -1 && y == -1) {
        parts[0].x_ = 0xb6;
        if (type != 1) {
            parts[0].w_ = 0x38;
        }
        resetMenuDrawOffset();
        drawMenuPartsColorIndex(parts, param, 0);
        drawMenuFrame(0xb0, 0xa0, 0x50, 0x20, -1, -1);
    } else {
        parts[0].x_ = x + 6;
        if (type != 1) {
            parts[0].w_ = 0x38;
        }
        drawMenuPartsColorIndex(parts, param, 0);
        drawMenuFrame(x, y, 0x50, 0x20, -1, -1);
    }
}

namespace {
    extern const Int15 s_init_statusParam = {{ 0, 0xf51f4, 0, (int)s_statusSlash1, 0, 0xf51f5, 0, (int)s_statusSlash2, 0, 0xf51f9, (int)s_statusColon1, 0, 0xf51fa, (int)s_statusColon2, 0 }};
}
namespace {
    extern const Int3 s_init_pageParam = {{ 0, (int)s_spellPageSlash, 0 }};
}
void drawCharaStatusWindow(int activeChara, int y, int mode)
{
    MenuParts* parts = s_statusParts;
    int x = 0;
    int frameX = 0x90;
    int frameY = y;
    int lineY = y + 0x18;
    if (mode == 1) {
        resetMenuDrawOffset();
        x -= 0x90;
        y += 0x58;
        frameX = 0;
        frameY = 0x58;
        lineY = 0x70;
    }
    int param[15];
    *(Int15*)param = s_init_statusParam;
    param[0] = menu::MenuStatusInfo::getPlayerIndex(activeChara) + 0x50000000;
    param[2] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWHP, 0);
    param[4] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::MAXHP, 0);
    param[6] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWMP, 0);
    param[8] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::MAXMP, 0);
    param[11] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::ATTACK, 0);
    param[14] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::DEFENCE, 0);
    int level[3];
    *(Int3*)level = s_init_level;
    level[2] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::LEVEL, 0);
    int condition = menu::MenuDataCommon::getPlayerCondition(activeChara);
    if (condition != 0) {
        level[0] = condition;
        parts = s_statusAltParts;
    }
    int color = getActorConditionColor(activeChara);
    drawMenuPartsIndexAt(s_statusBigParts, param, x, y, color);
    drawMenuPartsIndexAt(parts, level, x, y, color);
    drawMenuFrame(frameX, frameY, 0x70, 0x68, lineY, -1);
}

namespace {
    extern const Int5 s_init_partyList = {{ -1 }};
}
void drawPartyListWindow(char* list, int activeChara, int page)
{
    int param[5];
    *(Int5*)param = s_init_partyList;
    for (int i = 0; i < 5; i++) {
        param[i] = -1;
    }
    param[1] = (int)":\0\0";
    for (int i = 0; i < 4; i++) {
        param[0] = i + 1;
        drawMenuPartsIndexAt(s_partySlotParts, param, (i % 2) * 0x40 + 8, (i / 2) * 0x20 + 0x28, 0);
    }
    for (int i = 0; list[i] != -1 && i < 4; i++) {
        param[0] = menu::MenuStatusInfo::getPlayerIndex(list[i]) + 0x50000000;
        param[1] = 0xf51f6;
        param[2] = (int)":\0\0";
        param[3] = menu::MenuDataCommon::getStatus(list[i], menu::MenuDataCommon::LEVEL, 0);
        drawMenuPartsIndexAt(s_partyListParts, param, (i % 2) * 0x40 + 0x18, (i / 2) * 0x20 + 0x28,
                             getActorConditionColor(list[i]));
    }
    drawMenuFrame(0, 0x20, 0x90, 0x48, -1, -1);
    if (activeChara != -1) {
        drawActionPageWindow(activeChara, 0, 0, page);
    }
}

namespace {
    extern const Int5 s_init_item = {{ -1 }};
}
void drawActionPageWindow(int activeChara, int x, int y, int page)
{
    int param[5];
    *(Int5*)param = s_init_actionPage;
    param[2] = page + 1;
    param[4] = (menu::MenuStatusInfo::getPlayerActionCount(activeChara, menu::MenuStatusInfo::USE_BATTLE) - 1) / 0x18 + 1;
    drawMenuPartsIndexAt(s_actionPageParts, param, x, y, 0);
    drawMenuFrame(x, y, 0x90, 0x20, -1, -1);
}

void drawCharaIconWithCondition(int activeChara, int x, int y)
{
    int color = 0;
    int param = 0;
    switch (activeChara) {
    case -1:
        param = 0x13;
        break;
    case -2:
        param = 0x12;
        break;
    case -3:
        param = 0x14;
        break;
    default:
        param = menu::MenuStatusInfo::getPlayerIconIndex(activeChara);
        color = getActorConditionColor(activeChara);
        break;
    }
    drawMenuPartsAtDefault(s_iconParts, &param, x, y);
    if (activeChara > -1) {
        if (menu::MenuStatusInfo::isPlayerCondition(activeChara, menu::MenuStatusInfo::CONDITION_ITEM_SPELL) == true) {
            param = 0xf5219;
            drawMenuPartsIndexAt(s_conditionParts, &param, x - 6, y + 0x14, color);
        }
        if (color == 2) {
            param = 0xf5217;
            y += 8;
            drawMenuPartsIndexAt(s_conditionParts, &param, x - 6, y, color);
            return;
        }
        if (menu::MenuStatusInfo::isPlayerCondition(activeChara, menu::MenuStatusInfo::CONDITION_POISON) == true ||
            menu::MenuStatusInfo::isPlayerCondition(activeChara, menu::MenuStatusInfo::CONDITION_VENOM) == true) {
            param = 0xf5218;
            y += 8;
            drawMenuPartsIndexAt(s_conditionParts, &param, x - 6, y, color);
        }
    }
}

namespace {
    extern const Parts2 s_init_itemParts = {{ {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x68, 0x10}, PARTS_END }};
}
namespace {
    extern const Int2 s_init_money = {{ 0, 0xf5251 }};
}
namespace {
    extern const Int8 s_init_member = {{ 0, 0xf51f4, 0, 0xf51f5, 0, 0xf51f6, (int)s_memberColon, 0 }};
}
void drawCharaDetailWindow(int activeChara, int flag)
{
    int param[7];
    *(Int7*)param = s_init_detailParam;
    for (int i = 0; i < 7; i++) {
        param[i] = -1;
    }
    int job[2];
    *(Int2*)job = s_init_job;
    for (int i = 0; i < 2; i++) {
        job[i] = -1;
    }
    int hpMp[8];
    *(Int8*)hpMp = s_init_hpMp;
    for (int i = 0; i < 8; i++) {
        hpMp[i] = -1;
    }
    int drawJob;
    int icon;
    param[1] = (int)"\xff\xfe\xac\x24\0\0\0";
    icon = drawJob = 0;
    param[2] = 0xf5303;
    param[4] = 0xf52f8;
    param[5] = (int)":\0\0";
    hpMp[0] = 0xf52fa;
    hpMp[6] = hpMp[2] = (int)"\xff\xfe\xa7\x24\0\0\0";
    hpMp[4] = 0xf52fb;
    int y = 0;
    icon = menu::MenuStatusInfo::getPlayerIconIndex(activeChara);
    param[0] = menu::MenuStatusInfo::getPlayerIndex(activeChara) + 0x50000000;
    param[3] = menu::MenuDataCommon::getCareerParam(activeChara);
    param[6] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::LEVEL, drawJob);
    if (flag == 0) {
        param[2] = 0xf5246;
    }
    hpMp[1] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWHP, 0);
    hpMp[3] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::MAXHP, 0);
    hpMp[5] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWMP, 0);
    hpMp[7] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::MAXMP, 0);
    int color = getActorConditionColor(activeChara);
    int jobId = menu::MenuStatusInfo::getPlayerJob(activeChara);
    if (jobId != 0) {
        job[0] = menu::MenuDataCommon::getPlayerJobParam(menu::MenuStatusInfo::getPlayerIndex(activeChara), (DQ6_PLAYER_JOB)jobId);
        job[1] = menu::MenuDataCommon::getPlayerJobLevelParam(menu::MenuStatusInfo::getPlayerIndex(activeChara), (DQ6_PLAYER_JOB)jobId,
                               menu::MenuStatusInfo::getPlayerJobLevel(activeChara));
        y = 0x10;
        drawJob = 1;
    }
    drawMenuPartsColorIndex(s_statusDetailParts, param, color);
    drawMenuPartsIndexAt(s_detailHpMpParts, hpMp, 0, y, color);
    drawMenuPartsAtDefault(s_faceParts, &icon, 6, 0x28);
    if (drawJob == 1) {
        drawMenuPartsColorIndex(s_detailJobParts, job, color);
    }
    drawMenuFrame(0, 0, 0x98, 0x70, 0x18, -1);
}

namespace {
    extern const Parts2 s_init_mark = {{ {0x0d, 0x08, (short)0xf000, 0, 0x00, 0x00, 0x08, 0x10}, PARTS_END }};
}
namespace {
    extern const Int3 s_init_level = {{ 0xf51f6, (int)s_levelColon, 0 }};
}
void drawCharaAbilityWindow(int activeChara)
{
    int order[7];
    *(Int7*)order = s_init_order;
    int param[3];
    *(Int3*)param = s_init_abilityParam;
    for (int i = 0; i < 3; i++) {
        param[i] = -1;
    }
    int color = getActorConditionColor(activeChara);
    for (int i = 0; i < 7; i++) {
        param[0] = menu::MenuDataCommon::getAbilityKind((menu::MenuDataCommon::STATUS_INDEX)order[i]);
        param[1] = (int)":\0\0";
        param[2] = menu::MenuDataCommon::getStatus(activeChara, (menu::MenuDataCommon::STATUS_INDEX)order[i], 0);
        drawMenuPartsIndexAt(s_abilityParts, param, 0, i * 0xe, color);
    }
    drawMenuFrame(0x98, 0, 0x68, 0x70, -1, -1);
}

namespace {
    extern const Int5 s_init_actionPage = {{ 0xf51fb, (int)s_pageAt, 0, (int)s_pageSlash, 0 }};
}
namespace {
    extern const Int4 s_init_master = {{ 0xf5473, 0xf5469, (int)s_masterStar, 0 }};
}
void drawCharaEquipWindow(int activeChara, int mode)
{
    resetMenuDrawOffset();
    int item[5];
    *(Int5*)item = s_init_item;
    for (int i = 0; i < 5; i++) {
        item[i] = -1;
    }
    int color = getActorConditionColor(activeChara);
    for (int i = 0; i < 5; i++) {
        int id = menu::MenuStatusInfo::getPlayerEquipItemID(activeChara, (ItemType)i);
        if (id != 0) {
            item[i] = id;
        }
    }
    int param[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        param[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (item[i] != -1) {
            param[0] = 0xf521c;
            param[1] = item[i] + 0x40000000;
            int x = 0;
            if (mode == 1) {
                x = 0x68;
            }
            drawMenuPartsIndexAt(s_equipParts, param, x, i * 0x10, color);
        }
    }
    if (mode == 1) {
        drawMenuFrame(0x68, 0x60, 0x98, 0x60, -1, -1);
        return;
    }
    drawMenuFrame(0, 0x60, 0x98, 0x60, -1, -1);
    param[0] = 0xf5304;
    param[1] = (int)":\0\0";
    param[2] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::EXP, 0);
    drawMenuPartsColorIndex(s_expParts, param, color);
    drawMenuFrame(0x98, 0x60, 0x68, 0x20, -1, -1);
    param[0] = 0xf5467;
    drawMenuPartsColorIndex(s_jobTitleParts, param, color);
    int level = menu::MenuStatusInfo::getPlayerJobLevel(activeChara);
    if (menu::MenuStatusInfo::getPlayerJob(activeChara) == 0) {
        level = 0;
    }
    if (level == 8) {
        int master[4];
        *(Int4*)master = s_init_master;
        master[3] = level;
        drawMenuPartsColorIndex(s_jobMasterParts, master, color);
    } else {
        param[0] = level + 0xf5468;
        drawMenuPartsColorIndex(s_jobLevelParts, param, color);
    }
    drawMenuFrame(0x98, 0x80, 0x68, 0x40, 0x98, -1);
}

void drawCharaSpellWindow(int activeChara, int page, int type)
{
    resetMenuDrawOffset();
    int color = getActorConditionColor(activeChara);
    int count;
    if (type == 1) {
        count = menu::MenuStatusInfo::getPlayerActionCount(activeChara, menu::MenuStatusInfo::USE_TOWN);
    } else {
        count = menu::MenuStatusInfo::getPlayerActionCount(activeChara, menu::MenuStatusInfo::USE_BATTLE);
    }
    int i;
    int index = page * 0x18;
    int x;
    int num = dss::clamp<int>(count - index, 0, 0x18);
    i = 0;
    while (i < num) {
        x = (i % 2) << 7;
        int y = (i / 2) * 0xe;
        int id;
        if (type == 1) {
            id = menu::MenuStatusInfo::getPlayerActionID(activeChara, index, menu::MenuStatusInfo::USE_TOWN);
        } else {
            id = menu::MenuStatusInfo::getPlayerActionID(activeChara, index, menu::MenuStatusInfo::USE_BATTLE);
        }
        int param = id + 0x70000000;
        drawMenuPartsIndexAt(s_spellParts, &param, x, y, color);
        i++;
        index++;
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1, -1);
}

namespace {
    extern const Int3 s_init_star = {{ 0xf5469, (int)s_jobStar, 0 }};
}
void drawCharaJobWindow(int activeChara)
{
    resetMenuDrawOffset();
    int name = 0;
    int color = getActorConditionColor(activeChara);
    int star[3];
    *(Int3*)star = s_init_star;
    int x;
    int y;
    for (int job = 1; job < 0x13; job++) {
        x = ((job - 1) % 2) * 0x78;
        y = ((job - 1) / 2) * 0x12;
        if (menu::MenuStatusInfo::isEnableSelectJob(activeChara, (DQ6_PLAYER_JOB)job) == 1) {
            name = menu::MenuDataCommon::getPlayerJobParam(menu::MenuStatusInfo::getPlayerIndex(activeChara), (DQ6_PLAYER_JOB)job);
            int level = menu::MenuStatusInfo::getPlayerJobLevel(activeChara, job);
            drawMenuPartsIndexAt(s_jobNameParts, &name, x, y, color);
            if (level > 0) {
                star[2] = level;
                drawMenuPartsIndexAt(s_jobStarParts, star, x, y, color);
                if (level == 8) {
                    int master = 0xf5473;
                    drawMenuPartsIndexAt(s_jobMasterMarkParts, &master, x, y, color);
                }
            }
        } else if (job > 8) {
            name = 0xf59c3;
            drawMenuPartsIndexAt(s_jobNameParts, &name, x, y, color);
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1, -1);
}

namespace {
    extern const Int3 s_init_abilityParam = {{ -1 }};
}
void drawCharaSpellPageWindow(int activeChara, int page, int type)
{
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    param[1] = (int)"\xff\xfe\xac\x24\0\0\0";
    if (type == 0) {
        param[0] = 0xf530b;
        drawMenuPartsColorIndex(s_spellNoneParts, param, 0);
        drawMenuFrame(0, 0x50, 0x98, 0x20, -1, -1);
        return;
    }
    int count;
    if (type == 1) {
        param[0] = 0xf530c;
        count = menu::MenuStatusInfo::getPlayerActionCount(activeChara, menu::MenuStatusInfo::USE_TOWN);
    } else {
        param[0] = 0xf530d;
        count = menu::MenuStatusInfo::getPlayerActionCount(activeChara, menu::MenuStatusInfo::USE_BATTLE);
    }
    drawMenuPartsColorIndex(s_spellTitleParts, param, 0);
    int pageParam[3];
    *(Int3*)pageParam = s_init_pageParam;
    pageParam[0] = page + 1;
    pageParam[2] = (count - 1) / 0x18 + 1;
    drawMenuPartsColorIndex(s_spellPageParts, pageParam, 0);
    drawMenuFrame(0, 0x50, 0x100, 0x20, -1, -1);
}

void drawCharaHpMp(int activeChara, int x, int y)
{
    char text[0x200];
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    MenuParts* parts;
    int color = 0;
    if (activeChara <= -1 || activeChara == menu::MenuStatusInfo::getPartyCount(menu::MenuStatusInfo::COUNT_ALL)) {
        param[0] = 0x5000001f;
        if (activeChara == -2) {
            TextAPI::extractText(text, sizeof(text), 0x50000000, 0x212);
            param[0] = (int)text;
        }
        parts = s_hpEmptyParts;
    } else {
        int hp = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWHP, 0);
        int hpMax = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::MAXHP, 0);
        param[0] = menu::MenuStatusInfo::getPlayerIndex(activeChara) + 0x50000000;
        param[1] = hp * 100 / hpMax;
        if (param[1] <= 0 && hp > 0) {
            param[1] = 1;
        }
        if (param[1] != 0 &&
            menu::MenuStatusInfo::isPlayerCondition(activeChara, menu::MenuStatusInfo::CONDITION_NEARDEATH) == false &&
            param[1] < 0x1a) {
            param[1] = 0x1a;
        }
        parts = s_hpParts;
        color = getActorConditionColor(activeChara);
    }
    drawMenuFrame(x, y, 0x40, 0x20, -1, -1);
    drawMenuPartsIndexAt(parts, param, x, y, color);
}

namespace {
    extern const Parts2 s_init_frameLine = {{ {0x16, 0x00, (short)0xf000, 0, 0x00, 0x00, 0x00, 0x00}, PARTS_END }};
}
namespace {
    extern const Int7 s_init_order = {{ 2, 3, 4, 5, 6, 0, 1 }};
}
void drawCharaItemWindow(int activeChara, int type)
{
    resetMenuDrawOffset();
    MenuParts parts[2];
    *(Parts2*)parts = s_init_itemParts;
    MenuParts mark[2];
    *(Parts2*)mark = s_init_mark;
    int count;
    if (type == 1) {
        count = menu::MenuStatusInfo::getFukuroItemCount();
        if (count > 12) {
            count = 12;
        }
    } else {
        count = menu::MenuStatusInfo::getPlayerItemCount(activeChara);
    }
    for (int i = 0; i < count; i++) {
        int param = 0;
        int x = (i % 2) * 0x70 + 0xc;
        int y = (i / 2) * 0x10 + 0x58;
        if (type == 1) {
            param = menu::MenuStatusInfo::getFukuroItemID(i, 0) + 0x40000000;
        } else {
            if (menu::MenuStatusInfo::isPlayerEquipItemIndex(activeChara, i) == true) {
                int equip = 0xf521c;
                drawMenuPartsIndexAt(mark, &equip, x, y, 0);
            }
            param = menu::MenuStatusInfo::getPlayerItemID(activeChara, i) + 0x40000000;
        }
        drawMenuPartsIndexAt(parts, &param, x, y, 0);
    }
    drawMenuFrame(0, 0x50, 0x100, 0x70, -1, -1);
}

namespace {
    extern const Int8 s_init_hpMp = {{ -1 }};
}
void drawPartyMemberWindow(int activeChara, int pos)
{
    // these tables are not drawn anywhere but stay in .data
    MenuParts* unused1 = s_unusedParts1;
    MenuParts* unused2 = s_unusedParts2;
    MenuParts* unused3 = s_unusedParts3;
    resetMenuDrawOffset();
    int param[8];
    *(Int8*)param = s_init_member;
    MenuParts* parts = s_memberParts;
    param[0] = menu::MenuStatusInfo::getPlayerIndex(activeChara) + 0x50000000;
    param[2] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWHP, 0);
    param[4] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::NOWMP, 0);
    param[7] = menu::MenuDataCommon::getStatus(activeChara, menu::MenuDataCommon::LEVEL, 0);
    int condition = menu::MenuDataCommon::getPlayerCondition(activeChara);
    if (condition != 0) {
        parts = s_memberAltParts;
        param[5] = condition;
    }
    drawMenuPartsIndexAt(parts, param, pos << 6, 0, getActorConditionColor(activeChara));
}

