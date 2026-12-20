#pragma once
#include <globaldefs.h>
#include "main/window/InputControl.hpp"

namespace window {
    // DQ VI (iOS MenuStateControl): opens the town menu or a materiel menu on the lower screen
    class MenuStateControl : public InputControl {
    public:
        int menuEnd_;                               // 0x08 set when the menu is closed
        int isMateriel_;                            // 0x0C 1: MaterielMenu_WINDOW_MANAGER window
        int townMenu_;                              // 0x10 town menu page opened by openMenu (0: root)
        int menuType_;                              // 0x14 materiel window type
        int keepState_;                             // 0x18 1: the stage and the characters are left running
        int animBack_;                              // 0x1C character animation flag to restore

        MenuStateControl();
        ~MenuStateControl();
        void setupTownMenu();
        void setupMaterielMenu(int type);
        virtual void setup();
        virtual void execute();
        void openMenu();
    };

    extern MenuStateControl gMenuStateControl;
}
