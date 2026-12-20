#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingEntityCollection.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): one phase of a curling shot
    struct CurlingPhaseBase {
        CurlingPhaseBase();
        ~CurlingPhaseBase();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection) = 0;
        virtual int isEnd(CurlingEntity* entity) = 0;
    };

    // DQ VI (ov002, iOS name): the stone is held before the launch
    struct CurlingPhaseHold : CurlingPhaseBase {
        int count_;                             // 0x04

        CurlingPhaseHold();
        ~CurlingPhaseHold();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): the stone slides on the course
    struct CurlingPhaseBasic : CurlingPhaseBase {
        CurlingPhaseBasic();
        ~CurlingPhaseBasic();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): the player launches the stone
    struct CurlingPhaseShoot : CurlingPhaseBase {
        CurlingPhaseShoot();
        ~CurlingPhaseShoot();
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): the camera shows the course before the shot (two taps skip it)
    struct CurlingPhaseShow : CurlingPhaseBase {
        int skip_;                              // 0x04
        int touching_;                          // 0x08
        int count_;                             // 0x0C
        int tapCount_;                          // 0x10
        int fastFrame_;                         // 0x14 holding this long speeds the camera up
        int tapFrame_;                          // 0x18 taps further apart do not count
        int tapMax_;                            // 0x1C

        CurlingPhaseShow();
        ~CurlingPhaseShow();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): waits one second
    struct CurlingPhaseWait : CurlingPhaseBase {
        int count_;                             // 0x04

        CurlingPhaseWait();
        ~CurlingPhaseWait();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): result of the shot
    struct CurlingPhaseResult : CurlingPhaseBase {
        dss::Fix32Vector3 target_;              // 0x04 camera target, where the result effects appear
        int gameEnd_;                           // 0x10
        int endCount_;                          // 0x14
        int count_;                             // 0x18
        int resultAnim_;                        // 0x1C stone animation of the result (-1: none)
        int animStep_;                          // 0x20
        int effectId_;                          // 0x24
        int newRecord_;                         // 0x28
        int clear_;                             // 0x2C

        CurlingPhaseResult();
        ~CurlingPhaseResult();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
        int calcGameEnd();
    };

    // DQ VI (ov002, iOS name): the stone walks to its start position
    struct CurlingPhaseAppear : CurlingPhaseBase {
        int frame_;                             // 0x04
        int count_;                             // 0x08

        CurlingPhaseAppear();
        ~CurlingPhaseAppear();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };

    // DQ VI (ov002, iOS name): the stone jumps off a stamp
    struct CurlingPhaseJump : CurlingPhaseBase {
        unsigned char alpha_;                   // 0x04 particle alpha
        int wait_;                              // 0x08 frames to wait after the landing
        int jumped_;                            // 0x0C

        CurlingPhaseJump();
        ~CurlingPhaseJump();
        virtual void setup(int anim, bool wait);
        virtual void execute(CurlingEntityCollection* collection);
        virtual int isEnd(CurlingEntity* entity);
    };
}
