#include "ov013/materielmenu/MaterielMenu_RUIDA.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

using menu::MenuStatusInfo;

#pragma thumb on

void drawRuidaMemberScreen(int page);

void MaterielMenu_RUIDA::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    cursor_.setupBase();
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int waiting = status::g_MenuStatusWork.azukePlayer_;
    status::g_MenuStatusWork.pushByte(waiting);
    for (int i = 0; i < count; i++) {
        int index = MenuStatusInfo::getPlayerIndex(i);
        if (index != 1 && index != 5 && MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) != true
            && MenuStatusInfo::isPlayerType(i, MenuStatusInfo::PLAYER_TYPE(4)) != true) {
            status::g_MenuStatusWork.pushByte(index);
        }
    }
    count_ = status::g_MenuStatusWork.byteCount_;
    cursor_.setup(5, 1, count_);
    done_ = 0;
    if (status::PlayerDataAll::isRuidaFlag(waiting) == true) {
        status::PlayerData& player = status::PlayerDataAll::playerData_[waiting];
        player.baseStatus_.setHp(status::HaveStatusInfo::apathy_ ? (short)1 : player.baseStatus_.hpMax_);
        player.baseStatus_.setMp(status::HaveStatusInfo::apathy_ ? (short)0 : player.baseStatus_.mpMax_);
        player.setSleep(false);
        player.setPoison(false);
        player.setVenom(false);
    }
}

void MaterielMenu_RUIDA::menuExecute()
{
    int active = menuItem_.active_;
    menu::MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, active, cursor_.getCountInPage(), 0);
}

void MaterielMenu_RUIDA::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawRuidaMemberScreen(cursor_.getPageNo());
        menuItem_.drawActive();
    }
}

void MaterielMenu_RUIDA::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (done_ == 0) {
                int index = cursor_.getIndex(menuItem_.active_);
                int chosen = status::g_MenuStatusWork.bytes_[index];
                int alive = true;
                if (index != 0) {
                    int order[4] = { -1 };
                    for (int i = 0; i < 4; i++) {
                        order[i] = -1;
                    }
                    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
                    for (int i = 0; i < count; i++) {
                        order[i] = i;
                    }
                    int sort = MenuStatusInfo::getPlayerSortIndex(chosen);
                    alive = MenuStatusInfo::isPlayerCondition(sort, MenuStatusInfo::CONDITION_ALIVE);
                    int equip = 0;
                    int itemCount = MenuStatusInfo::getPlayerItemCount(sort);
                    for (int j = 0; j < itemCount; j++) {
                        if (MenuStatusInfo::isPlayerEquipItemIndex(sort, j) == true) {
                            equip++;
                        }
                    }
                    while (equip < MenuStatusInfo::getPlayerItemCount(sort)) {
                        MenuStatusInfo::addFukuroItem(MenuStatusInfo::getPlayerItemID(sort, equip), 1);
                        MenuStatusInfo::throwPlayerItem(sort, equip);
                    }
                    MenuStatusInfo::delPlayer(sort);
                    int waiting = status::g_MenuStatusWork.bytes_[0];
                    MenuStatusInfo::addPlayer(waiting);
                    status::PlayerDataAll::setRuidaFlag(waiting, false);
                    if (status::g_MenuStatusWork.eventMenuFlags_[2] == 1) {
                        MenuStatusInfo::reorder(order[0], order[1], order[2], order[3]);
                    }
                }
                status::PlayerDataAll::setRuidaFlag(chosen, true);
                int add = status::g_MenuStatusWork.azukePlayer_;
                cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
                talk.setAddPlayer(add);
                cmn::GameManager::getSingleton().resetParty();
                TextAPI::setMACRO0(0x12, 0x50000000, chosen);
                gTownMenu_MESSAGE.openMessageForMENU();
                if (alive == true) {
                    gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(0x27));
                } else {
                    gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(0x28));
                }
                done_ = 1;
            } else {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_RUIDA);
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
    } else {
        cursor_.setup(5, 1, count_);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
        if (result) {
            int index = cursor_.getIndex(menuItem_.active_);
            menu::MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
            if (result == 2) {
                TextAPI::setMACRO0(0x12, 0x50000000, status::g_MenuStatusWork.bytes_[index]);
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(0x26));
                gTownMenu_MESSAGE.setYesNo();
            }
            redraw_ = 1;
        }
    }
}
