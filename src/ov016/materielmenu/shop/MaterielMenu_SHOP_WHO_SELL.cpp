#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHO_SELL.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_SELLITEM.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_SELLSACK.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_WHO_SELL::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    resetCaptureOffset();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = menu::MaterielMenuPlayerControl::getSingleton()->activeChara_;
    navigator_.setupBase();
    endMessage_ = 0;
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1;
}

void MaterielMenu_SHOP_WHO_SELL::menuExecute()
{
    menu::MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, charaCount_);
}

void MaterielMenu_SHOP_WHO_SELL::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() == false) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawPartyIcons(0, 1);
        drawCharaHpMp(menu::MaterielMenuPlayerControl::getSingleton()->activeChara_, 0x48, 0xa0);
        drawMoneyWindow(0x88, 0xa0, 0);
        drawSellPriceList(0);
        menuItem_.drawActive();
    }
}

void MaterielMenu_SHOP_WHO_SELL::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (endMessage_ != 0) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(endMessage_);
                gTownMenu_MESSAGE.addMessageWAITKEY();
                close();
                gMaterielMenu_SHOP_ROOT.open();
                gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
            }
        }
        return;
    }
    navigator_.setup(5, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = menuItem_.active_;
        int active = menuItem_.active_;
        control->activeFukuro_ = active == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) ? 1 : 0;
        if (result == 3) {
            close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().cancel());
            gTownMenu_MESSAGE.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
        }
        if (result == 2) {
            selectSeller();
        }
        redraw_ = 1;
    }
}

void MaterielMenu_SHOP_WHO_SELL::selectSeller()
{
    int fukuro = menu::MaterielMenuPlayerControl::getSingleton()->activeFukuro_;
    int count;
    if (fukuro == 1) {
        count = MenuStatusInfo::getFukuroItemCount();
    } else {
        count = MenuStatusInfo::getPlayerItemCount(menuItem_.active_);
    }
    if (count > 0) {
        close();
        if (fukuro == 1) {
            gMaterielMenu_SHOP_SELLSACK.open();
            return;
        }
        gMaterielMenu_SHOP_SELLITEM.open();
        return;
    }
    int mes[2] = {0, 0};
    for (int i = 0; i < 2; i++) {
        mes[i] = 0;
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    if (fukuro == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(menuItem_.active_));
    }
    MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().haveNoItem(fukuro, mes);
    gTownMenu_MESSAGE.addMessage(mes[0]);
    endMessage_ = mes[1];
}
