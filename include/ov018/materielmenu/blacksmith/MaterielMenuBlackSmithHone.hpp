#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // DQ VI (iOS name): the blacksmith hones the chosen item into its better version (code in ov018, instance in ov013)
    struct MaterielMenuBlackSmithHone : MenuBase {
        int showMoney_;                         // 0x1C
        short item_;                            // 0x20 item to hone
        short smithItem_;                       // 0x22 item it becomes
        char mode_;                             // 0x24
        unsigned char timer_;                   // 0x25 hammering sound frames

        virtual void menuSetup();
        virtual void menuDraw();
        virtual void menuUpdate();
        void openMessage(int index1, int index2, int index3, int index4, int index5, int index6);
        int isTemperedItem();
        void smithItem();
    };

    extern MaterielMenuBlackSmithHone gMaterielMenuBlackSmithHone;
}
