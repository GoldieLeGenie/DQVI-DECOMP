#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Luida's bar: command menu (leave a member, add one, list, quit) (code in ov017, instance in ov013)
    struct MaterielMenuLuidaRoot : MenuBase {
        enum ROOT_MODE {
            MODE_START = 0,
            MODE_OPEN_DRAW = 1,
            MODE_OPEN = 2,
            MODE_SELECT = 3,
            MODE_CHANGE_MENU = 4,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int isOpenSubmenu_;                     // 0x8C
        signed char mode_;                      // 0x90 ROOT_MODE
        signed char active_;                    // 0x91 command selected when the menu opens

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectKuwaeru();
        void selectList();
        void selectYameru();
        void openMessage(int mes1, int mes2);
        void rootSelect();                      // DQ V MenuTemplate_materiel::MATERIEL_LUIDA_ROOT
    };

    extern MaterielMenuLuidaRoot gMaterielMenuLuidaRoot;
}
