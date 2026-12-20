#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMenuDraw.hpp"
#include "ov018/menu/MenuTemplate_battle.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

using menu::MenuStatusInfo;

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }
inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }
inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline bool status::HaveStatus::isBattleNpc() const { return playerType_ == TYPE_BATTLENPC || playerType_ == 6; }
inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}
inline void BattleMenuPlayerControl::setTargetChara(int target) { targetChara_ = target; }

THUMB void BattleMenu_ARRAY_ALL::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    gBattleMenuSub_HISTORY.close();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD, menu::MenuItem::CURSORTYPE_ACTIVE);
    cancelItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    orderCount_ = 0;
    listCount_ = 0;
    npcCount_ = 0;
    carriage_ = 0;
    for (int i = 0; i < 4; i++) {
        order_[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        list_[i] = -1;
    }
    navigator_.setupBase();
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::getHaveStatusInfo(i).getHaveStatus().isBattleNpc()) {
            npcCount_++;
        }
    }
    if (isCarriageUsable()) {
        count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    }
    for (int i = 0; i < count; i++) {
        if (!MenuStatusInfo::getHaveStatusInfo(i).getHaveStatus().isBattleNpc()) {
            list_[listCount_] = i;
            listCount_++;
        }
    }
    BattleMenuPlayerControl::getSingleton()->targetChara_ = 0;
    maxPage_ = MenuStatusInfo::getPlayerActionMaxPage(list_[0], MenuStatusInfo::USE_BATTLE);
    page_ = 0;
}

THUMB void BattleMenu_ARRAY_ALL::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    int count = getMemberCount() - (orderCount_ + npcCount_);
    if (carriage_ != 0) {
        count++;
    }
    navigator_.setup(5, 2, count);
    setupBattleArrayAll5x2(&menuItem_, menuItem_.active_, count);
    setupBattleCancel(&cancelItem_);
}

THUMB void BattleMenu_ARRAY_ALL::menuDraw()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        drawMemberList();
        drawTargetSpellList();
    }
}

THUMB void BattleMenu_ARRAY_ALL::drawMemberList()
{
    if (carriage_ != 0) {
        drawFormationAllMenu(list_, listCount_ + 1, order_, orderCount_ + npcCount_, page_);
    }
    else {
        drawFormationAllMenu(list_, listCount_, order_, orderCount_ + npcCount_, page_);
    }
    menuItem_.drawActive();
    cancelItem_.drawActive();
}

THUMB void BattleMenu_ARRAY_ALL::drawTargetSpellList()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    int chara = BattleMenuPlayerControl::getSingleton()->targetChara_;
    if (chara != getMemberCount()) {
        drawCharaSpellWindow(chara, page_, 0);
    }
}

THUMB void BattleMenu_ARRAY_ALL::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if ((unsigned int)(gTownMenu_MESSAGE.stat_ - 1) <= 1) {
            gTownMenu_MESSAGE.close();
        }
    }
    else {
        if (MenuUpdate_Assist::isCancel(cancelItem_)) {
            cancelItem_.result_ = 0;
            cancelItem_.lastresult_ = 0;
            if (orderCount_ == 0) {
                close();
                gBattleMenu_ARRAYMENU.open();
                gBattleMenu_ARRAYMENU.cursorPos_ = 1;
            }
            else {
                removeOrder();
                int chara = list_[menuItem_.active_];
                BattleMenuPlayerControl::getSingleton()->setTargetChara(chara);
                maxPage_ = MenuStatusInfo::getPlayerActionMaxPage(chara, MenuStatusInfo::USE_BATTLE);
                page_ = 0;
                if (orderCount_ == 0) {
                    carriage_ = 0;
                }
            }
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            redraw_ = 1;
            return;
        }
        MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
        int count = getMemberCount();
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        redraw_ = 1;
        if (result == 2) {
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            int active = menuItem_.active_;
            if (active == count - (orderCount_ + npcCount_) && orderCount_ != 0) {
                decideOrder();
                return;
            }
            addOrder(active);
            if (orderCount_ > 0 && isCarriageUsable()) {
                carriage_ = 1;
            }
            if (listCount_ == active) {
                active--;
                menuItem_.active_ = active;
            }
            int max = getMemberCount();
            if (max > 4) {
                max = 4;
            }
            if (max == orderCount_ + npcCount_) {
                decideOrder();
                return;
            }
            if (active == listCount_) {
                BattleMenuPlayerControl::getSingleton()->setTargetChara(count);
                return;
            }
            BattleMenuPlayerControl::getSingleton()->setTargetChara(list_[active]);
            maxPage_ = MenuStatusInfo::getPlayerActionMaxPage(list_[active], MenuStatusInfo::USE_BATTLE);
            page_ = 0;
            return;
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_RIGHT) {
            if (--page_ < 0) {
                page_ += maxPage_;
            }
            return;
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_DA) {
            if (++page_ >= maxPage_) {
                page_ -= maxPage_;
            }
            return;
        }
        int active = menuItem_.active_;
        if (active == listCount_) {
            BattleMenuPlayerControl::getSingleton()->setTargetChara(count);
            return;
        }
        BattleMenuPlayerControl::getSingleton()->setTargetChara(list_[active]);
        maxPage_ = MenuStatusInfo::getPlayerActionMaxPage(list_[active], MenuStatusInfo::USE_BATTLE);
        page_ = 0;
    }
}

