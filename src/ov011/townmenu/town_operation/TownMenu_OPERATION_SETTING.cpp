#pragma ipa file
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_SETTING.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/OptionStatus.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

// cursor parts of the settings screen, defined in TownMenuSettingParts.cpp (the ROM loads them by symbol)
extern MenuParts g_TownMenuSettingParts[];

inline void menu::MenuItem::setSEenable(bool flag)
{
    enableSE_ = flag;
}

void TownMenu_OPERATION_SETTING::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
    battleItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    navigator_.setupBase();
    bgmItem_.setSEenable(false);
    seItem_.setSEenable(false);
    battleItem_.setSEenable(false);
    mode_ = 0;
    prevMode_ = 0;
    loadOptionValues();
}

void TownMenu_OPERATION_SETTING::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    townMenuBgmVolume(&bgmItem_, bgmItem_.active_);
    townMenuEffectVolume(&seItem_, seItem_.active_);
    townMenuBattleSpeed(&battleItem_, battleItem_.active_);
}

void TownMenu_OPERATION_SETTING::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawSettingScreen();
    drawSettingCursors();
    bgmItem_.drawActive();
    seItem_.drawActive();
    battleItem_.drawActive();
}

void TownMenu_OPERATION_SETTING::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    navigator_.setup(1, 1, 1);
    if (!updateSettingItem(&battleItem_, 0)) {
        return;
    }
    if (!updateSettingItem(&bgmItem_, 1)) {
        return;
    }
    if (!updateSettingItem(&seItem_, 2)) {
        return;
    }
    if (mode_ != prevMode_) {
        bool seEnable = false;
        switch (mode_) {
            case 1:
                bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
                seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                battleItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                break;
            case 2:
                bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
                battleItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                seEnable = true;
                break;
            case 0:
                bgmItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                seItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
                battleItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
                break;
        }
        bgmItem_.setSEenable(false);
        seItem_.setSEenable(seEnable);
        battleItem_.setSEenable(false);
        loadOptionValues();
        prevMode_ = mode_;
    }
}

void TownMenu_OPERATION_SETTING::loadOptionValues()
{
    bgmItem_.active_ = g_Option.getBgmVolume();
    seItem_.active_ = g_Option.getSeVolume();
    battleItem_.active_ = g_Option.getBattleSpeed();
}

bool TownMenu_OPERATION_SETTING::updateSettingItem(menu::MenuItem* menuItem, int mode)
{
    int result = MenuUpdate_Assist::menuSelect(*menuItem, navigator_);
    if (result != 0) {
        if (result == 1) {
            if (mode == 1) {
                mode_ = 1;
                g_Option.setBgmVolume(menuItem->active_);
            }
            if (mode == 2) {
                mode_ = 2;
                g_Option.setSeVolume(menuItem->active_);
            }
            if (mode == 0) {
                mode_ = 0;
                g_Option.setBattleSpeed(menuItem->active_);
            }
            redraw_ = 1;
        }
        if (result == 4) {
            if (mode == 1) {
                mode_ = 0;
            }
            if (mode == 2) {
                mode_ = 1;
            }
            if (mode == 0) {
                mode_ = 2;
            }
        }
        if (result == 5) {
            if (mode == 1) {
                mode_ = 2;
            }
            if (mode == 2) {
                mode_ = 0;
            }
            if (mode == 0) {
                mode_ = 1;
            }
        }
        if (result == 7) {
            menuItem->active_ = 4;
        }
        if (result == 6) {
            menuItem->active_ = 0;
        }
        if (result == 3) {
            close();
            gTownMenu_OPERATION_ROOT.open();
            return false;
        }
    }
    return true;
}

void TownMenu_OPERATION_SETTING::drawSettingCursors()
{
    g_TownMenuSettingParts[0].x_ = battleItem_.active_ * 0x18 + 0x6e;
    g_TownMenuSettingParts[1].x_ = bgmItem_.active_ * 0x18 + 0x6e;
    g_TownMenuSettingParts[2].x_ = seItem_.active_ * 0x18 + 0x6e;
    g_TownMenuSettingParts[3].x_ = 0xc;
    switch (mode_) {
        case 0:
            g_TownMenuSettingParts[3].y_ = 0x20;
            break;
        case 1:
            g_TownMenuSettingParts[3].y_ = 0x3c;
            break;
        case 2:
            g_TownMenuSettingParts[3].y_ = 0x4e;
            break;
    }
    drawMenuPartsPlain(g_TownMenuSettingParts, 0);
}
