#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlEventCameraDownScreen): the main camera plays the stage camera animation (vtable 0x02156d00)
    struct ControlEventCameraDownScreen : CameraControlBase {
        int isEnd_;                             // 0x08

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
    };
}
