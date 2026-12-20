#include "ov018/materielmenu/salecoin/MaterielMenuSaleCoinRoot.hpp"

#pragma thumb on

namespace menu {

// digit selection of the coin amount (DQ V MenuTemplate_materiel::MATERIEL_COIN_SELECT)
void MaterielMenuSaleCoinRoot::coinSelect()
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0xb8, 0x09, 0xa, 0xe},
        {1, 2, 0xc2, 0x09, 0xa, 0xe},
        {1, 2, 0xcc, 0x09, 0xa, 0xe},
        {1, 2, 0xd6, 0x09, 0xa, 0xe},
        {1, 2, 0xe0, 0x09, 0xa, 0xe},
        {1, 2, 0xea, 0x09, 0xa, 0xe},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(menu, 6, 1, 6);
}

}
