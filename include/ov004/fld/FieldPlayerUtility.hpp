#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace fld
{
    // DQ VI (iOS fld::FieldPlayerUtility): helpers about the player's vehicle and collision area
    struct FieldPlayerUtility {
        bool isCarpetGetOn();                   // 0x02138c8c
        bool isCarpetGetOff();                  // 0x02138cf4
        bool isBedGetOff();                     // 0x02138d04
        int getCollMoveType();                  // dq6::COLLMAP_TYPE of the current vehicle
        dss::Fix32Vector3 getCollOffset();      // offset of the collision center for the current vehicle
        dss::Fix32 getMoveCollR();
        void relocation();                      // 0x02138f84
        bool isGetOffToWalk(const dss::Fix32Vector3& pos);
    };

    extern FieldPlayerUtility g_FieldPlayerUtility;

    // DQ VI (iOS fld::FieldPlayerActionCheck): which action the player asks for
    struct FieldPlayerActionCheck {
        bool isActionBed();                     // 0x0213ba98
        bool isActionShip();                    // 0x0213bb30
        bool isActionCarpet();                  // 0x0213bd30
        bool isActionPegasus();                 // 0x0213bd44
        bool isActionRura();                    // 0x0213bd70
        bool isActionGoToFieldSea();            // 0x0213bd8c
        bool isActionGoToFieldDown();           // 0x0213bda0
    };

    extern FieldPlayerActionCheck g_FieldPlayerActionCheck;
} // namespace fld