THUMB void BattleMenu_ARRAY_ALL::changeParty()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < npcCount_; i++) {
        int num = 0;
        int found = 0;
        int chara = 0;
        for (int j = 0; j < count; j++) {
            if (MenuStatusInfo::isPlayerType(j, MenuStatusInfo::TYPE_NORMAL_NPC)) {
                if (i == num) {
                    found = 1;
                    chara = j;
                }
                num++;
            }
        }
        if (found) {
            order_[orderCount_ + i] = chara;
        }
    }
    MenuStatusInfo::reorder(order_[0], order_[1], order_[2], order_[3]);
    BattleMenuPlayerControl::getSingleton()->resetTargetGroup();
}

THUMB bool BattleMenu_ARRAY_ALL::isCarriageUsable()
{
    if (!MenuStatusInfo::isCarriageEnable()) {
        return false;
    }
    if (status::g_Party.getPlayerStatus(0).getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_CLOSEDOOR)) {
        return false;
    }
    return true;
}

THUMB int BattleMenu_ARRAY_ALL::getMemberCount()
{
    if (isCarriageUsable()) {
        return MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    }
    return MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
}

THUMB void BattleMenu_ARRAY_ALL::addOrder(int index)
{
    for (int i = 0; i < 4; i++) {
        if (order_[i] == -1) {
            order_[i] = list_[index];
            orderCount_++;
            list_[index] = -1;
            for (; index < listCount_; index++) {
                if (index + 1 < 8) {
                    list_[index] = list_[index + 1];
                    list_[index + 1] = -1;
                }
            }
            listCount_--;
            return;
        }
    }
}

THUMB void BattleMenu_ARRAY_ALL::removeOrder()
{
    int chara = -1;
    for (int i = 0; i < 4; i++) {
        int index = 3 - i;
        if (order_[index] != -1 && !MenuStatusInfo::getHaveStatusInfo(order_[index]).getHaveStatus().isBattleNpc()) {
            chara = order_[index];
            order_[index] = -1;
            if (--orderCount_ == 0) {
                carriage_ = 0;
            }
            break;
        }
    }
    for (int i = 0; i < listCount_; i++) {
        if (chara < list_[i]) {
            int next = list_[i];
            list_[i] = chara;
            chara = next;
        }
    }
    list_[listCount_] = chara;
    listCount_++;
}

THUMB void BattleMenu_ARRAY_ALL::decideOrder()
{
    if (isOrderValid()) {
        changeParty();
        close();
        if (status::PartyStatusUtility::isPartyActionEnable()) {
            gBattleMenu_ROOT.open();
            gBattleMenu_ROOT.menuItem_.active_ = 0;
            return;
        }
        BattleMenuPlayerControl::getSingleton()->clear();
        BattleMenuJudge::getSingleton()->turnSetup();
        return;
    }
    gTownMenu_MESSAGE.openMessageForBATTLE();
    gTownMenu_MESSAGE.addMessage(0xc3915);
    gTownMenu_MESSAGE.setMessageLastCursor(false);
    removeOrder();
    menuItem_.active_ = 0;
    BattleMenuPlayerControl::getSingleton()->setTargetChara(list_[menuItem_.active_]);
}

THUMB int BattleMenu_ARRAY_ALL::isOrderValid()
{
    int result = 0;
    for (int i = 0; i < 4; i++) {
        int chara = order_[i];
        if (chara != -1 && !MenuStatusInfo::getHaveStatusInfo(chara).isDeath()
            && MenuStatusInfo::getHaveStatusInfo(chara).getHaveStatus().isPlayer()
            && !MenuStatusInfo::getHaveStatusInfo(chara).getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            result = 1;
        }
    }
    return result;
}
