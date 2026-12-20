#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlLookAtPlayer): the camera looks at the player (vtable 0x02156d48)
    struct ControlLookAtPlayer : CameraControlBase {
        int lock_;                              // 0x08

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
    };
}
