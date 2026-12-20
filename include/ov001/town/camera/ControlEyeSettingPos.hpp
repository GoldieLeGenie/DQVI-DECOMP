#pragma once
#include <globaldefs.h>
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlEyeSettingPos): moves the camera position (vtable 0x02156d18)
    struct ControlEyeSettingPos : CameraControlBase {
        cmn::MoveBase move_;                    // 0x08
        int isEnd_;                             // 0x54

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        virtual int isEndNo();
        void setData(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame);
    };
}
