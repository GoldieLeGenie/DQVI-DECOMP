#pragma ipa file
#include "ov019/townmenu/TownMenuDrawParts.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov019/townmenu/town_status/TownMenu_STATUS.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/menu/MenuTemplate.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

using menu::MenuDataCommon;
using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

extern int g_trialMode;                       // 1: trial version (the last command is hidden)

#define PARTS_END {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00}

// Data layout (mwcc sorts every object of the file by size, see the agent notes): the tables are defined between
// the functions (non-static with an extern declaration when a function uses them first), the ":" and "@\x81\\"
// initializer strings are named arrays, tables of 0x40 bytes or more are unions with an int (4-aligned in the ROM).

extern MenuParts s_parts_021800ac[];
extern MenuParts s_parts_021800e4[];
extern MenuParts s_parts_02180100[];
extern MenuParts s_parts_0218018c[];
extern MenuParts s_parts_021801fc[];
extern MenuParts s_parts_02180218[];
extern MenuParts s_parts_02180234[];
extern MenuParts s_parts_021802a4[];
extern MenuParts s_parts_021802dc[];
extern MenuParts s_parts_021802f8[];
extern MenuParts s_parts_021803bc[];
extern MenuParts s_parts_0218042c[];
extern MenuParts s_parts_02180448[];
extern MenuParts s_parts_02180464[];
extern MenuParts s_parts_02180480[];
extern MenuParts s_parts_0218049c[];
extern MenuParts s_parts_021804c6[];
extern MenuParts s_parts_021804f0[];
extern MenuParts s_parts_02180598[];
extern MenuParts s_parts_02180694[];
extern MenuParts s_parts_021806e8[];
extern MenuParts s_parts_0218082a[];
union U_s_parts_02180864 { MenuParts parts[5]; int align; };
extern U_s_parts_02180864 s_parts_02180864;
union U_s_parts_021809cc { MenuParts parts[6]; int align; };
extern U_s_parts_021809cc s_parts_021809cc;
union U_s_parts_02180b80 { MenuParts parts[12]; int align; };
extern U_s_parts_02180b80 s_parts_02180b80;
extern char s_str_02180018[];
extern char s_str_0218001c[];
extern char s_str_02180024[];
extern char s_str_02180028[];

static MenuParts s_parts_0218011c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x68, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021803a0[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x00, 0xe8, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021803d8[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x08, 0x00, 0x38, 0x18},
    PARTS_END,
};

static MenuParts s_parts_0218051a[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x04, 0x08, 0x40, 0x18},
    {0x0c, 0xf0, 0x0000, 1, 0x48, 0x00, 0x20, 0x20},
    PARTS_END,
};

void drawRootMenuTitleButtons(int title, int sub)
{
    int param[2] = {-1, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = -1;
    }
    if (title == -1) {
        for (int i = 0; i < 6; i++) {
            param[0] = getRootMenuKind(i);
            param[1] = getRootMenuName(i);
            int x = (i % 2) * 0x48;
            int y = (i / 2) * 0x20 + 0x60;
            drawMenuPartsIndexAt(s_parts_021804c6, param, x + 0x44, y, 0);
            drawMenuFrame(x + 0x40, y, 0x48, 0x20, -1, -1);
        }
        return;
    }
    param[0] = getRootMenuKind(title);
    param[1] = getRootMenuName(title);
    int x = 0x44;
    int frameX = 0x40;
    if (sub != -1) {
        x = sub + 4;
        frameX = 0;
    }
    drawMenuPartsIndexAt(s_parts_021804c6, param, x, 0xa0, 0);
    drawMenuFrame(frameX, 0xa0, 0x48, 0x20, -1, -1);
    if (sub == -1) {
        drawTownCommandCursor(0x40, 0xb0);
    }
}

static MenuParts s_parts_02180154[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x50, 0x18, 0x18, 0x08},
    PARTS_END,
};

static char s_str_0218003c[] = "@\x81\\";

static MenuParts s_parts_02180544[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x8e, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x38, 0x8e, 0x20, 0x10},
    PARTS_END,
};

void drawItemListWindow(int target, int messageOpen, int mode)
{
    int param[2] = {0, 0};
    int itemCount;
    int y;
    int x;
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int chara = playerControl->activeChara_;
    int page = playerControl->activeItemPage_;
    int fukuro = 0;
    int count;
    if (target == 1) {
        chara = playerControl->targetChara_;
        page = playerControl->targetItemPage_;
    }
    if ((target == 1 && playerControl->targetFukuro_ != 0) || (target == 0 && playerControl->activeFukuro_ != 0)) {
        fukuro = 1;
        count = MenuStatusInfo::getFukuroItemCountInPage(page);
    } else {
        count = dss::clamp<int>(MenuStatusInfo::getPlayerItemCount(chara) - page * 6, 0, 6);
    }
    for (int i = 0; i < count; i++) {
        x = (i % 2 + 1) * 16 + (i % 2) * 0x68;
        y = (i / 2) * 8 + (i / 2) * 0x18;
        drawMenuPartsIndexAt(s_parts_021803bc, 0, x + 4, y + 4, 0);
        int itemID;
        if (fukuro == 1) {
            itemID = MenuStatusInfo::getFukuroItemID(i, page);
            itemCount = MenuStatusInfo::getFukuroItemCount(MenuStatusInfo::getFukuroItemIndexToAll(i, page));
            if (itemCount > 1) {
                drawMenuPartsIndexAt(s_parts_02180464, &itemCount, x + 4, y + 4, 0);
            }
        } else {
            itemID = MenuStatusInfo::getPlayerItemID(chara, page * 6 + i);
            if (MenuStatusInfo::isPlayerEquipItemIndex(chara, page * 6 + i) == true) {
                drawItemEquippedMark(i);
            }
        }
        param[0] = itemID + 0x40000000;
        param[1] = itemID;
        drawMenuPartsIndexAt(s_parts_021804f0, param, x + 4, y + 4, 0);
    }
    if (fukuro == 0 && messageOpen == 0 && target == 1 && count < 6) {
        int x = (count % 2 + 1) * 16 + (count % 2) * 0x68;
        int y = (count / 2) * 8 + (count / 2) * 0x18;
        drawMenuPartsIndexAt(s_parts_021803bc, 0, x + 4, y + 4, 0);
    }
    int lineY = 0x70;
    if (mode != 0) {
        lineY = 0x68;
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, lineY, -1);
}

static MenuParts s_parts_02180170[] = {
    {0x19, 0x08, (short)0xf000, 0, 0x08, 0x78, 0xbe, 0x1c},
    PARTS_END,
};

static MenuParts s_parts_0218056e[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x04, 0x08, 0x48, 0x18},
    {0x0c, 0xf0, 0x0000, 1, 0x48, 0x00, 0x20, 0x20},
    PARTS_END,
};

void drawItemNameAt(int itemID, int x, int y)
{
    int param[2];
    if (itemID != -1) {
        param[0] = itemID + 0x40000000;
        param[1] = itemID;
        drawMenuPartsIndexAt(s_parts_0218051a, param, x, y, 0);
    }
    drawMenuPartsIndexAt(s_parts_02180448, 0, x, y, 0);
}

void drawItemHelpMessage(int itemID, int isAction, int target)
{
    int param = 0;
    if (isAction == 1) {
        param = status::UseAction::getMenuMessage(itemID) + 0x30000000;
    } else if (itemID == 0xf3) {
        param = 0xf52f1;
    } else {
        param = status::UseItem::getMenuMessage(itemID) + 0x20000000;
    }
    if (target == 1) {
        if (TownMenuPlayerControl::getSingleton()->targetItem_ == -1) {
            param = 0xcc364;
        } else {
            param = 0xcc366;
        }
    }
    drawMenuPartsColorIndex(s_parts_02180170, &param, 0);
}

