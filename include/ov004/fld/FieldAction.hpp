#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

namespace fld
{
    struct FieldParty;
    struct FieldPartyDraw;

    // DQ VI (iOS fld::FieldActionBase): no members of its own, the moves work on statics
    struct FieldActionBase : cmn::ActionBase {
        static FieldPartyDraw* partyDraw_;
        static int move_;
        static FieldParty* party_;
        static dss::Fix32Vector3 positionN_;
        static dss::Fix32Vector3 moveVec_;
        static int collSE_;                     // defined with the actions: the bump sound plays again once the player moved

        void moveNormal(const dss::Fix32& speed, const dss::Fix32& xspeed, const dss::Fix32& yspeed);
        void endlessMove(dss::Fix32& rate1, dss::Fix32& rate2, short no);
    };

    // DQ VI (iOS fld::FieldActionWalk)
    struct FieldActionWalk : FieldActionBase {
        virtual void execute();
        virtual int search();
        virtual void setupAction();
    };
    // DQ VI (iOS fld::FieldActionShip): the party sails (ship of the field type, or the 0x1B menu action one)
    struct FieldActionShip : FieldActionBase {
        enum {
            SHIP_GET_ON = 1,
            SHIP_GET_OFF = 2,
            SHIP_MOVE = 3,
        };

        int state_;                             // 0x0C
        dss::Fix32Vector3 unused_10;               // 0x10
        dss::Fix32Vector3 getOffPos_;           // 0x1C
        int unused_28;                             // 0x28
        int getOffCount_;                       // 0x2C frames the player pushed against the shore
        int vehicleParam_;                             // 0x30
        int bgm_;                               // 0x34
        int prevRemote_;                        // 0x38
        dss::Fix32 height_;                     // 0x3C
        FieldVehicleBase* vehicle_;             // 0x40

        virtual void execute();
        virtual int search();
        virtual void setupAction();
        virtual void endAction();
        void shipMove();
        bool isGetOff();
        void setShipPosition();
        dss::Fix32 getCollR();
        dss::Fix32Vector3 getMoveVec(dss::Fix32 r);
    };
    // DQ VI (iOS fld::FieldActionRura): the party flies up (Zoom) or comes down
    struct FieldActionRura : FieldActionBase {
        enum {
            RURA_UP = 1,
            RURA_DOWN = 3,
        };

        static const dss::Fix32 ruraDownHeight;
        static const dss::Fix32 ruraUpHeight;
        static const dss::Fix32 ruraDownOffset;
        static const dss::Fix32 downSpeed;
        static const dss::Fix32 upSpeed;

        int count_;                             // 0x0C
        int effect_;                            // 0x10 trail effect while going up
        dss::Fix32Vector3 effectPos_;           // 0x14
        int mode_;                              // 0x20 0: up, 1: down, 2: end

        virtual void execute();
        virtual int search();
        virtual void setupAction();
    };

    // DQ VI (iOS fld::FieldActionCarpet): the party flies on the magic carpet
    struct FieldActionCarpet : FieldActionBase {
        enum {
            CARPET_START = 0,
            CARPET_RISE_UP = 1,
            CARPET_RISE_UP_END = 2,
            CARPET_MOVE = 3,
            CARPET_GET_DOWN = 4,
            CARPET_GET_DOWN_END = 5,
            CARPET_GET_OFF = 6,
        };

        int state_;                             // 0x0C
        int counter_;                           // 0x10
        int partyHeight_;                       // 0x14
        int carpetHeight_;                      // 0x18
        dss::Fix32Vector3 offset_;              // 0x1C
        FieldVehicleBase* vehicle_;             // 0x28

        FieldActionCarpet();
        virtual void execute();
        virtual int search();
        virtual void setupAction();
        virtual void endAction();
        void carpetMove();
        bool isGetOn();
        bool isGetOff();
    };
    // DQ VI (iOS fld::FieldActionPegasus)
    struct FieldActionPegasus : FieldActionBase {
        enum {
            PEGASUS_START = 0,
            PEGASUS_RISE_UP = 1,
            PEGASUS_MOVE = 2,
            PEGASUS_GET_DOWN = 3,
            PEGASUS_GET_OFF = 4,
            PEGASUS_WARP = 5,
            PEGASUS_LANDING_START = 6,
            PEGASUS_LANDING = 7,
        };

        static const dss::Fix32 moveRateNormal;
        static const dss::Fix32 moveRateXY;

        int state_;                             // 0x0C
        int counter_;                           // 0x10

        virtual void execute();
        virtual int search();
        virtual void setupAction();
        virtual void endAction();
        void setCarrierPos(dss::Fix32 height);
        void doragonMove(short dir);
        bool isGetOff();
    };

    // DQ VI (iOS fld::FieldActionBed): the flying bed
    struct FieldActionBed : FieldActionBase {
        enum {
            BED_START = 0,
            BED_RISE_UP = 1,
            BED_MOVE = 2,
            BED_GET_DOWN = 3,
            BED_GET_OFF = 4,
        };

        FieldVehicleBase* vehicle_;             // 0x0C
        int state_;                             // 0x10
        int counter_;                           // 0x14
        int bedHeight_;                         // 0x18
        int partyHeight_;                       // 0x1C

        FieldActionBed();
        virtual void execute();
        virtual int search();
        virtual void setupAction();
        virtual void endAction();
        void bedMove();
        bool isGetOff();
    };

    // DQ VI (iOS fld::FieldActionGoToSea): the ship dives to the sea floor
    struct FieldActionGoToSea : FieldActionBase {
        int end_;                               // 0x0C 1 once the party was moved to the sea floor
        int counter_;                           // 0x10
        int message_;                           // 0x14 1 while the first dive message is shown

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        bool isAnimEnd();
        bool execSound();
    };

    // DQ VI (iOS fld::FieldActionGoToDown): the ship goes down to the lower world
    struct FieldActionGoToDown : FieldActionBase {
        int end_;                               // 0x0C 1 once the party was moved to the lower world
        int counter_;                           // 0x10

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        bool isAnimEnd();
    };
} // namespace fld
