#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingEntityCollection.hpp"
#include "ov002/curling/CurlingPhase.hpp"

namespace curling {
    // DQ VI (ov002, iOS name)
    struct CurlingMain {
        CurlingEntityCollection collection_;    // 0x000
        CurlingPhaseBase* phase_;               // 0x284
        CurlingPhaseWait wait_;                 // 0x288
        CurlingPhaseHold hold_;                 // 0x290
        CurlingPhaseShow show_;                 // 0x298
        CurlingPhaseShoot shoot_;               // 0x2B8
        CurlingPhaseAppear appear_;             // 0x2BC
        CurlingPhaseResult result_;             // 0x2C8
        CurlingPhaseBasic basic_;               // 0x2F8
        CurlingPhaseJump jump_;                 // 0x2FC
        int phaseIndex_;                        // 0x30C

        CurlingMain();
        ~CurlingMain();
        static CurlingMain* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void initStone();
        void initWall();
        void initCliff();
        void initMonster();
        void initItem();
        void initBarrier();
        void initAttachment();
        void initParticle();
        void initJump();
        dss::Fix32Vector3& getStonePosition();
        void setStonePosition(dss::Fix32Vector3& pos);
        CurlingEntity* getStoneEntity();
        void setNextPhase();
        void setNextMainPhase();
    };
}
