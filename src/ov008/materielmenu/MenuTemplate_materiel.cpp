#pragma ipa file
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

// ov008 copy of the poker menu templates (the casino overlay links its own)
using menu::MenuTemplate_materiel;

THUMB void MenuTemplate_materiel::MATERIEL_POKER_SELECT_CARD(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[6] = {
        {1, 2, 0xc, 0x7a, 0x21, 0x10},
        {1, 2, 0x3c, 0x7a, 0x21, 0x10},
        {1, 2, 0x6c, 0x7a, 0x21, 0x10},
        {1, 2, 0x9c, 0x7a, 0x21, 0x10},
        {1, 2, 0xcc, 0x7a, 0x21, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 5, 1, 5);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_SELECT_DEAL(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0x6d, 0x90, 0x21, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 1, 1);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_BET_COIN(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[2] = {
        {1, 2, 0xf0, 0x18, 0x10, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 1, 2);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_POKER_HI_AND_LOW(menu::MenuItem* menuitem, int active)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0x68, 0x90, 0x20, 0x10},
        {1, 2, 0x68, 0xa8, 0x20, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 2, 2);
    menuitem->active_ = active;
}

THUMB void MenuTemplate_materiel::MATERIEL_GET_UPDOWN(menu::MenuItem* menuitem)
{
    static MENUITEM_DATA menu[3] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 1, 2);
}
