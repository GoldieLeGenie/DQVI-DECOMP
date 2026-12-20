#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinBuy.hpp"
#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

inline void MaterielMenuSaleCoinBuy::menuExecute()
{
}

void MaterielMenuSaleCoinBuy::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
}

void MaterielMenuSaleCoinBuy::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawCoinSaleroomScreen(coin_, 0);
}

void MaterielMenuSaleCoinBuy::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (!messageUpdata()) {
        buyCoinMessage();
    }
}

bool MaterielMenuSaleCoinBuy::messageUpdata()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            close();
            gMaterielMenuSaleCoinRoot.open();
            gMaterielMenuSaleCoinRoot.setMode(MaterielMenuSaleCoinRoot::MODE_BACK);
        }
        return true;
    }
    return false;
}

void MaterielMenuSaleCoinBuy::buyCoinMessage()
{
    int totalGold;
    int coin = coin_;
    if (coin + MenuStatusInfo::getCoin() > 9999999) {
        int maxToken = 9999999 - MenuStatusInfo::getCoin();
        TextAPI::setMACRO0(0x38, 0xf0000000, maxToken);
        showMessage(9, 0);
        mode_ = MODE_OVER;
        return;
    }
    totalGold = coin_ * 20;
    TextAPI::setMACRO0(0x49, 0xf0000000, coin);
    TextAPI::setMACRO0(0x46, 0xf0000000, totalGold);
    showMessage(7, 8);
    gTownMenu_MESSAGE.setYesNo();
    mode_ = MODE_BUY;
}

void MaterielMenuSaleCoinBuy::selectYes()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case MODE_LACKING:
            close();
            gMaterielMenuSaleCoinRoot.open();
            gMaterielMenuSaleCoinRoot.setMode(MaterielMenuSaleCoinRoot::MODE_BACK);
            break;
        case MODE_OVER: {
            int maxToken = 9999999 - MenuStatusInfo::getCoin();
            int tokenGold = maxToken * 20;
            TextAPI::setMACRO0(0x38, 0xf0000000, maxToken);
            TextAPI::setMACRO0(0x43, 0xf0000000, tokenGold);
            showMessage(10, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_BUY;
            break;
        }
        case MODE_BUY:
            getCasinoCoin();
            break;
        case MODE_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuSaleCoinBuy);
            break;
    }
}

void MaterielMenuSaleCoinBuy::getCasinoCoin()
{
    unsigned int nowCoin = MenuStatusInfo::getCoin();
    if (nowCoin + coin_ > 9999999) {
        MenuStatusInfo::setGold(MenuStatusInfo::getGold() - (9999999 - nowCoin) * 20);
        MenuStatusInfo::setCoin(9999999);
    } else {
        MenuStatusInfo::setGold(MenuStatusInfo::getGold() - coin_ * 20);
        MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() + coin_);
    }
    showMessage(11, 0);
    mode_ = MODE_END;
}

void MaterielMenuSaleCoinBuy::showMessage(int index1, int index2)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
}

}
