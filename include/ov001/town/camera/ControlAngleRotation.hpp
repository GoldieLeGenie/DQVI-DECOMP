#pragma once
#include <globaldefs.h>
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlAngleRotation): rotates the camera angle (vtable 0x02156c88)
    struct ControlAngleRotation : CameraControlBase {
        cmn::MoveBase move_;                    // 0x08
        int isEnd_;                             // 0x54

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        virtual int isEndNo();
        void setFrameRot(const dss::Vector3<short>& now, const dss::Vector3<short>& target, int frame);
    };
}
