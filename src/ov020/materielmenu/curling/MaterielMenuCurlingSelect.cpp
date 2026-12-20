#include "ov020/materielmenu/curling/MaterielMenuCurling.hpp"

#pragma thumb on

namespace menu {

// commands of the slime curling
void MaterielMenuCurling::topMenuSelect()
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 4; i++) {
        menu[i].x = 10;
        menu[i].y = 10 + i * 15;
        menu[i].w = 8;
        menu[i].h = 8;
    }
    menuItem_.setMenuItem(menu, 1, 4, 4);
}

}
