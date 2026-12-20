#pragma once
#include <globaldefs.h>
#include "main/cmn/PlayerAction.hpp"
#include "ov004/fld/FieldAction.hpp"

namespace fld {
    // DQ VI (iOS fld::FIELD_ACTION_TYPE): index of the action in the PlayerAction table
    enum FIELD_ACTION_TYPE {
        FIELD_ACTION_WALK = 0,
        FIELD_ACTION_SHIP = 1,
        FIELD_ACTION_RURA = 2,
        FIELD_ACTION_CARPET = 3,
        FIELD_ACTION_BED = 4,
        FIELD_ACTION_GO_TO_SEA = 5,
        FIELD_ACTION_GO_TO_DOWN = 6,
        FIELD_ACTION_PEGASUS = 7,
    };

    // DQ VI (iOS fld::FieldPlayer), 0x190 bytes
    struct FieldPlayer : cmn::PlayerAction {
        int moveType_;                                  // 0x08C FIELD_ACTION_TYPE
        FieldActionWalk walk_;                          // 0x090
        FieldActionShip ship_;                          // 0x09C
        FieldActionRura rura_;                          // 0x0E0
        FieldActionCarpet carpet_;                      // 0x104
        FieldActionPegasus pegasus_;                    // 0x130
        FieldActionBed bed_;                            // 0x144
        FieldActionGoToSea goToSea_;                    // 0x164
        FieldActionGoToDown goToDown_;                  // 0x17C

        FieldPlayer();
        ~FieldPlayer();
        void setup();
        void cleanup();
        void execute();
        bool update();
        int getMoveType();
        int getStartAction();
        int getNextAction(FIELD_ACTION_TYPE type);
        int getWalkNext();
        int getShipNext();
        int getRuraNext();
        int getCarpetNext();
        int getBedNext();
        int getPegasusNext();
        bool isGetOffVehicle();
        virtual void execCollision();
        virtual void execMove();
    };
}
