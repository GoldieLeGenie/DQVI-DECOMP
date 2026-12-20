#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinRoot.hpp"
#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinBuy.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuSaleCoinRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_UP);
    menuItem_.active_ = 5;
    navigator_.setupBase();
    mode_ = MODE_FIRST;
    blink_ = 0;
    blinkCount_ = 0;
    coin_ = 0;
    coinMax_ = (int)MenuStatusInfo::getGold() / 20;
}

void MaterielMenuSaleCoinRoot::menuExecute()
{
    coinSelect();
}

void MaterielMenuSaleCoinRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawCoinSaleroomScreen(coin_, 1);
        if (blink_) {
            if (blinkCount_ > 15) {
                menuItem_.drawActive();
            }
            if (blinkCount_ == 0 || blinkCount_ == 16) {
                redraw_ = 1;
            }
            blinkCount_++;
            if (blinkCount_ > 30) {
                blinkCount_ = 0;
            }
        } else {
            menuItem_.drawActive();
        }
    }
}

void MaterielMenuSaleCoinRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (!messageUpdata()) {
        buyCoinUpdata();
    }
}

bool MaterielMenuSaleCoinRoot::messageUpdata()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (MenuStatusInfo::getCoin() == 9999999) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuSaleCoinRoot);
                return true;
            }
        }
        return false;
    }
    switch (mode_) {
        case MODE_FIRST:
            if (MenuStatusInfo::getCoin() == 9999999) {
                showMessage(1, 2, 3);
                mode_ = MODE_END;
            } else {
                TextAPI::setMACRO0(0x2a, 0xf0000000, MenuStatusInfo::getCoin());
                showMessage(1, 4, 5);
                gTownMenu_MESSAGE.addMessageWAITKEY();
                blink_ = 1;
            }
            break;
        case MODE_BACK:
            TextAPI::setMACRO0(0x2a, 0xf0000000, MenuStatusInfo::getCoin());
            showMessage(4, 5, 0);
            gTownMenu_MESSAGE.addMessageWAITKEY();
            blink_ = 1;
            break;
        case MODE_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuSaleCoinRoot);
            return true;
    }
    return false;
}

void MaterielMenuSaleCoinRoot::buyCoinUpdata()
{
    if (gTownMenu_MESSAGE.isOpen() != true || gTownMenu_MESSAGE.isMessageWAITPROG() != true) {
        return;
    }
    if (mode_ <= MODE_BACK) {
        redraw_ = 1;
        mode_ = MODE_SELECT;
        return;
    }
    int price = 0;
    switch (menuItem_.active_) {
        case 0:
            price = 100000;
            break;
        case 1:
            price = 10000;
            break;
        case 2:
            price = 1000;
            break;
        case 3:
            price = 100;
            break;
        case 4:
            price = 10;
            break;
        case 5:
            price = 1;
            break;
    }
    navigator_.setup(6, 1, 6);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        showMessage(12, 0, 0);
        mode_ = MODE_END;
    }
    if (result == 2) {
        if (coin_ == 0) {
            showMessage(12, 0, 0);
            mode_ = MODE_END;
        } else {
            gTownMenu_MESSAGE.close();
            close();
            gMaterielMenuSaleCoinBuy.coin_ = coin_;
            gMaterielMenuSaleCoinBuy.open();
        }
    }
    if (result == 4) {
        coin_ += price;
        if (coin_ > coinMax_) {
            coin_ = coinMax_;
        }
        if (coin_ > 99999) {
            coin_ = 99999;
        }
    }
    if (result == 5) {
        coin_ -= price;
        if (coin_ < 0) {
            coin_ = 0;
        }
    }
    if (result == 7) {
        menuItem_.active_ = 1;
    }
    if (menuItem_.active_ == 0) {
        menuItem_.active_ = 5;
    }
    redraw_ = 1;
}

void MaterielMenuSaleCoinRoot::showMessage(int index1, int index2, int index3)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    int mes3 = MaterielMenuMessage::getMessageNo(index3);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
}

}
