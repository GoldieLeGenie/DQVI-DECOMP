#include "ov013/materielmenu/MaterielMenu_ARENA.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/dss/Pad.hpp"
#include "main/leveldata/ArenaParam.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/text/TextAPI.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

using menu::MenuStatusInfo;

inline short twn::TownPlayerManager::getPartyCharaIndex(int index)
{
    return ((short*)((char*)this + 0x1530))[index];
}

static inline unsigned short* getArenaParam(int index)
{
    return (unsigned short*)dq6::level::ArenaParam::binary_.getRecord(index, dq6::level::ArenaParam::addr_, dq6::level::ArenaParam::filename_, dq6::level::ArenaParam::loadSwitch_);
}

#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"

#pragma thumb on


void MaterielMenu_ARENA::menuSetup()
{
    setStatus(STATUS_ASK);
    if (status::g_SlimeArenaData.getWinningCount() == 15) {
        setStatus(STATUS_ASK_CHAMPION);
    }
    answer_ = 1;
    message_ = 1;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    rank_ = 0;
    paramIndex_ = 0;
}

void MaterielMenu_ARENA::menuExecute()
{
    if (status_ == STATUS_SELECT && message_ == 0) {
        menu::MenuTemplate_materiel::MATERIEL_ARENA_RANK(&menuItem_, menuItem_.active_);
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    }
}

void MaterielMenu_ARENA::menuDraw()
{
    switch (status_) {
    case STATUS_SELECT:
        drawArenaRankScreen();
        menuItem_.drawActive();
        break;
    case STATUS_EXPLAIN_WAIT:
        drawArenaExplainScreen();
        break;
    case STATUS_CHAMPION:
        drawArenaChampionScreen();
        break;
    case STATUS_ASK_AGAIN:
    case STATUS_WON:
    case STATUS_ASK_PAY:
    case STATUS_NO_GOLD:
    case STATUS_CANCEL:
    case STATUS_ENTER:
        drawArenaStatusScreen();
        break;
    }
}

void MaterielMenu_ARENA::menuUpdate()
{
    if (message_ != 0) {
        if (messageUpdate()) {
            statusUpdate();
        }
    } else {
        statusUpdate();
    }
}

