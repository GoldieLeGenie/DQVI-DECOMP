#pragma once
#include <globaldefs.h>

namespace status {
    struct Status {
        static int flagShopInit;               // 

        static void initialize();
        static void initializeCharacter();
        static void setEventJob(int playerIndex, int eventJob, int job);
        static void setEventParty(unsigned int index);
        static void setEventFlag(unsigned int index);
        static void setFlagShopIndex(int index);
        static void setFlagShopExec();
        static void setSackWeapon(int index);
        static void setSackArmor(int index);
        static void setSackItem(int index);
    };

    extern int flagShopIndex;                   // 
}
