#include "ov018/materielmenu/bank/MaterielMenu_BANK_ROOT.hpp"
#include "ov018/materielmenu/bank/MaterielMenu_BANK_DRAW.hpp"
#include "ov018/materielmenu/bank/MaterielMenu_BANK_PUTIN.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::MaterielMenuMessage;

void MaterielMenu_BANK_ROOT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    m_state = ROOT_START;
    gTownMenu_MESSAGE.openMessageForTALK();
    if (!status::g_Story.isUseBank()) {
        status::g_Story.setUseBank(true);
        for (int i = 0; i < 3; i++) {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(i + 1));
        }
        lastMessage_ = 4;
    } else if (MenuStatusInfo::getBank() == 0) {
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(5));
        lastMessage_ = 6;
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, MenuStatusInfo::getBank());
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(5));
        lastMessage_ = 7;
    }
    gTownMenu_MESSAGE.setMessageLastCursor(true);
}

void MaterielMenu_BANK_ROOT::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menu::MenuTemplate_materiel::MATERIEL_SHOP_ROOT(&menuItem_, menuItem_.active_);
}

void MaterielMenu_BANK_ROOT::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && m_state != ROOT_START) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawBankRootScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenu_BANK_ROOT::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (m_state == ROOT_START) {
                m_state = ROOT_MESSAGE;
                redraw_ = 1;
                return;
            }
            if (m_state == ROOT_MESSAGE) {
                navigator_.setup(1, 3, 3);
                int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
                if (result == 0) {
                    return;
                }
                if (result == 3) {
                    closeBank();
                }
                if (result == 2) {
                    gTownMenu_MESSAGE.close();
                    switch (menuItem_.active_) {
                        case 0:
                            gMaterielMenu_BANK_PUTIN.open();
                            close();
                            break;
                        case 1:
                            gMaterielMenu_BANK_DRAW.open();
                            close();
                            break;
                        case 2:
                            closeBank();
                            break;
                    }
                }
                redraw_ = 1;
                return;
            }
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (m_state == ROOT_START) {
                TextAPI::setMACRO0(0x30, 0xf0000000, MenuStatusInfo::getBank());
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(lastMessage_));
                gTownMenu_MESSAGE.addMessageWAITKEY();
            }
            if (m_state == ROOT_SELECT) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_BANK_ROOT);
            }
        }
    }
}

void MaterielMenu_BANK_ROOT::closeBank()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    if (MenuStatusInfo::getBank() == 0) {
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(22));
    } else {
        TextAPI::setMACRO0(0x30, 0xf0000000, MenuStatusInfo::getBank());
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(21));
    }
    m_state = ROOT_SELECT;
}
