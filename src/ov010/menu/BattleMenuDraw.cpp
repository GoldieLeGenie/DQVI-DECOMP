#pragma ipa file
#include "ov018/menu/BattleMenuDraw.hpp"
#include "ov018/menu/BattleMenu.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

using menu::MenuStatusInfo;

// parts lists (their definition order sets the .data layout)
static MenuParts s_parts_0217f228[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x18, 0x78, 0xd0, 0x28 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f1f0[] = {
    { 0x03, 0xd0, (short)0xf000, 0, 0x0, 0x8, 0x100, 0x40 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f260[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x18, 0x58, 0xd0, 0x48 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f27c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x40, 0xa0, 0x98, 0x20 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f20c[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x0, 0x4, 0x70, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f244[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x10, 0x70, 0xe8, 0x30 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f298[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 0x6, 0x0, 0x2c, 0x18 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f308[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x4c, 0xab, 0x3c, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x94, 0xab, 0x3c, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f2b4[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x48, 0x20 },
    { 0x0d, 0x09, (short)0xf000, 0, 0x8, 0xa, 0x38, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f2de[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0xf, 0x4c, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x74, 0xf, 0x4c, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f332[] = {
    { 0x14, 0xc2, 0, 0, 0x4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0x0, 0x0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f35c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 0, 0x0, 0x70, 0x100, 0x0 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f386[] = {
    { 0x14, 0xc2, 0, 0, 0x4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0x0, 0x0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f3b0[] = {
    { 0x14, 0xc2, 0, 0, 0x4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0x0, 0x0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f3da[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 0, 0x0, 0x70, 0x100, 0x0 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f404[] = {
    { 0x14, 0xc2, 0, 0, 0x4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0x0, 0x0, 0x20, 0x20 },
    { 0x0f, 0x0a, (short)0xf000, 1, -4, 0x8, 0xc, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f43c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 2, 0x0, 0x8, 0x100, 0x0 },
    { 0x16, 0x00, (short)0xf000, 3, 0x0, 0x90, 0x100, 0x0 },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};
static MenuParts s_parts_0217f474[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x0, 0x0, 0x100, 0xc0 },
    { 0x16, 0x00, (short)0xf000, 1, 0x0, 0x18, 0x100, 0x0 },
    { 0x0d, 0x09, (short)0xf000, 0, 0x10, 0xc, 0xe0, 0xa },
    { 0xff, 0x00, 0, 0, 0x0, 0x0, 0x0, 0x0 },
};

static int s_param[2];

inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}
inline int BattleMenuPlayerControl::getPartyHP(int memberNum) { return statusData_[memberNum].hp; }
inline int BattleMenuPlayerControl::getHPColor(int memberNum)
{
    if (memberNum < 0) {
        return 0;
    }
    return statusData_[memberNum].color;
}
inline int BattleMenuPlayerControl::getSpecialFlag(int memberNum) { return historyData_[memberNum].special; }

THUMB void drawAttackCancelMenu()
{
    drawAttackCommandButton();
}

THUMB void drawItemMenu(int* items, int count, int page)
{
    drawItemCommandHeader();
    drawItemList(items, count, page);
}

THUMB void drawItemUseEquipMenu(int* items, int count, int page)
{
    drawMenuPartsPlain(s_parts_0217f27c, 0);
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(&info, BattleMenuPlayerControl::getSingleton()->getPartyHP(chara), 0);
    s_param[0] = 0xf51eb;
    s_param[1] = 0xf51ec;
    drawMenuPartsColored(s_parts_0217f308, s_param, 1);
    drawItemList(items, count, page);
}

THUMB void drawItemUseOnPartyMenu()
{
    drawItemCommandHeader();
    drawPartyTargetSelect();
}

THUMB void drawItemUseOnEnemyMenu()
{
    drawItemCommandHeader();
}

THUMB void drawAttackTargetMenu(int group)
{
    drawEnemyTargetSelect(group);
}

THUMB void drawMagicMenu(short* actions, int count, int page)
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(BattleMenuPlayerControl::getSingleton()->activeChara_);
    int pageMax;
    drawMagicCommandHeader();
    drawMenuPartsPlain(s_parts_0217f35c, 0);
    pageMax = (count - 1) / 8;
    int num = (count - 1) % 8 + 1;
    if (pageMax > page) {
        num = 8;
    }
    for (int i = 0; i < num; i++) {
        int x = i % 2;
        int y = i / 2;
        x = x * 120 + 20;
        y = y * 24 + 12;
        drawBattleActionName(x, y, actions[i]);
    }
    drawBattleHelpMessage(8, 0x78, status::UseAction::getMenuMessage(info.haveAction_.getAction(BattleMenuPlayerControl::getSingleton()->activeMagic_)));
    drawBattlePageNumber(0xd8, 0x80, pageMax, page, 1);
    drawBattleCancelButton();
}

THUMB void drawMagicOnEnemyMenu()
{
    drawMagicCommandHeader();
}

THUMB void drawMagicOnPartyMenu()
{
    drawMagicCommandHeader();
    drawPartyTargetSelect();
}

THUMB void drawTacticsMemberMenu()
{
    drawMenuPartsPlain(s_parts_0217f244, 0);
    drawTacticsCommandButton();
    int list[4] = {0};
    for (int i = 0; i < 4; i++) list[i] = 0;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    int n = 0;
    for (int i = 0; i < count; i++) {
        int index = MenuStatusInfo::getPlayerIndex(i);
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(i);
        if (info.haveStatus_.isPlayer() && index != 1) {
            int x = n * 0x28 + 0x48;
            drawMemberIcon(x, 0x70, index);
            drawBattleMemberConditionMarks(&info, x, 0x70);
            n++;
        }
    }
    int param = 0x12;
    drawMenuPartsAt(s_parts_0217f3b0, &param, 0x20, 0x70);
    drawSelectedCharaHp(BattleMenuPlayerControl::getSingleton()->activeChara_);
    drawBattleCancelButton();
}

THUMB void drawTacticsSelectMenu()
{
    drawMenuPartsPlain(s_parts_0217f260, 0);
    drawTacticsCommandButton();
    int tactics = 0;
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 3; i++) {
            int param = menu::MenuDataCommon::getTacticsName(tactics);
            drawMenuParts(s_parts_0217f298, &param, i * 0x40 + 0x24, j * 0x1e + 0x60, 1);
            tactics++;
        }
    }
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    int count = 0;
    int list[4] = {0};
    for (int i = 0; i < 4; i++) list[i] = 0;
    for (int i = 0; i < partyCount && count < 4; i++) {
        MenuStatusInfo::getPlayerIndex(i);
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(i);
        if (info.haveStatus_.isPlayer()) {
            list[count] = i;
            count++;
        }
    }
    int k;
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    if (chara == -1) {
        for (k = 0; k < count; k++) {
            status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(list[k]);
            int member = list[k];
            drawBattleMemberHpPercent(k * 0x40, 0x38, BattleMenuPlayerControl::getSingleton()->getPartyHP(member), &info);
        }
    }
    drawSelectedCharaHp(chara);
    drawBattleCancelButton();
}

THUMB void drawFormationMenu()
{
    drawMenuPartsPlain(s_parts_0217f228, 0);
    int param[2] = { 0xf51e9, 0xf51ea };
    drawMenuParts(s_parts_0217f2de, param, 0x18, 0x78, 1);
    drawFormationCommandButton();
    drawBattleCancelButton();
}

// not in the ROM (dead-stripped), keeps its list in .rodata
THUMB void drawFriendSelectMenu(int page, int maxPage, int player)
{
    int list[5] = {-1};
    for (int i = 0; i < 5; i++) list[i] = -1;
    drawBattleMemberSelectList(list, page, maxPage);
}

THUMB void drawFormationChangeMemberMenu(int page)
{
    int count;
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    MenuParts window[] = {
        { 0x01, 0x00, (short)0xf000, 0, 0x20, 0x70, 0xc0, 0x30 },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    drawMenuPartsPlain(window, 0);
    status::g_Party.setBattleModeCarriageOutside();
    count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) - status::g_Party.getBattleNpcCount();
    for (int i = 0; i < count; i++) {
        int x = i * 0x28 + 0x30;
        int index = MenuStatusInfo::getPlayerIndex(i);
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(i);
        drawMemberIcon(x, 0x70, index);
        drawBattleMemberConditionMarks(&info, x, 0x70);
    }
    drawActionPageWindow(chara, 0x38, 0x50, page);
    drawFormationCommandButton();
    drawSelectedCharaHp(chara);
    drawBattleCancelButton();
}

THUMB void drawFormationChangeTargetMenu(int* list, int count, int pageNo, int page)
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    drawBattleMemberSelectList(list, count, pageNo);
    drawFormationCommandButton();
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    int hp = BattleMenuPlayerControl::getSingleton()->getPartyHP(chara);
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(&info, hp, 0);
    int target = BattleMenuPlayerControl::getSingleton()->targetChara_;
    drawSelectedCharaHp(target);
    status::g_MenuStatusWork.ruidaMode_ = 0;
    drawActionPageWindow(target, 0, 0x50, page);
    drawCharaStatusWindow(target, 8, 0);
    drawBattleCancelButton();
}

THUMB void drawFormationAllMenu(int* list, int count, signed char* select, int selectCount, int page)
{
    int target = BattleMenuPlayerControl::getSingleton()->targetChara_;
    int show = 1;
    bool last = false;
    if (list[count - 1] == -1) {
        last = true;
    }
    if (target == count + selectCount - 1 && last) {
        show = false;
    }
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    status::g_MenuStatusWork.ruidaMode_ = 0;
    drawMenuFrame(0, 0x68, 0xe0, 0x58, -1, -1);
    if (show) {
        drawPartyListWindow((char*)select, target, page);
    } else {
        drawPartyListWindow((char*)select, -1, page);
    }
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (show) {
        drawCharaStatusWindow(target, 0, 0);
    }
    drawFormationMemberIcons(list, count);
    drawBattleCancelButton();
}

THUMB void drawPartyHpPercents()
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(i);
        drawBattleMemberHpPercent(i * 0x40, 0xa0, BattleMenuPlayerControl::getSingleton()->getPartyHP(i), &info);
    }
}

THUMB void drawEnemyTargetSelect(int group)
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(&info, BattleMenuPlayerControl::getSingleton()->getPartyHP(chara), 0);
    drawMonsterNamePlates(group);
    drawBattleCancelButton();
}

THUMB void drawPartyTargetSelect()
{
    drawMenuPartsPlain(s_parts_0217f43c, 0);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        drawBattleMemberStatusPanel(&MenuStatusInfo::getHaveStatusInfo(i), i);
    }
    drawBattleCancelButton();
}

THUMB void drawItemList(int* items, int count, int page)
{
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(BattleMenuPlayerControl::getSingleton()->activeChara_);
    int pageMax;
    int top;
    pageMax = (count - 1) / 6;
    int num = (count - 1) % 6 + 1;
    if (pageMax > page) {
        num = 6;
    }
    drawMenuPartsPlain(s_parts_0217f3da, 0);
    top = page * 6;
    for (int i = 0; i < num; i++) {
        int x = i % 2;
        int y = i / 2;
        x = x * 120 + 20;
        y = y * 32;
        drawBattleItemEntry(x, y, items[top + i], info.haveItem_.isEquipment(i + top));
    }
    drawBattlePageNumber(0xd8, 0x80, pageMax, page, 0);
    drawBattleHelpMessage(8, 0x78, status::UseItem::getMenuMessage(BattleMenuPlayerControl::getSingleton()->getPlayerItemId()));
    drawBattleCancelButton();
}

THUMB void drawAttackCommandButton()
{
    drawBattleCommandIcon(0x10, 0x40, 0xa0, 0);
}

THUMB void drawMagicCommandHeader()
{
    int useMp;
    status::HaveStatusInfo* info;
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    info = &MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(info, BattleMenuPlayerControl::getSingleton()->getPartyHP(chara), 0);
    if (BattleMenuPlayerControl::getSingleton()->getSpecialFlag(chara)) {
        drawBattleCommandIcon(0x100, 0x40, 0xa0, 0);
    } else {
        drawBattleCommandIcon(0x20, 0x40, 0xa0, 0);
    }
    useMp = status::UseAction::getUseMp(info->haveAction_.getAction(BattleMenuPlayerControl::getSingleton()->activeMagic_));
    if (useMp == 0xff) {
        useMp = info->getMp();
        if (useMp == 0) {
            useMp = 1;
        }
    } else if (useMp == 1000) {
        useMp = info->getMp();
    } else {
        useMp = info->getJobUseMp(useMp);
    }
    drawBattleMpCost(info->getMp(), useMp);
}

THUMB void drawItemCommandHeader()
{
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleActiveMember(&info, BattleMenuPlayerControl::getSingleton()->getPartyHP(chara), 0);
    drawBattleCommandIcon(0x40, 0x40, 0xa0, 0);
}

THUMB void drawTacticsCommandButton()
{
    drawBattleCommandIcon(4, 0x40, 0xa0, 0);
}

THUMB void drawFormationCommandButton()
{
    drawBattleCommandIcon(2, 0x40, 0xa0, 0);
}

THUMB void drawFormationMemberIcons(int* list, int count)
{
    drawMenuFrame(0, 0x68, 0xe0, 0x58, -1, -1);
    for (int i = 0; i < count; i++) {
        int x = (i % 5) * 0x28 + 0x10;
        int y = (i / 5) * 0x28 + 0x68;
        if (*list != -1) {
            status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(*list);
            drawMemberIcon(x, y, MenuStatusInfo::getPlayerIndex(*list));
            drawBattleMemberConditionMarks(&info, x, y);
        } else {
            drawMemberIcon(x, y, -1);
        }
        list++;
    }
}

THUMB void drawSelectedCharaHp(int chara)
{
    if (chara == -1) {
        char text[0x200];
        TextAPI::extractText(text, 0x200, 0x50000000, 0x212);
        int param = (int)text;
        drawMenuParts(s_parts_0217f2b4, &param, 0x88, 0xa0, 1);
        return;
    }
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(chara);
    drawBattleMemberHpPercent(0x88, 0xa0, info.getHp(), &info);
}

THUMB void drawMemberIcon(int x, int y, int index)
{
    int inParty = 0;
    int found = 0;
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (index == MenuStatusInfo::getPlayerIndex(i)) {
            if (i < MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT)) {
                inParty = 1;
            }
            found = i;
        }
    }
    status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(found);
    int param[2];
    param[0] = info.getIconIndex();
    param[1] = found + 1;
    if (index == -1) {
        param[0] = 0x14;
        drawMenuPartsAt(s_parts_0217f386, param, x, y);
        return;
    }
    if (inParty) {
        drawMenuPartsIndexAt(s_parts_0217f404, param, x, y, BattleDrawParts_getStatusColor(info));
        return;
    }
    drawMenuPartsAt(s_parts_0217f332, param, x, y);
}

THUMB void drawBattleHistory(int chara)
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo& info = MenuStatusInfo::getHaveStatusInfo(i);
        int hp = info.getHp();
        drawBattleTopStatusWindow(&info, hp, info.getMp(), info.haveStatus_.level_, i);
        int first = BattleMenuPlayerControl::getSingleton()->historyData_[i].firstHistory;
        int second = BattleMenuPlayerControl::getSingleton()->historyData_[i].secondHistory;
        drawBattleActionHistory(i, first, second, BattleMenuPlayerControl::getSingleton()->getHPColor(i));
        if (i != chara) {
            drawBattleMemberIconInSlot(i * 0x40 + 8, 0x4a, info.getIconIndex(), i);
        }
    }
    resetMenuDrawOffset();
    drawMenuPartsPlain(s_parts_0217f1f0, 0);
}

// not in the ROM (dead-stripped), keeps its parts lists
THUMB void drawCharaBattleSpellList(int* actions, int count, int chara)
{
    int message = 0xe000001b;
    drawMenuPartsColored(s_parts_0217f474, &message, 0);
    for (int i = 0; i < count; i++) {
        int param = actions[i] + 0x70000000;
        drawMenuParts(s_parts_0217f20c, &param, (i % 2) * 120 + 16, (i / 2) * 16 + 36, 0);
    }
}
