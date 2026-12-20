#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlNormalEye): places the camera from its target, angle and distance (vtable 0x02156d78)
    struct ControlNormalEye : CameraControlBase {
        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
    };
}
