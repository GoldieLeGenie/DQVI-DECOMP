#include "ov020/materielmenu/curling/MaterielMenuCurling.hpp"

#pragma thumb on

namespace menu {

// stages of the slime curling
void MaterielMenuCurling::stageSelect(int count)
{
    static MENUITEM_DATA menu[7] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };
    for (int i = 0; i < 6; i++) {
        menu[i].x = 10;
        menu[i].y = 10 + i * 15;
        menu[i].w = 8;
        menu[i].h = 8;
    }
    stageItem_.setMenuItem(menu, 1, 6, count);
}

}
