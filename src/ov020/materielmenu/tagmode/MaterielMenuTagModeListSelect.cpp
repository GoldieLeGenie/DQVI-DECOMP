#include "ov020/materielmenu/tagmode/MaterielMenuTagModeList.hpp"

#pragma thumb on

namespace menu {

// 2x4 grid of the tag mode lists
void MaterielMenuTagModeList::listSelect(MenuItem* menuitem, int active, int count)
{
    static MENUITEM_DATA menu[9] = {
        {1, 2, 0x10, 0x5c, 0x60, 0x10},
        {1, 2, 0x88, 0x5c, 0x60, 0x10},
        {1, 2, 0x10, 0x74, 0x60, 0x10},
        {1, 2, 0x88, 0x74, 0x60, 0x10},
        {1, 2, 0x10, 0x8c, 0x60, 0x10},
        {1, 2, 0x88, 0x8c, 0x60, 0x10},
        {1, 2, 0x10, 0xa4, 0x60, 0x10},
        {1, 2, 0x88, 0xa4, 0x60, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 2, 4, count);
    menuitem->active_ = active;
}

}
