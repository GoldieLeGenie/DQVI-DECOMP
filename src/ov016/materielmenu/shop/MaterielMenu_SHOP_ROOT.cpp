#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_BUYMENU.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHO_SELL.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/global/Global.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_ROOT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getShopAction();
    navigator_.setupBase();
    menu::MaterielMenuPlayerControl::getSingleton()->initialize();
    MaterielMenu_SHOP_MANAGER::getSingleton()->resetItemQuantity();
    mode_ = SHOP_START;
    status::g_MenuStatusWork.bookingFlag_ = 0;
}

void MaterielMenu_SHOP_ROOT::menuExecute()
{
    menu::MenuTemplate_materiel::MATERIEL_SHOP_ROOT(&menuItem_, menuItem_.active_);
}

void MaterielMenu_SHOP_ROOT::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && mode_ != SHOP_MESWAIT) {
        drawShopRootScreen();
        menuItem_.drawActive();
        return;
    }
    if (gTownMenu_MESSAGE.isOpen() == true && mode_ != SHOP_MESWAIT) {
        drawShopScreen();
    }
}

void MaterielMenu_SHOP_ROOT::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
            if (mode_ == SHOP_MESWAIT) {
                redraw_ = 1;
                mode_ = SHOP_SELECT;
            }
            navigator_.setup(1, 3, 3);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result != 0) {
                menu::MaterielMenuShopMessage& message = MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage();
                if (result == 3) {
                    gTownMenu_MESSAGE.clearMessageWAITPROG();
                    MaterielMenu_SHOP_MANAGER::getSingleton()->setShopAction((char)menuItem_.active_);
                    showMessage(message.yameru());
                    mode_ = SHOP_NEXT;
                }
                if (result == 2) {
                    gTownMenu_MESSAGE.clearMessageWAITPROG();
                    switch (menuItem_.active_) {
                        case BUY_ITEM:
                            MaterielMenu_SHOP_MANAGER::getSingleton()->setShopAction(BUY_ITEM);
                            showMessage(message.buy());
                            gTownMenu_MESSAGE.setMessageLastCursor(true);
                            mode_ = SHOP_SELECT;
                            break;
                        case SELL_ITEM:
                            MaterielMenu_SHOP_MANAGER::getSingleton()->setShopAction(SELL_ITEM);
                            showMessage(message.sell());
                            gTownMenu_MESSAGE.setMessageLastCursor(true);
                            mode_ = SHOP_SELECT;
                            break;
                        case CANCEL_ITEM:
                            MaterielMenu_SHOP_MANAGER::getSingleton()->setShopAction(CANCEL_ITEM);
                            showMessage(message.yameru());
                            mode_ = SHOP_NEXT;
                            break;
                    }
                }
                redraw_ = 1;
            }
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            execConduct();
        }
        return;
    }
    if (mode_ == SHOP_START) {
        int idle = MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().idle();
        resetCaptureOffset();
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(idle);
        gTownMenu_MESSAGE.addMessageWAITKEY();
        mode_ = SHOP_MESWAIT;
        if (g_Global.nextMapNameId == 0x27b && g_AreaFlag.check(0x2c7) == true) {
            cmn::PartyTalk::getSingleton().resetPreMessage();
            cmn::PartyTalk::getSingleton().setPreMessageNo(idle);
        }
    }
}

void MaterielMenu_SHOP_ROOT::execConduct()
{
    if (mode_ == SHOP_SELECT) {
        close();
        if (menuItem_.active_ == BUY_ITEM) {
            gMaterielMenu_SHOP_BUYMENU.open();
        } else {
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
    }
    if (mode_ == SHOP_NEXT) {
        resetCaptureOffset();
        MaterielMenu_SHOP_MANAGER::getSingleton()->initialize();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_SHOP_ROOT);
    }
}

void MaterielMenu_SHOP_ROOT::showMessage(int mes)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes);
}

void MaterielMenu_SHOP_ROOT::drawShopScreen()
{
    int y = 0x10;
    switch (MaterielMenu_SHOP_MANAGER::getSingleton()->getShopAction()) {
        case 1:
            y = 0x28;
            break;
        case 2:
            y = 0x40;
            break;
    }
    drawCommandCursor(0xa4, y);
    drawShopRootScreen();
}
