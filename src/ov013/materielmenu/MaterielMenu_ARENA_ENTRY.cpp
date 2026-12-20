#include "ov013/materielmenu/MaterielMenu_ARENA_ENTRY.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov013/materielmenu/MaterielMenu_ARENA.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/text/TextAPI.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

using menu::MenuStatusInfo;

#pragma thumb on


void MaterielMenu_ARENA_ENTRY::menuSetup()
{
    setStatus(STATUS_ASK);
    int win = status::g_SlimeArenaData.getWinningCount();
    if (status::g_SlimeArenaData.championIndex_ != 0) {
        setStatus(STATUS_ASK_CHAMPION);
        if (win == 15) {
            setStatus(STATUS_ALL_WON);
        }
    }
    answer_ = 0;
    message_ = 1;
    player_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    cursor_.setupBase();
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    count_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    ui_MsgSndSet(0x33);
}

void MaterielMenu_ARENA_ENTRY::menuExecute()
{
    if (status_ == STATUS_SELECT) {
        MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
        menu::MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, menuItem_.active_, count_, 0);
    }
}

void MaterielMenu_ARENA_ENTRY::menuDraw()
{
    if (status_ == STATUS_SELECT) {
        MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
        drawArenaParty();
        menuItem_.drawActive();
    }
}

void MaterielMenu_ARENA_ENTRY::menuUpdate()
{
    if (message_ != 0) {
        if (messageUpdate()) {
            statusUpdate();
        }
    } else {
        statusUpdate();
    }
}

bool MaterielMenu_ARENA_ENTRY::messageUpdate()
{
    int message = 0;
    int message2 = 0;
    int yesNo = 0;
    ui_MsgSndSet(0x33);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            answer_ = 1;
            message_ = 0;
            gTownMenu_MESSAGE.close();
            return true;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            answer_ = 0;
            message_ = 0;
            gTownMenu_MESSAGE.close();
            return true;
        }
        return false;
    }
    switch (status_) {
    case STATUS_ASK:
        message = menu::MaterielMenuMessage::getMessageNo(1);
        yesNo = 1;
        break;
    case STATUS_ASK_CHAMPION:
        message = menu::MaterielMenuMessage::getMessageNo(2);
        message2 = menu::MaterielMenuMessage::getMessageNo(3);
        yesNo = 1;
        break;
    case STATUS_END:
        message = menu::MaterielMenuMessage::getMessageNo(6);
        break;
    case STATUS_NO_MONSTER:
        message = menu::MaterielMenuMessage::getMessageNo(4);
        break;
    case STATUS_NOT_MONSTER:
        message = menu::MaterielMenuMessage::getMessageNo(7);
        break;
    case STATUS_APATHY:
        message = menu::MaterielMenuMessage::getMessageNo(0x23);
        break;
    case STATUS_DEAD:
        message = menu::MaterielMenuMessage::getMessageNo(8);
        TextAPI::setMACRO0(0x12, 0x50000000, player_);
        break;
    case STATUS_SELECT:
    case STATUS_ALL_WON:
        message_ = message;
        return true;
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(message);
    if (message2) {
        gTownMenu_MESSAGE.addMessage(message2);
    }
    if (yesNo) {
        gTownMenu_MESSAGE.setYesNo();
    }
    return false;
}

void MaterielMenu_ARENA_ENTRY::statusUpdate()
{
    switch (status_) {
    case STATUS_ASK:
    case STATUS_ASK_CHAMPION:
        if (answer_) {
            if (hasNoArenaMember()) {
                setStatus(STATUS_NO_MONSTER);
            } else {
                setStatus(STATUS_SELECT);
            }
        } else {
            setStatus(STATUS_END);
        }
        break;
    case STATUS_SELECT:
        selectUpdate();
        break;
    case STATUS_NO_MONSTER:
    case STATUS_END:
        closeWindow();
        break;
    case STATUS_ALL_WON:
        startArena();
        break;
    case STATUS_NOT_MONSTER:
    case STATUS_DEAD:
    case STATUS_APATHY:
        setStatus(STATUS_SELECT);
        break;
    }
}

void MaterielMenu_ARENA_ENTRY::selectUpdate()
{
    cursor_.setup(5, 1, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result) {
        int index = cursor_.getIndex(menuItem_.active_);
        menu::MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
        redraw_ = 1;
        if (result == 3) {
            setStatus(STATUS_END);
        } else if (result == 2) {
            if (isArenaMember(MenuStatusInfo::getPlayerIndex(index))) {
                if (MenuStatusInfo::isPlayerCondition(index, MenuStatusInfo::CONDITION_DEATH) == 0) {
                    if (status::HaveStatusInfo::apathy_) {
                        setStatus(STATUS_APATHY);
                    } else {
                        startArena();
                    }
                } else {
                    setStatus(STATUS_DEAD);
                    player_ = MenuStatusInfo::getPlayerIndex(index);
                }
            } else {
                setStatus(STATUS_NOT_MONSTER);
            }
        }
    }
}

void MaterielMenu_ARENA_ENTRY::setStatus(int status)
{
    status_ = status;
    message_ = 1;
}

bool MaterielMenu_ARENA_ENTRY::isArenaMember(int playerIndex)
{
    if (playerIndex == 9) {
        return true;
    }
    if (playerIndex > 0x16) {
        return true;
    }
    return false;
}

bool MaterielMenu_ARENA_ENTRY::hasNoArenaMember()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    bool result = true;
    for (int i = 0; i < count; i++) {
        if (!isArenaMember(MenuStatusInfo::getPlayerIndex(i)) && MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE)) {
            result = false;
            break;
        }
    }
    return result;
}

void MaterielMenu_ARENA_ENTRY::startArena()
{
    close();
    gMaterielMenu_ARENA.open();
}

void MaterielMenu_ARENA_ENTRY::closeWindow()
{
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_ARENA_ENTRY);
}
