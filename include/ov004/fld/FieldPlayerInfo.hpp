#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace fld
{
    // DQ VI (iOS fld::FieldPlayerInfo): the player's field parameters (collision radius, speeds) and state
    struct FieldPlayerInfo {
        enum {
            FLAG_GET_ON_SHIP = 1,
            FLAG_DEFAULT_ACTION = 2,
        };

        static const int SEARCH_LEFT;
        static const int SEARCH_RIGHT;
        static const int SEARCH_TOP;
        static const int SEARCH_BOTTOM;

        // DQ VI (iOS): the default parameters copied by initialize
        static const dss::Fix32 walkR;
        static const dss::Fix32 shipR;
        static const dss::Fix32 carpetR;
        static const dss::Fix32 bedR;
        static const dss::Fix32 speed;
        static const dss::Fix32 xSpeed;
        static const dss::Fix32 ySpeed;
        static const dss::Fix32 vehicleSearchR;
        static const dss::Fix32 carpetSpeed;
        static const dss::Fix32 carpetXSpeed;
        static const dss::Fix32 carpetYSpeed;
        static const dss::Fix32 balSpeed;
        static const dss::Fix32 balXSpeed;
        static const dss::Fix32 balYSpeed;
        static const dss::Fix32 shipCollOffset;
        static const dss::Fix32 islandCollOffset;
        static const dss::Fix32 bubbleCollOffset;
        static const dss::Fix32 carpetCollOffset;
        static const dss::Fix32 bedCollOffset;

        dss::Fix32 walkR_;                      // 0x00
        dss::Fix32 shipR_;                      // 0x04 collision radius on the ship (field type 1)
        dss::Fix32 unkR_08;                     // 0x08 field type 2
        dss::Fix32 unkR_0c;                     // 0x0C field type 0
        dss::Fix32 carpetR_;                    // 0x10
        dss::Fix32 bedR_;                      // 0x14
        dss::Fix32 speed_;                      // 0x18
        dss::Fix32 xSpeed_;                     // 0x1C
        dss::Fix32 ySpeed_;                     // 0x20
        dss::Fix32 carpetSpeed_;                // 0x24
        dss::Fix32 carpetXSpeed_;               // 0x28
        dss::Fix32 carpetYSpeed_;               // 0x2C
        dss::Fix32 vehicleSearchR_;                      // 0x30
        dss::Fix32 balSpeed_;                   // 0x34
        dss::Fix32 balXSpeed_;                  // 0x38
        dss::Fix32 balYSpeed_;                  // 0x3C
        dss::Fix32 shipHeight_;                 // 0x40 field type 1
        dss::Fix32 unkHeight_44;                // 0x44 field type 0
        dss::Fix32 unkHeight_48;                // 0x48 field type 2
        dss::Fix32 carpetHeight_;               // 0x4C
        dss::Fix32 bedHeight_;                      // 0x50
        int vehicleSearchLock_;                             // 0x54
        int getOnShipLock_;                             // 0x58
        int getOffShip_;                             // 0x5C 1 once the party left the ship
        int pegasusCall_;                             // 0x60
        dss::Flag flag_;                        // 0x64
        int rideType_;                             // 0x68 where the player stands (1: ship...)

        dss::Fix32 getWalkR() { return walkR_; }
        dss::Fix32 getShipR() { return shipR_; }
        dss::Fix32 getBubbleR() { return unkR_08; }
        dss::Fix32 getIslandR() { return unkR_0c; }
        dss::Fix32 getCarpetR() { return carpetR_; }
        dss::Fix32 getBedR() { return bedR_; }
        dss::Fix32 getSpeed() { return speed_; }
        dss::Fix32 getXSpeed() { return xSpeed_; }
        dss::Fix32 getYSpeed() { return ySpeed_; }
        dss::Fix32 getCarpetSpeed() { return carpetSpeed_; }
        dss::Fix32 getCarpetXSpeed() { return carpetXSpeed_; }
        dss::Fix32 getCarpetYSpeed() { return carpetYSpeed_; }
        dss::Fix32 getBalSpeed() { return balSpeed_; }
        dss::Fix32 getBalXSpeed() { return balXSpeed_; }
        dss::Fix32 getBalYSpeed() { return balYSpeed_; }
        dss::Fix32 getShipHeight() { return shipHeight_; }
        dss::Fix32 getIslandHeight() { return unkHeight_44; }
        dss::Fix32 getBubbleHeight() { return unkHeight_48; }
        dss::Fix32 getCarpetHeight() { return carpetHeight_; }
        dss::Fix32 getBedHeight() { return bedHeight_; }
        void initialize();
        bool isGetOnShip();
        void setGetOnShip(bool flag);
        bool isDefaultAction();
        void setDefaultAction(bool flag);
    };

    extern FieldPlayerInfo g_FieldPlayerInfo;
} // namespace fld
