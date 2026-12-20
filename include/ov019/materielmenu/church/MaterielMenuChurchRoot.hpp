#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/status/ShopList.hpp"

namespace menu {
    // church: save, omen, revival, antidote and quit (code in ov019, instance in ov013)
    struct MaterielMenuChurchRoot : MenuBase {
        static int sexType_;                    // 1: the priest is a man (message column)
        static int voiceType_;

        MenuItem menuItem_;                     // 0x1C
        int activeCommand_;                     // 0x80 -1: command list, 4: quitting, 6: back from the map change
        int unused_84;                             // 0x84
        int timeType_;                          // 0x88
        status::ShopList::ChurchType churchType_;   // 0x8C
        int commandNum_;                        // 0x90
        int firstFlag_;                         // 0x94
        int m_bOpen;                            // 0x98
        CursorMoveGridLoop navigator_;          // 0x9C

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        static void setupSexType();
        bool rootUpdate();
        bool commandUpdate();
        void selectEnd();
        void firstMessage();
        void oneMessage(int mes);
        static void setTalkSound();
    };

    extern MaterielMenuChurchRoot gMaterielMenuChurchRoot;
}