bool MaterielMenu_ARENA::messageUpdate()
{
    int message;
    int message2 = 0;
    int cursor = 0;
    int yesNo = 0;
    int waitKey = 0;
    ui_MsgSndSet(0x33);
    if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
        message_ = 0;
        redraw_ = 1;
        return true;
    }
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            answer_ = 1;
            message_ = 0;
            redraw_ = 1;
            if (!gTownMenu_MESSAGE.isMessageWAITPROG()) {
                gTownMenu_MESSAGE.close();
            }
            return true;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            answer_ = 0;
            message_ = 0;
            redraw_ = 1;
            if (!gTownMenu_MESSAGE.isMessageWAITPROG()) {
                gTownMenu_MESSAGE.close();
            }
            return true;
        }
        return false;
    }
    int player = MenuStatusInfo::getPlayerIndex(menu::MaterielMenuPlayerControl::getSingleton()->activeChara_);
    switch (status_) {
    case STATUS_ASK:
        message = menu::MaterielMenuMessage::getMessageNo(0xb);
        yesNo = 1;
        cursor = 1;
        break;
    case STATUS_EXPLAIN:
        message = menu::MaterielMenuMessage::getMessageNo(0xc);
        message2 = menu::MaterielMenuMessage::getMessageNo(0xd);
        break;
    case STATUS_EXPLAIN_WAIT:
        message = menu::MaterielMenuMessage::getMessageNo(0x27);
        waitKey = 1;
        break;
    case STATUS_RULES:
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(0xe), menu::MaterielMenuMessage::getMessageNo(0xf), menu::MaterielMenuMessage::getMessageNo(0x10),
                                     menu::MaterielMenuMessage::getMessageNo(0x11), menu::MaterielMenuMessage::getMessageNo(0x12));
        return false;
    case STATUS_ASK_AGAIN:
        message = menu::MaterielMenuMessage::getMessageNo(0x14);
        yesNo = 1;
        break;
    case STATUS_WON:
        message = menu::MaterielMenuMessage::getMessageNo(0x15);
        break;
    case STATUS_ASK_PAY:
        TextAPI::setMACRO0(0xdc, 0xf0000000, getArenaParam(paramIndex_)[0]);
        message = menu::MaterielMenuMessage::getMessageNo(0x16);
        yesNo = 1;
        break;
    case STATUS_NO_GOLD:
        message = menu::MaterielMenuMessage::getMessageNo(0x17);
        message2 = menu::MaterielMenuMessage::getMessageNo(0x18);
        break;
    case STATUS_ENTER:
        TextAPI::setMACRO0(0xdd, 0x10000000, rank_ + 0xf5571);
        message = menu::MaterielMenuMessage::getMessageNo(0x19);
        TextAPI::setMACRO0(0xdb, 0x50000000, player);
        message2 = menu::MaterielMenuMessage::getMessageNo(0x1a);
        break;
    case STATUS_ASK_CHAMPION:
        message = menu::MaterielMenuMessage::getMessageNo(2);
        message2 = menu::MaterielMenuMessage::getMessageNo(9);
        yesNo = 1;
        waitKey = 1;
        break;
    case STATUS_BYE:
        message = menu::MaterielMenuMessage::getMessageNo(0xa);
        break;
    case STATUS_CANCEL:
        message = menu::MaterielMenuMessage::getMessageNo(6);
        break;
    case STATUS_SELECT:
        TextAPI::setMACRO0(0xdb, 0x50000000, player);
        message = menu::MaterielMenuMessage::getMessageNo(0x13);
        waitKey = 1;
        break;
    case STATUS_END:
        message_ = cursor;
        return true;
    default:
        message_ = 0;
        return true;
    }
    showMessage(message, message2, yesNo, waitKey, cursor);
    return false;
}

void MaterielMenu_ARENA::statusUpdate()
{
    int player = MenuStatusInfo::getPlayerIndex(menu::MaterielMenuPlayerControl::getSingleton()->activeChara_);
    switch (status_) {
    case STATUS_ASK:
        if (answer_) {
            setStatus(STATUS_EXPLAIN);
        } else {
            setStatus(STATUS_SELECT);
        }
        break;
    case STATUS_ASK_CHAMPION:
        if (answer_) {
            setStatus(STATUS_CHAMPION);
        } else {
            setStatus(STATUS_BYE);
        }
        break;
    case STATUS_EXPLAIN:
        setStatus(STATUS_EXPLAIN_WAIT);
        break;
    case STATUS_EXPLAIN_WAIT:
        if (gTownMenu_MESSAGE.isMessageWAITPROG() && (dss::g_Pad.edge() & 0xcf3)) {
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            setStatus(STATUS_RULES);
        }
        break;
    case STATUS_ASK_AGAIN:
        if (answer_) {
            setStatus(STATUS_ASK_PAY);
        } else {
            setStatus(STATUS_CANCEL);
        }
        break;
    case STATUS_RULES:
    case STATUS_WON:
        setStatus(STATUS_SELECT);
        break;
    case STATUS_ASK_PAY:
        if (answer_) {
            if (payEntry(rank_)) {
                setStatus(STATUS_ENTER);
            } else {
                setStatus(STATUS_NO_GOLD);
            }
        } else {
            setStatus(STATUS_CANCEL);
        }
        break;
    case STATUS_ENTER:
        g_AreaFlag.set(getArenaParam(paramIndex_)[1]);
        MenuStatusInfo::getHaveStatusInfo(MenuStatusInfo::getPlayerSortIndex(player)).recovery();
        status::g_SlimeArenaData.playerIndex_ = player;
        status::g_SlimeArenaData.savePartyArray();
        setupParty();
        closeWindow();
        break;
    case STATUS_CHAMPION:
        if (dss::g_Pad.edge() & 0xcf3) {
            setStatus(STATUS_BYE);
        }
        break;
    case STATUS_SELECT:
        selectUpdate();
        break;
    case STATUS_NO_GOLD:
    case STATUS_BYE:
    case STATUS_CANCEL:
    case STATUS_END:
        closeWindow();
        break;
    }
}

