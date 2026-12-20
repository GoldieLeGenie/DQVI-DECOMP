#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"

#pragma thumb on

namespace menu {

// command list of the tag mode
void MaterielMenuTagModeRoot::rootSelect()
{
    static MENUITEM_DATA menu[6] = {
        {1, 2, 0x10, 0x14, 0x80, 0x10},
        {1, 2, 0x10, 0x26, 0x80, 0x10},
        {1, 2, 0x10, 0x38, 0x80, 0x10},
        {1, 2, 0x10, 0x4a, 0x80, 0x10},
        {1, 2, 0x10, 0x5c, 0x80, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(menu, 1, 5, 5);
}

}