static union U_s_parts_021808ac { MenuParts parts[5]; int align; } s_parts_021808ac = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x10, 0x34, 0x1c, 0x10},
    {0x0d, 0x0a, (short)0xf000, 2, 0x30, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x18, 0x34, 0x44, 0x10},
    PARTS_END,
}};

static union U_s_parts_021808f4 { MenuParts parts[5]; int align; } s_parts_021808f4 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 1, 0x10, 0x0a, 0x20, 0x0a},
    {0x0d, 0x08, (short)0xf000, 2, 0x30, 0x0a, 0x10, 0x0a},
    {0x0f, 0x0a, (short)0xf000, 3, 0x30, 0x0a, 0x20, 0x0a},
    PARTS_END,
}};

void drawItemTypeWindow(int itemID)
{
    if (itemID != 0) {
        resetMenuDrawOffset();
        int param[2];
        param[0] = MenuDataCommon::getItemTypeMessageNo(itemID);
        param[1] = MenuDataCommon::getItemCommentType(itemID);
        drawMenuPartsColorIndex(s_parts_02180598, param, 0);
        drawMenuFrame(0, 0x78, 0xc8, 0x48, 0x90, -1);
    }
}

static char s_str_02180014[] = ":";

static MenuParts s_parts_02180782[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x1f, 0x27, 0x18, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x28, 0x27, 0x18, 0x10},
    PARTS_END,
};

static union U_s_parts_02180a20 { MenuParts parts[6]; int align; } s_parts_02180a20 = {{
    {0x0f, 0x0a, (short)0xf000, 0, 0x12, 0x00, 0x12, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x12, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x12, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x28, 0x08, 0x18, 0x18},
    {0x0c, 0xf4, 0x0000, 4, 0x08, 0x08, 0x18, 0x18},
    PARTS_END,
}};

void drawItemCommandList()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int list[6] = {-1, 0, 0, 0, 0, 0};
    for (int i = 0; i < 6; i++) {
        list[i] = -1;
    }
    int activeChara = playerControl->activeChara_;
    int flag;
    if (playerControl->activeFukuro_ == 1) {
        flag = MenuStatusInfo::getFukuroItemCommandFlag();
    } else {
        flag = MenuStatusInfo::getPlayerItemCommandFlag(activeChara, playerControl->getActiveItemIndexToAll());
    }
    int count = getItemCommandNameList(list, flag);
    for (int i = 0; i < count; i++) {
        drawMenuPartsIndexAt(s_parts_0218018c, &list[i], (i % 3) * 0x40 + 0x10 + (i % 3) * 0x10, (i / 3) * 0x18 + 0x70, 0);
    }
}

static MenuParts s_parts_021801c4[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021801e0[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x00, 0xe8, 0x10},
    PARTS_END,
};

static union U_s_parts_02180a74 { MenuParts parts[6]; int align; } s_parts_02180a74 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x08, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x18, 0x30, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x24, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x08, 0x30, 0x28, 0x10},
    {0x0f, 0x0a, (short)0xf000, 4, 0x18, 0x3c, 0x20, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_021805ec[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

void drawCharaSelectIcons(int target, int mode)
{
    int jx2;
    int jx;
    int ix2;
    int ix;
    MenuStatusInfo::ACCESS_MODE prevMode = MenuStatusInfo::getMode();
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int outCount = MenuStatusInfo::getPartyCount((MenuStatusInfo::PARTY_COUNT)2);
    int rowMax = 5;
    int i = 0;
    int j;
    if (target == 0) {
        rowMax++;
    }
    for (j = 0; j < count; j++) {
        ix = (i % 5) * 32 + 0x10;
        ix2 = (i % 5) * 8;
        int y = (i / 5) * 0x28 + 0x48;
        if (count < rowMax) {
            y = 0x70;
        }
        int ok;
        if (target == 1 || mode == 1) {
            ok = MenuStatusInfo::isPlayerType(j, MenuStatusInfo::TYPE_BATTLE_NPC);
        } else {
            ok = !MenuStatusInfo::isPlayerType(j, (MenuStatusInfo::PLAYER_TYPE)4);
        }
        if (ok == 1) {
            drawCharaIconWithCondition(j, ix + ix2, y);
            i++;
        }
    }
    if (target == 1) {
        drawCharaIconWithCondition(-1, (i % 5) * 32 + 0x10 + (i % 5) * 8, 0x70);
    }
    j = 0;
    for (i = 0; i < outCount; i++) {
        jx = (j % 5) * 32 + 0x10;
        jx2 = (j % 5) * 8;
        int y = (j / 5) * 0x28 + 0x48;
        if (count < rowMax) {
            y = 0x70;
        }
        int ok = 1;
        if (target == 1 || mode == 1) {
            ok = MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_BATTLE_NPC);
        }
        if (ok == 1) {
            drawCarriageOrderNumber(i + 1, jx + jx2 - 8, y + 8, i);
            j++;
        }
    }
    if (target == 1) {
        count++;
    }
    int y = 0x48;
    int w = 0xe0;
    int h = 0x58;
    if (count < 5) {
        y = 0x70;
        w = 0xb8;
        h = 0x30;
    } else if (count == 5) {
        y = 0x70;
        h = 0x30;
    }
    drawMenuFrame(0, y, w, h, -1, -1);
    MenuStatusInfo::setMode(prevMode);
}

static MenuParts s_parts_021807ba[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x30, 0x34, 0x0c, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x34, 0x44, 0x10},
    PARTS_END,
};

struct TownMenuConditionParam {
    int condition;
    const char* separator;
    int level;
};

void drawTargetCharaStatusPage(int page)
{
    int param[10] = {0, 0, 0xf5292, (int)"\xff\xfe\xa7$", 0xf5293, (int)"\xff\xfe\xa7$", 0, 0, 0, 0};
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int i;
    int chara = page * 4;
    int max = dss::clamp<int>(count - chara, 0, 4);
    i = 0;
    while (i < max) {
        TownMenuConditionParam init = {0xf5291, s_str_0218001c, 0};
        int x = (i % 2) * 0x78 + 0xc;
        int y = (i / 2) * 0x40 + 0xc;
        int color = getActorConditionColor(chara);
        int condition = MenuDataCommon::getPlayerCondition(chara);
        TownMenuConditionParam conditionParam = init;
        conditionParam.level = MenuDataCommon::getStatus(chara, MenuDataCommon::LEVEL, 0);
        param[0] = MenuStatusInfo::getPlayerIconIndex(chara);
        param[1] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
        param[6] = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWHP, 0);
        param[7] = MenuDataCommon::getStatus(chara, MenuDataCommon::MAXHP, 0);
        param[8] = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWMP, 0);
        param[9] = MenuDataCommon::getStatus(chara, MenuDataCommon::MAXMP, 0);
        MenuParts* parts = s_parts_02180782;
        if (condition != 0) {
            conditionParam.condition = condition;
            parts = s_parts_02180234;
        }
        drawMenuPartsIndexAt(parts, (int*)&conditionParam, x, y, color);
        if (page == 0 && MenuStatusInfo::isCarriagePosition(chara, MenuStatusInfo::POSITION_CARRIAGE_OUT) == true) {
            int number = i + 1;
            drawMenuPartsIndexAt(s_parts_021801fc, &number, x, y, color);
        }
        drawMenuPartsIndexAt(s_parts_02180b80.parts, param, x, y, color);
        i++;
        chara++;
    }
    if (count > 4) {
        drawPageCounterArrows(0x50, (count - 1) / 4, page);
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, -1, -1);
}

MenuParts s_parts_02180234[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x1f, 0x27, 0x30, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02180250[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x38, 0x28, 0x98, 0x10},
    PARTS_END,
};

MenuParts s_parts_0218018c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x40, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021807f2[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x94, 0x02, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x08, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

static union U_s_parts_02180984 { MenuParts parts[5]; int align; } s_parts_02180984 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x98, 0xa8, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0x08, 0xa8, 0x20, 0x10},
    {0x0d, 0x0a, (short)0xf000, 2, 0x28, 0xa8, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x30, 0xa8, 0x20, 0x10},
    PARTS_END,
}};

