#pragma once
#include <globaldefs.h>
#include "main/cmn/CameraControl.hpp"
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlBattleCameraPlaying): plays up to 4 camera animations (CameraFile) (vtable 0x02156ca0)
    struct ControlBattleCameraPlaying : CameraControlBase {
        int enable_;                            // 0x08
        dss::Fix32Vector3 basePos_;             // 0x0C
        cmn::CameraControl control_[4];         // 0x18

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        void setData(int no, dss::DualCamera* camera);
    };
}
