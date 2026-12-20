#include "ov018/materielmenu/bank/MaterielMenu_BANK_PUTIN.hpp"

#pragma thumb on

// digit selection of the bank amount, used by BANK_PUTIN and BANK_DRAW (DQ V MenuTemplate_materiel::MATERIEL_MONEY_SELECT)
void MaterielMenu_BANK_PUTIN::moneySelect(menu::MenuItem* menuitem, int active, int digit)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0xb8, 0x59, 0xa, 0xe},
        {1, 2, 0xc2, 0x59, 0xa, 0xe},
        {1, 2, 0xcc, 0x59, 0xa, 0xe},
        {1, 2, 0xd6, 0x59, 0xa, 0xe},
        {1, 2, 0xe0, 0x59, 0xa, 0xe},
        {1, 2, 0xea, 0x59, 0xa, 0xe},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 6, 1, digit);
    menuitem->active_ = active;
}