static MenuParts s_parts_02180288[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x28, 0x80, 0x10},
    PARTS_END,
};

void drawItemTargetEquipInfo(int a)
{
    if (a == 1) {
        resetMenuDrawOffset();
    }
    TownMenuPlayerControl* control = TownMenuPlayerControl::getSingleton();
    int chara = control->targetChara_;
    int index = control->getActiveItemIndexToAll();
    int itemID = 0;
    int fukuro = control->targetFukuro_;
    if (control->activeFukuro_ == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(index, 0);
    } else {
        itemID = MenuStatusInfo::getPlayerItemID(control->activeChara_, index);
    }
    int values[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        values[i] = 0;
    }
    int header[4] = {0, (int)"\xff\xfe\xaf$", 0, 0};
    header[0] = itemID + 0x40000000;
    header[2] = 0x5000001f;
    header[3] = MenuDataCommon::getItemTypeMessageNo(itemID);
    if (fukuro == 0) {
        header[2] = MenuStatusInfo::getPlayerIndex(chara) + 0x50000000;
    }
    drawMenuPartsColorIndex(s_parts_02180864.parts, header, 0);
    if (a == 0) {
        drawMenuPartsColorIndex(s_parts_021802dc, &itemID, 0);
    }
    if (status::UseItem::getEquipItemType(itemID) <= 4 && fukuro == 0) {
        if (!MenuStatusInfo::isPlayerEquipEnable(chara, itemID)) {
            values[0] = 0xf540d;
            drawMenuPartsColorIndex(s_parts_02180288, values, 0);
        } else if (MenuStatusInfo::isPlayerEquipItem(chara, itemID) == 1) {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = MenuDataCommon::getItemCommentType(itemID);
                values[1] = 0xf521c;
                values[2] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                drawMenuPartsColorIndex(s_parts_021807ba, values, 0);
            }
            values[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            values[1] = 0xf521c;
            values[2] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            drawMenuPartsIndexAt(s_parts_021807ba, values, 0x78, 0, 0);
        } else {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = MenuDataCommon::getItemCommentType(itemID);
                values[1] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                values[2] = (int)"\xff\xfe\xaf$";
                values[3] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, false);
                drawMenuPartsColorIndex(s_parts_021808ac.parts, values, 0);
            }
            values[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            values[1] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            values[2] = (int)"\xff\xfe\xaf$";
            values[3] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, true);
            drawMenuPartsIndexAt(s_parts_021808ac.parts, values, 0x78, 0, 0);
        }
    } else {
        if (fukuro == 1) {
            if (MenuStatusInfo::isFukuroHaveItem(itemID)) {
                values[0] = 0xf52c3;
            } else {
                values[0] = 0xf52c4;
            }
        } else if (MenuStatusInfo::isPlayerHaveItem(chara, itemID) == 1) {
            values[0] = 0xf52c1;
        } else {
            values[0] = 0xf52c2;
        }
        drawMenuPartsColorIndex(s_parts_02180288, values, 0);
    }
    drawMenuFrame(0, 0, 0x100, 0x48, 0x20, -1);
}

void drawMagicMpCost(int mp, int useMp)
{
    drawMenuFrame(0x88, 0xa0, 0x58, 0x20, -1, -1);
    int param[4] = {0xf5293, 0, (int)"\xff\xfe\xa7$", 0};
    param[1] = useMp;
    param[3] = mp;
    drawMenuPartsIndexAt(s_parts_021808f4.parts, param, 0x88, 0xa0, getActorConditionColor(TownMenuPlayerControl::getSingleton()->activeChara_));
}

static MenuParts s_parts_02180640[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x58, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x60, 0x02, 0x10, 0x10},
    PARTS_END,
};

static MenuParts s_parts_02180314[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x18, 0x00, 0x80, 0x10},
    PARTS_END,
};

void drawCharaSpellList(int chara)
{
    resetMenuDrawOffset();
    int count = MenuStatusInfo::getPlayerActionCount(chara, MenuStatusInfo::USE_TOWN);
    int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
    int max = dss::clamp<int>(count - page * 8L, 0, 8);
    for (int i = 0; i < max; i++) {
        int param = MenuStatusInfo::getPlayerActionID(chara, page * 8 + i, MenuStatusInfo::USE_TOWN) + 0x70000000;
        drawMenuPartsIndexAt(s_parts_02180314, &param, (i % 2) * 0x80, (i / 2) * 16 + 0x74, getActorConditionColor(chara));
    }
    drawMenuFrame(0, 0x68, 0x100, 0x58, -1, -1);
}

static MenuParts s_parts_02180330[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x60, 0x10},
    PARTS_END,
};

void drawSpellSelectWindow()
{
    TownMenuPlayerControl* control = TownMenuPlayerControl::getSingleton();
    int chara = control->activeChara_;
    int page = control->activeMagicPage_;
    int count = MenuStatusInfo::getPlayerActionCount(chara, MenuStatusInfo::USE_TOWN);
    int pageMax = (count - 1) / 8;
    int i;
    int index = page * 8;
    int row;
    int max = dss::clamp<int>(count - index, 0, 8);
    for (i = 0; i < max; i++) {
        int param = MenuStatusInfo::getPlayerActionID(chara, index, MenuStatusInfo::USE_TOWN) + 0x70000000;
        row = i / 2;
        drawMenuPartsIndexAt(s_parts_02180480, &param, (i % 2) * 0x78 + 4, row * 16 + 0xe + row * 8, getActorConditionColor(chara));
        index++;
    }
    if (pageMax > 0) {
        drawPageCounter(0xb8, pageMax, page, 1);
    }
    drawItemHelpMessage(MenuStatusInfo::getPlayerActionID(chara, control->activeMagic_, MenuStatusInfo::USE_TOWN), 1, 0);
    int magic = MenuStatusInfo::getPlayerActionID(chara, control->activeMagic_, MenuStatusInfo::USE_TOWN);
    int mp = MenuDataCommon::getStatus(chara, MenuDataCommon::NOWMP, 0);
    int useMp = status::UseAction::getUseMp(magic);
    drawMagicMpCost(mp, MenuStatusInfo::getHaveStatusInfo(chara).getJobUseMp(useMp));
    drawMenuFrame(0, 0, 0x100, 0xa0, 0x70, -1);
}

static MenuParts s_parts_0218034c[] = {
    {0x19, 0x08, (short)0xf000, 0, 0x08, 0x78, 0xbe, 0x1c},
    PARTS_END,
};

static union U_s_parts_02180ac8 { MenuParts parts[6]; int align; } s_parts_02180ac8 = {{
    {0x0c, 0xf4, 0x0000, 0, 0x08, 0x08, 0x18, 0x18},
    {0x0f, 0x08, (short)0xf000, 1, 0x27, 0x12, 0x08, 0x08},
    {0x0d, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x08, 0x08},
    {0x0f, 0x0b, (short)0xf000, 3, 0x00, 0x00, 0x08, 0x08},
    {0x0c, 0xf4, 0x0000, 4, 0x40, 0x08, 0x18, 0x18},
    PARTS_END,
}};

static MenuParts s_parts_02180368[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x4c, 0x10},
    PARTS_END,
};

void drawWarpTownList(int page)
{
    int n = 0;
    int index = 0;
    for (int i = 1; i < 0x27; i++) {
        if (MenuDataCommon::isRuraEnable(i) == true) {
            index++;
            if (index > page * 8) {
                int name = i + 0xf55c8;
                drawMenuPartsIndexAt(s_parts_02180330, &name, (n % 2) * 0x78 + 0x14, (n / 2) * 16 + 0xc + (n / 2) * 8, 0);
                n++;
                if (n >= 8) {
                    break;
                }
            }
        }
    }
    int count = MenuDataCommon::getRuraCount();
    if (count > 8) {
        drawPageCounter(0xb8, (count - 1) / 8, page, 1);
    }
    int param = status::UseAction::getMenuMessage(0xb3) + 0x30000000;
    drawMenuPartsColorIndex(s_parts_0218034c, &param, 0);
    drawMenuFrame(0, 0, 0x100, 0xa0, 0x70, -1);
}

