#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // church: experience needed by each member for the next level (code in ov019, instance in ov013)
    struct MaterielMenuChurchOmen : MenuBase {
        int expMessageCount_;                   // 0x1C
        int firstFlag_;                         // 0x20

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        bool rootUpdate();
        void selectNextExp();
        void oneMessage(int mes);
    };

    extern MaterielMenuChurchOmen gMaterielMenuChurchOmen;
}
