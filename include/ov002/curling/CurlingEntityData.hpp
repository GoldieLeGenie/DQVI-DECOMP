#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): data of a curling entity (stone, item, monster...)
    struct CurlingEntityData {
        // vtable                               // 0x00
        dss::Fix32Vector3 momentum_;            // 0x04
        dss::Fix32 speed_;                      // 0x10
        int skipFrame_;                             // 0x14 animation skip frame
        int free_;                              // 0x18 set by cleanup: the slot can be reused
        int active_;                             // 0x1C active
        int animationEnd_;                             // 0x20 animation end
        int pause_;                             // 0x24 animation pause
        int uid_;                               // 0x28 map uid
        dss::Fix32Vector3 pos_;                 // 0x2C
        int animation_;                             // 0x38 animation
        int nextAnimation_;                             // 0x3C animation after the current one
        int hitEntity_;                             // 0x40 < 0: no map object
        dss::Fix32 radius_;                     // 0x44
        int collType_;                             // 0x48
        dss::Fix32 friction_;                   // 0x4C momentum kept by slowDown
        int moveFrames_;                             // 0x50
        int hideRequest_;                             // 0x54
        int pinMotion_;                         // 0x58 CurlingPinMotion record
        int motionWait_;                             // 0x5C
        int motionRepeat_;                             // 0x60
        int directionOffset_;                             // 0x64
        int pinHit_;                            // 0x68

        CurlingEntityData();
        ~CurlingEntityData();
        virtual void setMomentumScalar(dss::Fix32 momentum) { speed_ = momentum; }
        virtual void addMomentumScalar(dss::Fix32 momentum);
        void setup();
        dss::Fix32Vector3& getPos() { return pos_; }
        dss::Fix32Vector3& getMomentum() { return momentum_; }
        dss::Fix32Vector3 getVelocity();
        void cleanup();
        void slowDown();
        void slowDown2();
        void setMomentumVector(dss::Fix32Vector3& momentum);
    };

    // DQ VI (ov002, iOS name): the stone (global at 0x02139458)
    struct CurlingStoneState : CurlingEntityData {
        dss::Fix32 runSpeed_;                   // 0x6C faster than this: animation 2
        dss::Fix32 walkSpeed_;                  // 0x70 faster than this: animation 3
        dss::Fix32 maxFirstMomentum_;           // 0x74
        dss::Fix32 minFirstMomentum_;           // 0x78
        dss::Fix32 maxMomentum_;                // 0x7C
        dss::Fix32 minMomentum_;                // 0x80 slower than this: the stone stops
        dss::Fix32 unused_84;                      // 0x84
        int maxMagicLevel_;                     // 0x88
        int entityIndex_;                       // 0x8C entity of the stone in CurlingMain
        int magicType_;                         // 0x90
        int magicType2_;                        // 0x94
        int magicLevel2_;                             // 0x98 magic level
        unsigned short jumpAngle_;              // 0x9C
        int launchFrameReached_;                             // 0xA0 launch frame reached
        int falling_;                           // 0xA4 the stone falls off the course
        int resultType_;                             // 0xA8
        dss::Fix32 jumpOffset_;                 // 0xAC
        dss::Fix32 fallSpeed_;                  // 0xB0
        int magicLevel_;                        // 0xB4

        CurlingStoneState();
        ~CurlingStoneState();
        virtual void setMomentumScalar(dss::Fix32 momentum);
        void setup();
        void strayCheck();
        void turnDirection(int angle);
        void setFirstMomentum(dss::Fix32Vector3& momentum);
        void addMagicType(int type);
        dss::Fix32 calcAttack();
        dss::Fix32 calcEquipAttack();
    };
}

extern curling::CurlingStoneState data_ov002_02139458;
