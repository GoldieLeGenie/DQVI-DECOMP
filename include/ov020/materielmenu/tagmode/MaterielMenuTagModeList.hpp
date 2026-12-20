#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: composition of a dream, three words then the actor (code in ov020, instance in ov013)
    struct MaterielMenuTagModeList : MenuBase {
        enum LIST_TYPE {
            TYPE_WORD3 = 0,                         // DreamBase 0x09
            TYPE_WORD1 = 1,                         // DreamBase 0x0A (first list)
            TYPE_WORD2 = 2,                         // DreamBase 0x0B
            TYPE_ACTOR = 3,                         // DreamBase 0x0C
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int type_;                              // 0x8C LIST_TYPE
        int mode_;                              // 0x90 message step

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void back(int step);
        void selectYes();
        void selectNo();
        bool isTagMode();
        void listSelect(MenuItem* menuitem, int active, int count);   // 2x4 grid, also used by the place lists
    };

    extern MaterielMenuTagModeList gMaterielMenuTagModeList;
}