static MenuParts s_parts_02180384[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x4c, 0x0a},
    PARTS_END,
};

void drawOperationCommands()
{
    int count = 8;
    if (g_trialMode == 1) {
        count = 7;
    }
    for (int i = 0; i < count; i++) {
        int name = getOperationName(i);
        drawMenuPartsIndexAt(s_parts_02180368, &name, (i % 2) * 0x50 + 0x20 + (i % 2) * 16, (i / 2) * 16 + 0x3c + (i / 2) * 8, 0);
    }
    drawMenuFrame(0x10, 0x30, 0xd0, 0x70, -1, -1);
}

static union U_s_parts_02180b1c { MenuParts parts[7]; int align; } s_parts_02180b1c = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x00, 0x50, 0x10},
    {0x0f, 0x09, (short)0xf000, 1, 0x70, 0x00, 0x10, 0x10},
    {0x0f, 0x09, (short)0xf000, 2, 0x88, 0x00, 0x10, 0x10},
    {0x0f, 0x09, (short)0xf000, 3, 0xa0, 0x00, 0x10, 0x10},
    {0x0f, 0x09, (short)0xf000, 4, 0xb8, 0x00, 0x10, 0x10},
    {0x0f, 0x09, (short)0xf000, 5, 0xd0, 0x00, 0x10, 0x10},
    PARTS_END,
}};

void drawSortItemOptions()
{
    int labels[2] = {0xf538e, 0xf538f};
    drawMenuPartsIndexAt(s_parts_02180384, &labels[0], 0x10, 0x88, 0);
    drawMenuPartsIndexAt(s_parts_02180384, &labels[1], 0x70, 0x88, 0);
    drawMenuFrame(0, 0x80, 0xd0, 0x20, -1, -1);
}

MenuParts s_parts_021803bc[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x08, 0x68, 0x18},
    PARTS_END,
};

static inline void drawShiftIconRow(char* list, int count, int& i, int y)
{
    for (; list[i] != count && i < 5; i++) {
        drawCharaIconWithCondition(list[i], i * 32 + 0x10 + i * 8, y);
    }
}

static inline void drawShiftIconTail(char* list, int count, int i, MenuStatusInfo::ACCESS_MODE prevMode)
{
    if (list[i] == count || i < 5) {
        int x = i * 32 + 0x10 + i * 8;
        if (i == 5) {
            x = 0x10;
        }
        drawCharaIconWithCondition(-2, x, 0x70);
        return;
    }
    for (; list[i] != count && i < 9; i++) {
        drawCharaIconWithCondition(list[i], (i - 5) * 32 + 0x10 + (i - 5) * 8, 0x70);
    }
    drawCharaIconWithCondition(-2, (i - 5) * 32 + 0x10 + (i - 5) * 8, 0x70);
    MenuStatusInfo::setMode(prevMode);
}

void drawCharaListIcons(char* list, int mode)
{
    MenuStatusInfo::ACCESS_MODE prevMode = MenuStatusInfo::getMode();
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int y = 0x48;
    int h = 0x58;
    int i = 0;
    int n = count;
    if (mode == 0) {
        n = 0;
        for (int j = 0; j < count; j++) {
            if (MenuStatusInfo::isPlayerType(j, MenuStatusInfo::TYPE_BATTLE_NPC) == true && MenuStatusInfo::getPlayerIndex(j) > 1) {
                n++;
            }
        }
    }
    if (n < 5) {
        y = 0x70;
        h = 0x30;
    }
    drawMenuFrame(0, y, 0xe0, h, -1, -1);
    drawShiftIconRow(list, count, i, y);
    int j = 0;
    for (int k = 0; k < outCount; k++) {
        if (mode != 0 || MenuStatusInfo::getPlayerIndex(k) != 1) {
            if (MenuStatusInfo::isPlayerType(k, MenuStatusInfo::TYPE_BATTLE_NPC)) {
                drawCarriageOrderNumber(k + 1, j * 32 + 0x10 + j * 8 - 8, y + 8, list[j]);
                j++;
            }
        }
    }
    drawShiftIconTail(list, count, i, prevMode);
}

static MenuParts s_parts_021806be[] = {
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x98, 0xa8, 0x10},
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0xa8, 0xa8, 0x10},
    PARTS_END,
};

static int s_titles_0218009c[4] = {0xf533f, 0xf5341, 0xf5342, 0xf5343};

static MenuParts s_parts_021803f4[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x50, 0xaa, 0x48, 0x10},
    PARTS_END,
};

void drawTacticsList(char* list)
{
    resetMenuDrawOffset();
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; list[i] != count; i++) {
        int param[2];
        param[0] = MenuStatusInfo::getPlayerIndex(list[i]) + 0x50000000;
        param[1] = MenuDataCommon::getTacticsName(MenuStatusInfo::getPlayerTactics(list[i]));
        drawMenuPartsIndexAt(s_parts_02180694, param, 0, i * 16 + 0x30, getActorConditionColor(list[i]));
    }
    int title = 0xf538a;
    drawMenuPartsIndexAt(s_parts_021803a0, &title, 0, 0xe, 0);
    drawMenuFrame(0, 0, 0x100, 0xc0, 0x20, -1);
}

static MenuParts s_parts_02180410[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x80, 0xa8, 0x10},
    PARTS_END,
};

MenuParts s_parts_02180448[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x08, 0x68, 0x18},
    PARTS_END,
};

void drawTacticsChoices()
{
    for (int i = 0; i < 6; i++) {
        int param = MenuDataCommon::getTacticsName(i);
        drawMenuPartsIndexAt(s_parts_021803d8, &param, (i % 3) * 0x38 + 0x1c + (i % 3) * 8, (i / 3) * 0x18 + 8 + (i / 3) * 8, 0);
    }
}

static union U_s_parts_02180ce0 { MenuParts parts[14]; int align; } s_parts_02180ce0 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x08, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x1c, 0x18, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x08, 0x3c, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0x18, 0x16, 0x20, 0x10},
    {0x0d, 0x0a, (short)0xf000, 4, 0x20, 0x20, 0x08, 0x08},
    {0x0d, 0x0a, (short)0xf000, 5, 0x28, 0x20, 0x08, 0x08},
    {0x0d, 0x0a, (short)0xf000, 6, 0x30, 0x20, 0x08, 0x08},
    {0x0f, 0x0a, (short)0xf000, 7, 0x18, 0x28, 0x20, 0x10},
    {0x0f, 0x0a, (short)0xf000, 8, 0x18, 0x36, 0x20, 0x10},
    {0x0d, 0x0a, (short)0xf000, 9, 0x20, 0x40, 0x08, 0x08},
    {0x0d, 0x0a, (short)0xf000, 10, 0x28, 0x40, 0x08, 0x08},
    {0x0d, 0x0a, (short)0xf000, 11, 0x30, 0x40, 0x08, 0x08},
    {0x0f, 0x0a, (short)0xf000, 12, 0x18, 0x48, 0x20, 0x10},
    PARTS_END,
}};

MenuParts s_parts_021802dc[] = {
    {0x0c, 0xf0, 0x0000, 0, 0xd8, 0x04, 0x20, 0x20},
    PARTS_END,
};

