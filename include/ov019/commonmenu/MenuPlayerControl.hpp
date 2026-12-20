#pragma once
#include <globaldefs.h>

namespace menu {

// selection state shared by the menus (base of the town/materiel menu player controls)
struct MenuPlayerControl {
    // DQ VI layout: DQ V's fields after the two fukuro flags (the iOS port names only the
    // constructor, setup and the destructor)
    int activeFukuro_;                          // 0x00
    int targetFukuro_;                          // 0x04
    short activeChara_;                         // 0x08
    short activeItem_;                          // 0x0A
    short targetChara_;                         // 0x0C
    short targetCharaPage_;                     // 0x0E not cleared by setup
    short activeMagic_;                         // 0x10
    char activeCharaPage_;                      // 0x12
    char activeMagicPage_;                      // 0x13 page of the town spell list

    MenuPlayerControl();
    ~MenuPlayerControl();
    void setup();
    void setActiveChara(short chara);
    void setActiveItem(short item);
    void setTargetChara(short target);
    void setTargetCharaPage(short page);
};

}  // namespace menu
