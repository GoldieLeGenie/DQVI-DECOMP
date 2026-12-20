#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingEntityData.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): reaction of an entity hit by the stone
    struct CurlingBehavior {
        // vtable                               // 0x00

        CurlingBehavior();
        ~CurlingBehavior();
        virtual void setup(int type, CurlingEntityData* data);
        virtual void cleanup();
        virtual void exec(CurlingEntityData* data) = 0;
        virtual bool isEnd();
    };

    struct CurlingMonsterAction : CurlingBehavior {
        CurlingMonsterAction();
        ~CurlingMonsterAction();
        virtual void exec(CurlingEntityData* data);
        bool bakudaniwaReaction();
        bool pinMonsterReaction(CurlingEntityData* data, dss::Fix32 power);
        bool attackMonsterReaction(dss::Fix32 power);
        bool magicMonsterReaction(int type, int level);
    };

    struct CurlingWallAction : CurlingBehavior {
        CurlingWallAction();
        ~CurlingWallAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingCliffAction : CurlingBehavior {
        CurlingCliffAction();
        ~CurlingCliffAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingEraseAction : CurlingBehavior {
        CurlingEraseAction();
        ~CurlingEraseAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingAccelerateAction : CurlingBehavior {
        CurlingAccelerateAction();
        ~CurlingAccelerateAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingEquipAction : CurlingBehavior {
        CurlingEquipAction();
        ~CurlingEquipAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingMagicAction : CurlingBehavior {
        CurlingMagicAction();
        ~CurlingMagicAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingDefaultMove : CurlingBehavior {
        CurlingDefaultMove();
        ~CurlingDefaultMove();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingShuttleMove : CurlingBehavior {
        CurlingShuttleMove();
        ~CurlingShuttleMove();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingStoneMove : CurlingBehavior {
        CurlingStoneMove();
        ~CurlingStoneMove();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingStampAction : CurlingBehavior {
        CurlingStampAction();
        ~CurlingStampAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingLandingAction : CurlingBehavior {
        CurlingLandingAction();
        ~CurlingLandingAction();
        virtual void exec(CurlingEntityData* data);
    };

    struct CurlingItemAction : CurlingBehavior {
        CurlingItemAction();
        ~CurlingItemAction();
        virtual void exec(CurlingEntityData* data);
    };
}