void drawShiftPartyIconList(char* allocation, char* list, int count)
{
    int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        int x = (i % 5) * 32 + 0x10;
        int x2 = (i % 5) * 8;
        int y = (i / 5) * 32 + 0x68;
        int y2 = (i / 5) * 8;
        int posX = x + x2;
        int posY = y + y2;
        drawCharaIconWithCondition(list[i], posX, posY);
        if (list[i] < outCount) {
            drawCarriageOrderNumber(list[i] + 1, posX - 8, posY + 8, list[i]);
        }
    }
    if (allocation[0] != -1 && MenuStatusInfo::isCarriageEnable() == true) {
        drawCharaIconWithCondition(-3, (count % 5) * 32 + 0x10 + (count % 5) * 8, (count / 5) * 32 + 0x68 + (count / 5) * 8);
        return;
    }
    if (count == 0 && MenuStatusInfo::isCarriageEnable() == false) {
        drawCharaIconWithCondition(-3, 0x10, 0x68);
    }
}

void drawOperationSubTitle(int type)
{
    drawMenuPartsColorIndex(s_parts_021803f4, &s_titles_0218009c[type], 0);
    int w = 0x50;
    if (type == 3) {
        w = 0x58;
    }
    drawMenuFrame(0x48, 0xa0, w, 0x20, -1, -1);
}

static MenuParts s_parts_02180712[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x03, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x08, 0x00, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x03, 0x20, 0x10},
    PARTS_END,
};

static MenuParts s_parts_021800c8[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x04, 0x30, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218074a[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x08, 0x8e, 0x20, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x8e, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x38, 0x8e, 0x20, 0x10},
    PARTS_END,
};

 U_s_parts_02180864 s_parts_02180864 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x80, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x0c, 0x14, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 2, 0x18, 0x14, 0x40, 0x10},
    {0x0d, 0x0a, (short)0xf000, 3, 0x80, 0x08, 0x50, 0x10},
    PARTS_END,
}};

MenuParts s_parts_021804c6[] = {
    {0x0c, 0xf4, 0x0000, 0, 0x28, 0x00, 0x18, 0x18},
    {0x0d, 0x08, (short)0xf000, 1, 0x04, 0x0a, 0x48, 0x10},
    PARTS_END,
};

static char s_str_02180020[] = ":";

static MenuParts s_parts_02180138[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x8e, 0x50, 0x10},
    PARTS_END,
};

void drawActiveItemInfo()
{
    TownMenuPlayerControl* control = TownMenuPlayerControl::getSingleton();
    int chara = control->activeChara_;
    int index = control->getActiveItemIndexToAll();
    int fukuro = control->activeFukuro_;
    int itemID;
    if (fukuro == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(index, 0);
    } else {
        itemID = MenuStatusInfo::getPlayerItemID(chara, index);
    }
    int param = MenuDataCommon::getItemTypeMessageNo(itemID);
    drawMenuPartsColorIndex(s_parts_02180410, &param, 0);
    int values[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        values[i] = 0;
    }
    values[0] = MenuDataCommon::getItemTypeMessageNo(itemID);
    if (status::UseItem::getEquipItemType(itemID) <= 4 && fukuro == 0) {
        if (!MenuStatusInfo::isPlayerEquipEnable(chara, itemID)) {
            values[0] = MenuDataCommon::getItemTypeMessageNo(itemID);
            values[1] = 0xf540d;
            drawMenuPartsColorIndex(s_parts_021806be, values, 0);
        } else if (MenuStatusInfo::isPlayerEquipItem(chara, itemID) == 1) {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = MenuDataCommon::getItemCommentType(itemID);
                values[1] = 0xf521c;
                values[2] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                drawMenuPartsColorIndex(s_parts_0218082a, values, 0);
            }
            values[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            values[1] = 0xf521c;
            values[2] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            drawMenuPartsIndexAt(s_parts_0218082a, values, 0x68, 0, 0);
        } else {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = MenuDataCommon::getItemCommentType(itemID);
                values[1] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                values[2] = (int)"\xff\xfe\xaf$";
                values[3] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, false);
                drawMenuPartsColorIndex(s_parts_02180984.parts, values, 0);
            }
            values[0] = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            values[1] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            values[2] = (int)"\xff\xfe\xaf$";
            values[3] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, true);
            drawMenuPartsIndexAt(s_parts_02180984.parts, values, 0x68, 0, 0);
        }
    } else {
        param = MenuDataCommon::getItemCommentType(itemID);
        drawMenuPartsIndexAt(s_parts_0218042c, &param, 0, 0x18, 0);
    }
    drawMenuFrame(0, 0x78, 0xc8, 0x48, 0x90, -1);
}

static MenuParts s_parts_021802c0[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x38, 0x18, 0x10, 0x10},
    PARTS_END,
};

// unreferenced (dead-stripped): keeps the {-1} rodata template at 0x0217f360 and the four unused tables
void unusedDrawTownParts()
{
    int param[6] = {-1};
    drawMenuPartsColorIndex(s_parts_02180154, param, 0);
    drawMenuPartsColorIndex(s_parts_021801e0, param, 0);
    drawMenuPartsColorIndex(s_parts_021802f8, param, 0);
    drawMenuPartsColorIndex(s_parts_0218056e, param, 0);
}

MenuParts s_parts_02180464[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0x50, 0x18, 0x18, 0x08},
    PARTS_END,
};

void drawEquipScreenTitle()
{
    int param = 0xf5361;
    drawMenuPartsColorIndex(s_parts_021800ac, &param, 0);
}

MenuParts s_parts_02180598[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x80, 0xa0, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x08, 0x98, 0xa0, 0x18},
    PARTS_END,
};

void drawSettingLabels()
{
    int values[32];
    int param[32];
    int text[32];
    values[1] = 1;
    values[2] = 2;
    values[3] = 3;
    values[4] = 4;
    values[5] = 5;
    values[0] = 0xf5395;
    drawMenuPartsIndexAt(s_parts_02180b1c.parts, values, 0, 0x59, 0);
    values[0] = 0xf5393;
    drawMenuPartsIndexAt(s_parts_02180b1c.parts, values, 0, 0x76, 0);
    values[0] = 0xf5394;
    drawMenuPartsIndexAt(s_parts_02180b1c.parts, values, 0, 0x88, 0);
    param[0] = 0xf5397;
    param[1] = param[0] + 1;
    drawMenuPartsIndexAt(s_parts_0218049c, param, 0, 0x4d, 0);
    param[0] = 0xf5399;
    param[1] = param[0] + 1;
    drawMenuPartsIndexAt(s_parts_0218049c, param, 0, 0x6a, 0);
    text[0] = 0xf5396;
    drawMenuPartsColorIndex(s_parts_021800e4, text, 0);
    drawMenuFrame(0, 0x20, 0x100, 0x80, 0x40, -1);
}

void drawShiftPartyLabel()
{
    int param = 0xf537a;
    drawMenuPartsColorIndex(s_parts_02180100, &param, 0);
    drawMenuFrame(0x90, 0x48, 0x50, 0x20, -1, -1);
}

