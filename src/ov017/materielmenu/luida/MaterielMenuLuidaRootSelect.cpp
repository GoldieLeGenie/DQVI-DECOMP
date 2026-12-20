#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"

#pragma thumb on

namespace menu {

// command list of Luida's bar (DQ V MenuTemplate_materiel::MATERIEL_LUIDA_ROOT)
void MaterielMenuLuidaRoot::rootSelect()
{
    static MENUITEM_DATA menu[5] = {
        {1, 2, 0x9e, 0x0a, 0x58, 0x10},
        {1, 2, 0x9e, 0x22, 0x58, 0x10},
        {1, 2, 0x9e, 0x3a, 0x58, 0x10},
        {1, 2, 0x9e, 0x52, 0x58, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(menu, 1, 4, 4);
}

}
