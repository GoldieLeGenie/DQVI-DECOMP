#pragma once
#include <globaldefs.h>
#include "ov019/commonmenu/MenuPlayerControl.hpp"

namespace menu {

// selection state shared by the materiel menus (shops, church, casino...)
struct MaterielMenuPlayerControl : MenuPlayerControl {
    int activeItemPage_;                        // 0x14
    int churchCommandNum_;                      // 0x18

    MaterielMenuPlayerControl();
    ~MaterielMenuPlayerControl();
    static MaterielMenuPlayerControl* getSingleton();
    void initialize();
    void setActiveItemPage(int active);
};

}  // namespace menu
