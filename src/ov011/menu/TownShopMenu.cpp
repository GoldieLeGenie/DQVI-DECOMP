#include "main/menu/TownShopMenu.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"

#pragma thumb on

menu::TownShopMenu::TownShopMenu()
{
}

menu::TownShopMenu::~TownShopMenu()
{
}

void menu::TownShopMenu::menuSetup()
{
    setPage(0);
}

void menu::TownShopMenu::menuExecute()
{
}

void menu::TownShopMenu::menuDraw()
{
    if (type_ != -1) {
        drawTownShopScreen(type_);
    }
}

void menu::TownShopMenu::menuUpdate()
{
}

// DQ VI: each page is shown only when its bit of g_MenuStatusWork.bits_ is set
int menu::TownShopMenu::setPage(int page)
{
    switch (page) {
        case 0:
            if (status::g_MenuStatusWork.bits_.check(1 << 0) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_WEAPON)) {
                type_ = 0;
                redraw_ = 1;
                return true;
            }
        case 1:
            if (status::g_MenuStatusWork.bits_.check(1 << 1) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_PROTECTOR)) {
                type_ = 1;
                redraw_ = 1;
                return true;
            }
        case 2:
            if (status::g_MenuStatusWork.bits_.check(1 << 2) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_ITEM)) {
                type_ = 2;
                redraw_ = 1;
                return true;
            }
        case 3:
            if (status::g_MenuStatusWork.bits_.check(1 << 3) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_YOROZU)) {
                type_ = 3;
                redraw_ = 1;
                return true;
            }
        case 4:
            if (status::g_MenuStatusWork.bits_.check(1 << 4) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_WEAPON_SECOND)) {
                type_ = 4;
                redraw_ = 1;
                return true;
            }
        case 5:
            if (status::g_MenuStatusWork.bits_.check(1 << 5) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_PROTECTOR_SECOND)) {
                type_ = 5;
                redraw_ = 1;
                return true;
            }
        case 6:
            if (status::g_MenuStatusWork.bits_.check(1 << 6) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_ITEM_SECOND)) {
                type_ = 6;
                redraw_ = 1;
                return true;
            }
        case 7:
            if (status::g_MenuStatusWork.bits_.check(1 << 7) == true && status::g_Shop.getShopCount(status::ShopList::SHOP_YOROZU_SECOND)) {
                type_ = 7;
                redraw_ = 1;
                return true;
            }
    }
    type_ = -1;
    return false;
}

bool menu::TownShopMenu::nextPage()
{
    if (setPage(type_ + 1)) {
        return true;
    }
    return false;
}
