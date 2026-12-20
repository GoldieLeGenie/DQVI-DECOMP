#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // name change shop: choice of the member to rename (code in ov019, instance in ov013)
    struct MaterielMenuChangeNameSelectChara : MenuBase {
        enum SELECTCHARA_MODE {
            MODE_SELECT = 0,
            MODE_EDIT = 1,                          // the name edit opens after the message
            MODE_PAY = 2,                           // asks for the fee
            MODE_NONE = 3,
            MODE_RESET_CHECK = 4,                   // asks before giving back the default name
            MODE_END = 5,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char charaList_[9];              // 0x8C
        signed char charaCount_;                // 0x95
        signed char mode_;                      // 0x96 SELECTCHARA_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void openMessage(int index1, int index2, int index3, int index4);
        void setTargetMacro();
        void getDefaultName(char* name);
        void charaSelect();                     // member grid (6x2)
    };

    extern MaterielMenuChangeNameSelectChara gMaterielMenuChangeNameSelectChara;
}