void MaterielMenu_ARENA::selectUpdate()
{
    menuItem_.execInput();
    int result = menuItem_.result_;
    menuItem_.result_ = 0;
    menuItem_.lastresult_ = 0;
    if (result) {
        int active = menuItem_.active_;
        redraw_ = 1;
        if (result == menu::MenuItem::MENUITEM_RESULT_CANCEL || result == menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL) {
            setStatus(STATUS_CANCEL);
        } else if (result == menu::MenuItem::MENUITEM_RESULT_OK) {
            rank_ = active;
            paramIndex_ = rank_ + 1;
            setStatus(getRankStatus(rank_));
        } else if (result == menu::MenuItem::MENUITEM_RESULT_UP) {
            menuItem_.active_ = 7;
        } else if (result == menu::MenuItem::MENUITEM_RESULT_DOWN) {
            menuItem_.active_ = 0;
        }
    }
}

int MaterielMenu_ARENA::getRankStatus(int rank)
{
    if (status::g_SlimeArenaData.isWinningFlag(rank)) {
        if (rank == 7) {
            return STATUS_WON;
        }
        if (status::g_SlimeArenaData.isWinningFlag(rank + 8)) {
            return STATUS_WON;
        }
        return STATUS_ASK_AGAIN;
    }
    return STATUS_ASK_PAY;
}

bool MaterielMenu_ARENA::payEntry(int rank)
{
    unsigned int price = getArenaParam(rank + 1)[0];
    unsigned int gold = MenuStatusInfo::getGold();
    if (price > gold) {
        return false;
    }
    MenuStatusInfo::setGold(gold - price);
    return true;
}

void MaterielMenu_ARENA::setStatus(int status)
{
    status_ = status;
    message_ = 1;
    if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
        gTownMenu_MESSAGE.clearMessageWAITPROG();
        gTownMenu_MESSAGE.close();
    }
}

void MaterielMenu_ARENA::closeWindow()
{
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_ARENA);
}

void MaterielMenu_ARENA::showMessage(int message, int message2, int yesNo, int waitKey, int cursor)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    if (status_ == STATUS_EXPLAIN_WAIT) {
        gTownMenu_MESSAGE.addMessageNOWAIT(message);
    } else {
        gTownMenu_MESSAGE.addMessage(message);
    }
    if (message2) {
        gTownMenu_MESSAGE.addMessage(message2);
    }
    if (status_ == STATUS_EXPLAIN) {
        gTownMenu_MESSAGE.setMessageLastCursor(true);
    }
    if (yesNo) {
        gTownMenu_MESSAGE.setYesNo(cursor);
    } else if (waitKey) {
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
}

void MaterielMenu_ARENA::setupParty()
{
    int player = MenuStatusInfo::getPlayerIndex(menu::MaterielMenuPlayerControl::getSingleton()->activeChara_);
    int draw = 0;
    int member = 0;
    int dead = 0;
    int i;
    for (i = 0; i < 4; i++) {
        status::g_SlimeArenaData.setPartyDraw(i, -1);
    }
    for (i = 0; i < 4; i++) {
        if (i >= MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT)) {
            break;
        }
        if (player == MenuStatusInfo::getPlayerIndex(i)) {
            member++;
        } else if (MenuStatusInfo::getHaveStatusInfo(i).isDeath()) {
            dead++;
        } else {
            status::g_SlimeArenaData.setPartyDraw(draw, twn::TownPlayerManager::getSingleton().getPartyCharaIndex(member));
            member++;
            draw++;
        }
    }
    for (i = 0; i < dead; i++) {
        status::g_SlimeArenaData.setPartyDraw(draw, twn::TownPlayerManager::getSingleton().getPartyCharaIndex(member));
        draw++;
    }
}
