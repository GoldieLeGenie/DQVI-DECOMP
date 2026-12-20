#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // name change shop: edit of the new name and its checks (code in ov019, instance in ov013)
    struct MaterielMenuChangeNameEdit : MenuBase {
        enum EDIT_MODE {
            MODE_EDIT = 0,                          // the name edit reopens
            MODE_RETRY = 1,                         // the name is refused
            MODE_RETURN = 2,
            MODE_CHECK_3 = 3,
            MODE_REPEAT = 4,                        // repeated characters
            MODE_REPEAT_CHECK = 5,
            MODE_CONFIRM = 6,
            MODE_PARTY_NAME = 7,                    // the name of another member
            MODE_SAVE_CHECK = 8,
            MODE_SAVE = 9,
        };

        signed char mode_;                      // 0x1C EDIT_MODE
        signed char playerIndex_;               // 0x1D 0: the bag

        virtual void menuSetup();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void setTargetMacro();
        void openMessage(int index1, int index2, int index3);
    };

    extern MaterielMenuChangeNameEdit gMaterielMenuChangeNameEdit;
}
