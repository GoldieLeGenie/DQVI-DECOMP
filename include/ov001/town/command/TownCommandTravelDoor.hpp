#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCommandTravelDoor): screen effect of the travel door, then the player action command
    struct TownCommandTravelDoor : args::CommandObject {
        int unused_04;                             // 0x04
        int effectEnd_;                         // 0x08

        TownCommandTravelDoor();
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };

    // DQ VI (iOS twn::TownCommandRiremito): Evac (Riremito) out of the town
    struct TownCommandRiremito : args::CommandObject {
        int phase_;                             // 0x04

        TownCommandRiremito();
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };
}