void drawEquipStatusChange(int itemType)
{
    resetMenuDrawOffset();
    TownMenuPlayerControl* control = TownMenuPlayerControl::getSingleton();
    int chara = control->activeChara_;
    int item = control->activeItem_;
    int color = getActorConditionColor(chara);
    int kind = 0;
    int name = 0;
    int values[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        values[i] = 0;
    }
    if (item == -1) {
        int equip = MenuStatusInfo::getPlayerEquipItemID(chara, (ItemType)itemType);
        if (equip == 0) {
            values[1] = (int)"\xff\xfe\xaf$";
            if (itemType != 4) {
                if (itemType == 0) {
                    values[0] = MenuDataCommon::getStatus(chara, MenuDataCommon::ATTACK, 0);
                } else {
                    values[0] = MenuDataCommon::getStatus(chara, MenuDataCommon::DEFENCE, 0);
                }
                values[2] = values[0];
                drawMenuPartsColorIndex(s_parts_0218074a, values, color);
                name = getEquipTypeName(itemType);
                drawMenuPartsColorIndex(s_parts_02180218, &name, color);
            }
            values[0] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            values[2] = values[0];
            drawMenuPartsIndexAt(s_parts_0218074a, values, 0, 0x20, color);
        } else {
            if (status::UseItem::getCommentType(equip) != 0xb) {
                values[0] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)MenuDataCommon::getStatusIndex(equip), 0);
                values[1] = (int)"\xff\xfe\xaf$";
                values[2] = MenuStatusInfo::getResetChangeEquipStatus(chara, equip, false);
                drawMenuPartsColorIndex(s_parts_0218074a, values, color);
                name = MenuDataCommon::getItemCommentType(equip);
                drawMenuPartsColorIndex(s_parts_02180218, &name, color);
            }
            values[0] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            values[1] = (int)"\xff\xfe\xaf$";
            values[2] = MenuStatusInfo::getResetChangeEquipStatus(chara, equip, true);
            drawMenuPartsIndexAt(s_parts_0218074a, values, 0, 0x20, color);
        }
        name = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
        drawMenuPartsIndexAt(s_parts_02180218, &name, 0, 0x20, color);
        kind = MenuDataCommon::getEquipKind(itemType);
    } else {
        int itemID = MenuStatusInfo::getPlayerItemID(chara, item);
        if (!MenuStatusInfo::isPlayerEquipEnable(chara, itemID)) {
            values[0] = 0xf540d;
            drawMenuPartsColorIndex(s_parts_02180138, values, color);
        } else if (MenuStatusInfo::isPlayerEquipItem(chara, itemID) == 1) {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = 0xf521c;
                values[1] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                drawMenuPartsColorIndex(s_parts_02180544, values, color);
                name = MenuDataCommon::getItemCommentType(itemID);
                drawMenuPartsColorIndex(s_parts_02180218, &name, color);
            }
            values[0] = 0xf521c;
            values[1] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            drawMenuPartsIndexAt(s_parts_02180544, values, 0, 0x20, color);
            name = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            drawMenuPartsIndexAt(s_parts_02180218, &name, 0, 0x20, color);
        } else {
            if (status::UseItem::getCommentType(itemID) != 0xb) {
                values[0] = MenuDataCommon::getStatus(chara, (MenuDataCommon::STATUS_INDEX)status::UseItem::getEquipType(itemID), 0);
                values[1] = (int)"\xff\xfe\xaf$";
                values[2] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, false);
                drawMenuPartsColorIndex(s_parts_0218074a, values, color);
                name = MenuDataCommon::getItemCommentType(itemID);
                drawMenuPartsColorIndex(s_parts_02180218, &name, color);
            }
            values[0] = MenuDataCommon::getStatus(chara, MenuDataCommon::LUCK, 0);
            values[1] = (int)"\xff\xfe\xaf$";
            values[2] = MenuStatusInfo::getChangeEquipStatus(chara, itemID, true);
            drawMenuPartsIndexAt(s_parts_0218074a, values, 0, 0x20, color);
            name = MenuDataCommon::getAbilityKind(MenuDataCommon::LUCK);
            drawMenuPartsIndexAt(s_parts_02180218, &name, 0, 0x20, color);
        }
        kind = MenuDataCommon::getItemTypeMessageNo(itemID);
    }
    drawMenuPartsColorIndex(s_parts_0218011c, &kind, color);
    drawMenuFrame(0, 0x60, 0x68, 0x60, 0x78, -1);
}

static MenuParts s_parts_021801a8[] = {
    {0x0f, 0x0a, (short)0xf000, 0, 0xb8, 0x5b, 0x08, 0x10},
    PARTS_END,
};

void drawEquipCandidateList(short* itemPosList, int itemCount, int page)
{
    int chara = TownMenuPlayerControl::getSingleton()->activeChara_;
    int first = 0;
    int i;
    int index = page * 6;
    itemCount = dss::clamp<int>(itemCount - index, first, 6);
    for (i = 0; i < itemCount; i++) {
        int itemID = MenuStatusInfo::getPlayerItemID(chara, itemPosList[(unsigned int)index]);
        if (index == 0) {
            first = itemID;
        }
        drawItemNameAt(itemID, ((i % 2) + 1) * 16 + (i % 2) * 0x68 + 4, (i / 2) * 8 + (i / 2) * 0x18 + 4);
        index++;
    }
    if (page == 0 && MenuStatusInfo::isPlayerEquipItem(chara, first) == 1) {
        int mark = 0xf521c;
        drawMenuPartsIndexAt(s_parts_021802a4, &mark, 0x20, 0, 0);
    }
}

void drawStatusCharaIcons()
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int page = TownMenuPlayerControl::getSingleton()->activeCharaPage_;
    int w = 0x100;
    if (count > 4) {
        drawPageCounter(0xd0, count / 5, page, 0);
    }
    if (page == 0) {
        if (count < 4) {
            drawCharaIconWithCondition(-2, count * 0x28 + 0x10, 0x70);
            w = 0xb8;
        }
        if (count > 4) {
            count = 5;
        }
        if (count == 4) {
            drawCharaIconWithCondition(-2, 0xb0, 0x70);
            w = 0xe0;
        }
        int outCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
        int j = 0;
        for (int i = 0; i < count; i++) {
            drawCharaIconWithCondition(i, i * 0x28 + 0x10, 0x70);
            if (i < outCount) {
                drawCarriageOrderNumber(i + 1, j * 0x28 + 0x10 - 8, 0x70 + 8, i);
                j++;
            }
        }
    } else {
        int i;
        int max = dss::clamp<int>(count, 0, 10);
        for (i = 5; i < max; i++) {
            drawCharaIconWithCondition(i, (i - page * 5) * 0x28 + 0x10, 0x70);
        }
        drawCharaIconWithCondition(-2, (max - 5) * 0x28 + 0x10, 0x70);
    }
    drawMenuFrame(0, 0x70, w, 0x30, -1, -1);
}

static union U_s_parts_0218093c { MenuParts parts[5]; int align; } s_parts_0218093c = {{
    {0x0f, 0x08, (short)0xf000, 0, 0x0c, 0x00, 0x0a, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x0a, 0x10},
    {0x0f, 0x0b, (short)0xf000, 2, 0x00, 0x00, 0x0a, 0x10},
    {0x0c, 0xf4, 0x0000, 3, 0x10, 0x08, 0x18, 0x18},
    PARTS_END,
}};

static union U_s_parts_02180c28 { MenuParts parts[13]; int align; } s_parts_02180c28 = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x08, 0x90, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xa0, 0x08, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0xa8, 0x08, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 3, 0x10, 0x18, 0x90, 0x10},
    {0x0d, 0x08, (short)0xf000, 4, 0xa0, 0x18, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 5, 0xa8, 0x18, 0x40, 0x10},
    {0x0d, 0x08, (short)0xf000, 6, 0x10, 0x30, 0x40, 0x10},
    {0x0f, 0x0a, (short)0xf000, 7, 0xa0, 0x30, 0x48, 0x10},
    {0x0d, 0x0a, (short)0xf000, 8, 0xe8, 0x30, 0x10, 0x10},
    {0x0d, 0x08, (short)0xf000, 9, 0x10, 0x40, 0x40, 0x10},
    {0x0f, 0x0a, (short)0xf000, 10, 0x90, 0x40, 0x58, 0x10},
    {0x0d, 0x0a, (short)0xf000, 11, 0xe8, 0x40, 0x10, 0x10},
    PARTS_END,
}};

