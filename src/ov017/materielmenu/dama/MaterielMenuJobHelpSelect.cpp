#include "ov017/materielmenu/dama/MaterielMenuJobHelp.hpp"

#pragma thumb on

namespace menu {

// job list of the job explanations
void MaterielMenuJobHelp::jobSelect(MenuItem* menuitem, int active, int count)
{
    static MENUITEM_DATA menu[10] = {
        {1, 2, 0x0c, 0x08, 0x48, 0x10},
        {1, 2, 0x0c, 0x16, 0x48, 0x10},
        {1, 2, 0x0c, 0x24, 0x48, 0x10},
        {1, 2, 0x0c, 0x32, 0x48, 0x10},
        {1, 2, 0x0c, 0x40, 0x48, 0x10},
        {1, 2, 0x0c, 0x4e, 0x48, 0x10},
        {1, 2, 0x0c, 0x5c, 0x48, 0x10},
        {1, 2, 0x0c, 0x6a, 0x48, 0x10},
        {1, 2, 0x0c, 0x78, 0x48, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuitem->setMenuItem(menu, 1, 9, count);
    menuitem->active_ = active;
}

}
