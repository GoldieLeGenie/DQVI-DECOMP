#pragma once
#include <globaldefs.h>
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlLookAtSettingPos): moves the camera target (vtable 0x02156d60)
    struct ControlLookAtSettingPos : CameraControlBase {
        cmn::MoveBase move_;                    // 0x08
        int isEnd_;                             // 0x54

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        virtual int isEndNo();
        void setMoveFrame(const dss::Fix32Vector3& start, const dss::Fix32Vector3& target, int frame);
    };
}