void drawMoneyAndPlayTime()
{
    int medal = MenuStatusInfo::getMedal() + MenuStatusInfo::getPlayerMedal();
    int money[12] = {0xf532a, (int)"\xff\xfe\xa9$", 0, 0xf532b, (int)"\xff\xfe\xa9$", 0, 0xf532c, 0, 0xf5251, 0xf532d, 0, 0xf5251};
    money[2] = MenuStatusInfo::getCoin();
    money[5] = medal;
    money[7] = MenuStatusInfo::getGold();
    money[10] = MenuStatusInfo::getBank();
    int time = status::g_Game.getPlayTime();
    int hour = time / 216000;
    int minute = (time % 216000) / 3600;
    int param[5] = {0xf532e, 0, (int)s_str_02180024, 0, 0};
    param[1] = hour % 10;
    param[3] = minute / 10;
    param[4] = minute % 10;
    drawMenuPartsColorIndex(s_parts_02180c28.parts, money, 0);
    int hour100 = hour / 100;
    int hour10 = (hour / 10) % 10;
    if (hour >= 100) {
        drawMenuPartsColorIndex(s_parts_021801a8, &hour100, 0);
        drawMenuPartsIndexAt(s_parts_021801a8, &hour10, 8, 0, 0);
    } else if (hour >= 10) {
        drawMenuPartsIndexAt(s_parts_021801a8, &hour10, 8, 0, 0);
    }
    drawMenuPartsColorIndex(s_parts_021809cc.parts, param, 0);
    drawMenuFrame(0, 0, 0x100, 0x70, 0x28, 0x50);
}

static char s_str_02180040[] = "@\x81\\";

static MenuParts s_parts_02180616[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x3c, 0x22, 0x68, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xa8, 0x22, 0x28, 0x10},
    PARTS_END,
};

static char s_str_0218002c[] = "@\x81\\";

static char s_str_02180038[] = "@\x81\\";

char s_str_0218001c[] = ":";

MenuParts s_parts_02180480[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x18, 0x00, 0x80, 0x10},
    PARTS_END,
};

static char s_str_02180034[] = "@\x81\\";

MenuParts s_parts_0218042c[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x08, 0x80, 0xa8, 0x20},
    PARTS_END,
};

static char s_str_02180030[] = "@\x81\\";

void drawPartyHpMpSummary()
{
    int param[13] = {0, 0xf51f4, 0xf51f5, 0, (int)s_str_0218003c, (int)s_str_0218002c, (int)s_str_02180030, 0, 0, (int)s_str_02180040, (int)s_str_02180034, (int)s_str_02180038, 0};
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int number[2] = {0, (int)s_str_02180028};
    int max = dss::clamp<int>(count, 0, 4);
    for (int i = 0; i < max; i++) {
        int color = getActorConditionColor(i);
        number[0] = i + 1;
        param[0] = MenuStatusInfo::getPlayerIndex(i) + 0x50000000;
        param[3] = MenuDataCommon::getStatus(i, MenuDataCommon::NOWHP, 0);
        param[7] = MenuDataCommon::getStatus(i, MenuDataCommon::MAXHP, 0);
        param[8] = MenuDataCommon::getStatus(i, MenuDataCommon::NOWMP, 0);
        param[12] = MenuDataCommon::getStatus(i, MenuDataCommon::MAXMP, 0);
        drawMenuPartsIndexAt(s_parts_021805ec, number, i * 0x40, 0, color);
        drawMenuPartsIndexAt(s_parts_02180ce0.parts, param, i * 0x40, 0x10, color);
    }
    if (count < 5) {
        drawMenuFrame(0, 0, count * 0x40, 0x70, -1, -1);
        return;
    }
    drawMenuFrame(0, 0, 0x100, 0x70, -1, -1);
    resetMenuDrawOffset();
    int rest = count - 4;
    for (int i = 0; i < rest; i++) {
        param[0] = MenuStatusInfo::getPlayerIndex(i + 4) + 0x50000000;
        param[3] = MenuDataCommon::getStatus(i + 4, MenuDataCommon::NOWHP, 0);
        param[7] = MenuDataCommon::getStatus(i + 4, MenuDataCommon::MAXHP, 0);
        param[8] = MenuDataCommon::getStatus(i + 4, MenuDataCommon::NOWMP, 0);
        param[12] = MenuDataCommon::getStatus(i + 4, MenuDataCommon::MAXMP, 0);
        drawMenuPartsIndexAt(s_parts_02180ce0.parts, param, i * 0x40, 0x60, getActorConditionColor(i + 4));
    }
    drawMenuFrame(0, 0x60, rest * 0x40, 0x60, -1, -1);
}

MenuParts s_parts_0218082a[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x98, 0xa8, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x28, 0xa8, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 2, 0x30, 0xa8, 0x20, 0x10},
    PARTS_END,
};

 U_s_parts_02180b80 s_parts_02180b80 = {{
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x00, 0x70, 0x38},
    {0x0c, 0xf1, 0x0000, 0, 0xfffc, 0x10, 0x20, 0x20},
    {0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x03, 0x50, 0x10},
    {0x0d, 0x09, (short)0xf000, 2, 0x1c, 0x10, 0x10, 0x10},
    {0x0d, 0x09, (short)0xf000, 3, 0x44, 0x10, 0x10, 0x10},
    {0x0d, 0x09, (short)0xf000, 4, 0x1c, 0x1a, 0x10, 0x10},
    {0x0d, 0x09, (short)0xf000, 5, 0x44, 0x1a, 0x10, 0x10},
    {0x0f, 0x0a, (short)0xf000, 6, 0x30, 0x10, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 7, 0x50, 0x10, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 8, 0x30, 0x1a, 0x18, 0x10},
    {0x0f, 0x0a, (short)0xf000, 9, 0x50, 0x1a, 0x18, 0x10},
    PARTS_END,
}};

MenuParts s_parts_021800ac[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x18, 0x72, 0x50, 0x10},
    PARTS_END,
};

MenuParts s_parts_0218049c[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x76, 0x00, 0x20, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0xd4, 0x00, 0x20, 0x10},
    PARTS_END,
};

MenuParts s_parts_02180100[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x94, 0x52, 0x48, 0x0c},
    PARTS_END,
};

 U_s_parts_021809cc s_parts_021809cc = {{
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x5b, 0x78, 0x10},
    {0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x5b, 0x08, 0x10},
    {0x0d, 0x0a, (short)0xf000, 2, 0xd0, 0x5b, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 3, 0xd8, 0x5b, 0x08, 0x10},
    {0x0f, 0x0a, (short)0xf000, 4, 0xe0, 0x5b, 0x08, 0x10},
    PARTS_END,
}};

MenuParts s_parts_021801fc[] = {
    {0x0f, 0x09, (short)0xf000, 0, 0x00, 0x03, 0x20, 0x10},
    PARTS_END,
};

char s_str_02180024[] = ":";

