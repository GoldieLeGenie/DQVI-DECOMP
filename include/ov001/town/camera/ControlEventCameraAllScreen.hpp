#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlEventCameraAllScreen): both screens follow the stage camera animation (vtable 0x02156ce8)
    struct ControlEventCameraAllScreen : CameraControlBase {
        int isEnd_;                             // 0x08

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        virtual int isEndNo();
    };
}
