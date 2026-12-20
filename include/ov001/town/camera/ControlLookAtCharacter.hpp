#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlLookAtCharacter): the camera looks at a town character (vtable 0x02156d30)
    struct ControlLookAtCharacter : CameraControlBase {
        int index_;                             // 0x08

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
    };
}