void drawPartyAttackDefenceSummary()
{
    int max;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int number[2] = {0, (int)s_str_02180018};
    int param[5] = {0, 0, 0, 0, 0};
    for (int k = 0; k < 5; k++) {
        param[k] = 0;
    }
    int i;
    max = dss::clamp<int>(count, 0, 4);
    i = 0;
    while (i < max) {
        TownMenuConditionParam init = {0xf51f6, s_str_02180020, 0};
        TownMenuConditionParam level = init;
        level.level = MenuDataCommon::getStatus(i, MenuDataCommon::LEVEL, 0);
        int color = getActorConditionColor(i);
        number[0] = i + 1;
        param[0] = MenuStatusInfo::getPlayerIndex(i) + 0x50000000;
        param[1] = MenuDataCommon::getAbilityKind(MenuDataCommon::ATTACK);
        param[2] = MenuDataCommon::getStatus(i, MenuDataCommon::ATTACK, 0);
        param[3] = MenuDataCommon::getAbilityKind(MenuDataCommon::DEFENCE);
        param[4] = MenuDataCommon::getStatus(i, MenuDataCommon::DEFENCE, 0);
        drawMenuPartsIndexAt(s_parts_021806e8, number, i * 0x40, 0, color);
        drawMenuPartsIndexAt(s_parts_02180a74.parts, param, i * 0x40, 0x10, color);
        MenuParts* parts = s_parts_02180712;
        int condition = MenuDataCommon::getPlayerCondition(i);
        if (condition != 0) {
            parts = s_parts_021800c8;
            level.condition = condition;
        }
        drawMenuPartsIndexAt(parts, (int*)&level, i * 0x40, 0x58, color);
        i++;
    }
    if (count < 5) {
        drawMenuFrame(0, 0, count * 0x40, 0x70, -1, -1);
        return;
    }
    drawMenuFrame(0, 0, 0x100, 0x70, -1, -1);
    resetMenuDrawOffset();
    int rest = count - 4;
    int j = 0;
    while (j < rest) {
        TownMenuConditionParam init = {0xf51f6, s_str_02180014, 0};
        TownMenuConditionParam level = init;
        level.level = MenuDataCommon::getStatus(j + 4, MenuDataCommon::LEVEL, 0);
        int color = getActorConditionColor(j + 4);
        param[0] = MenuStatusInfo::getPlayerIndex(j + 4) + 0x50000000;
        param[1] = MenuDataCommon::getAbilityKind(MenuDataCommon::ATTACK);
        param[2] = MenuDataCommon::getStatus(j + 4, MenuDataCommon::ATTACK, 0);
        param[3] = MenuDataCommon::getAbilityKind(MenuDataCommon::DEFENCE);
        param[4] = MenuDataCommon::getStatus(j + 4, MenuDataCommon::DEFENCE, 0);
        drawMenuPartsIndexAt(s_parts_02180a74.parts, param, j * 0x40, 0x60, color);
        MenuParts* parts = s_parts_02180712;
        int condition = MenuDataCommon::getPlayerCondition(j + 4);
        if (condition != 0) {
            parts = s_parts_021800c8;
            level.condition = condition;
        }
        drawMenuPartsIndexAt(parts, (int*)&level, j * 0x40, 0xa8, color);
        j++;
    }
    drawMenuFrame(0, 0x60, rest * 0x40, 0x60, -1, -1);
}

char s_str_02180028[] = ":";

MenuParts s_parts_021802a4[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x38, 0x18, 0x10, 0x10},
    PARTS_END,
};

MenuParts s_parts_021802f8[] = {
    {0x14, 0xc0, 0x0000, -1, 0x00, 0x08, 0x68, 0x18},
    PARTS_END,
};

static MenuParts s_parts_0218066a[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x02, 0x78, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0x78, 0x02, 0x10, 0x10},
    PARTS_END,
};

void drawTownShopGoods(int type)
{
    resetMenuDrawOffset();
    int shop = 2;
    int title = 0;
    int param[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    switch (type) {
        case 0:
            title = 0xf53a4;
            shop = 2;
            break;
        case 1:
            title = 0xf53a5;
            shop = 3;
            break;
        case 2:
            title = 0xf53a6;
            shop = 4;
            break;
        case 3:
            title = 0xf53a6;
            shop = 5;
            break;
        case 4:
            title = 0xf53a4;
            shop = 9;
            break;
        case 5:
            title = 0xf53a5;
            shop = 0xa;
            break;
        case 6:
            title = 0xf53a6;
            shop = 0xb;
            break;
        case 7:
            title = 0xf53a6;
            shop = 0xc;
            break;
    }
    int count = status::g_Shop.getShopCount(shop);
    for (int i = 0; i < count; i++) {
        int item = status::g_Shop.getShopItem(shop, i);
        param[0] = item + 0x40000000;
        param[1] = status::UseItem::getBuyPrice(item);
        drawMenuPartsIndexAt(s_parts_02180616, param, 0, i * 16 + 0x20, 0);
    }
    drawMenuPartsColorIndex(s_parts_02180250, &title, 0);
    drawMenuFrame(0x30, 0x20, 0xa8, 0x88, 0x38, -1);
}

char s_str_02180018[] = ":";

void drawItemEquippedMark(int index)
{
    int param = 0xf521c;
    drawMenuPartsIndexAt(s_parts_021802c0, &param, (index % 2 + 1) * 32 + (index % 2) * 0x58, (index / 2) * 8 + (index / 2) * 0x18, 0);
}

void drawPageCounter(int x, int pageMax, int page, int a)
{
    MenuParts* parts = s_parts_0218093c.parts;
    int param[5] = {page + 1, (int)"\xff\xfe\xa7$", pageMax + 1, 0xd, 0xc};
    if (a == 1) {
        parts = s_parts_02180a20.parts;
    }
    drawMenuPartsIndexAt(parts, param, x, 0x78, 0);
}

MenuParts s_parts_021800e4[] = {
    {0x0d, 0x09, (short)0xf000, 0, 0x08, 0x2c, 0xf8, 0x0c},
    PARTS_END,
};

MenuParts s_parts_021804f0[] = {
    {0x0e, 0x08, (short)0xf000, 0, 0x04, 0x08, 0x48, 0x18},
    {0x0c, 0xf0, 0x0000, 1, 0x48, 0x00, 0x20, 0x20},
    PARTS_END,
};

void drawPageCounterArrows(int x, int pageMax, int page)
{
    int param[5] = {0xc, page + 1, (int)"\xff\xfe\xa7$", pageMax + 1, 0xd};
    drawMenuPartsIndexAt(s_parts_02180ac8.parts, param, x, 0x78, 0);
}

void drawCarriageOrderNumber(int number, int x, int y, int index)
{
    if (index < 0) {
        drawMenuPartsIndexAt(s_parts_021801c4, &number, x, y, 0);
        return;
    }
    drawMenuPartsIndexAt(s_parts_021801c4, &number, x, y, getActorConditionColor(index));
}

MenuParts s_parts_02180218[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0x80, 0x50, 0x10},
    PARTS_END,
};

static MenuParts s_parts_0218026c[] = {
    {0x15, 0xb5, 0x0000, 0, 0x00, 0x00, 0x00, 0x00},
    PARTS_END,
};

void drawTownCommandCursor(int x, int y)
{
    drawMenuPartsAtDefault(s_parts_0218026c, 0, x, y);
}

MenuParts s_parts_02180694[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x10, 0x00, 0x78, 0x10},
    {0x0d, 0x08, (short)0xf000, 1, 0x80, 0x00, 0x70, 0x10},
    PARTS_END,
};

MenuParts s_parts_021806e8[] = {
    {0x0f, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x10, 0x10},
    {0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10},
    PARTS_END,
};

void drawCharaSelectPrompt(int a)
{
    int text[2] = {0xf5262, (int)"\xff\xfe\xac$"};
    MenuParts* parts = s_parts_02180640;
    int y = 0x58;
    int w = 0x78;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (a == 1) {
        if (count + 1 > 5) {
            y = 0x30;
        }
        text[0] = 0xf5280;
    } else {
        if (count > 5) {
            y = 0x30;
        }
        w = 0xb8;
        parts = s_parts_0218066a;
        int actionCount = MenuStatusInfo::getPlayerActionCount(TownMenuPlayerControl::getSingleton()->activeChara_, MenuStatusInfo::USE_TOWN);
        int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
        int pageParam[3] = {0, (int)"\xff\xfe\xa7$", 0};
        pageParam[0] = page + 1;
        pageParam[2] = (actionCount - 1) / 8 + 1;
        drawMenuPartsIndexAt(s_parts_021807f2, pageParam, 0, y, 0);
    }
    drawMenuPartsIndexAt(parts, text, 0, y, 0);
    drawMenuFrame(0, y - 8, w, 0x20, -1, -1);
}

static MenuParts s_parts_021805c2[] = {
    {0x0d, 0x08, (short)0xf000, 0, 0x08, 0xaa, 0x98, 0x10},
    {0x0d, 0x0a, (short)0xf000, 1, 0xa0, 0xaa, 0x10, 0x10},
    PARTS_END,
};

void drawBottomPrompt(int a)
{
    resetMenuDrawOffset();
    int text[2] = {0xf5264, (int)"\xff\xfe\xad$"};
    if (a == 1) {
        text[0] = 0xf5266;
    }
    drawMenuPartsColorIndex(s_parts_021805c2, text, 0);
    drawMenuFrame(0, 0xa0, 0xb8, 0x20, -1, -1);
}
