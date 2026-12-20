#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlChangeDistance): moves the camera distance (vtable 0x02156cd0)
    struct ControlChangeDistance : CameraControlBase {
        int isEnd_;                             // 0x08
        dss::Fix32 start_;                      // 0x0C
        dss::Fix32 end_;                        // 0x10
        short counter_;                         // 0x14
        short frame_;                           // 0x16

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        virtual int isEndNo();
        void setData(int frame, dss::Fix32 start, dss::Fix32 end);
    };
}
