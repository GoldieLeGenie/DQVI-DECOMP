#pragma once
#include <globaldefs.h>
#include "ov001/town/camera/CameraControlBase.hpp"

namespace twn {
    // DQ VI (iOS twn::ControlCameraVibration): shakes the camera (vtable 0x02156cb8)
    struct ControlCameraVibration : CameraControlBase {
        int isEnd_;                             // 0x08
        int moveLock_;                          // 0x0C
        int type_;                              // 0x10
        int intervalCounter_;                   // 0x14
        int interval_;                          // 0x18
        int counter_;                           // 0x1C
        int endFrame_;                          // 0x20
        int fadeInFrame_;                       // 0x24
        int fadeOutFrame_;                      // 0x28
        dss::Fix32 amp_;                        // 0x2C
        dss::Fix32Vector3 target_;              // 0x30
        dss::Fix32Vector3 position_;            // 0x3C
        dss::Fix32Vector3 subTarget_;           // 0x48
        dss::Fix32Vector3 subPosition_;         // 0x54

        virtual void setup(int no);
        virtual void execute(dss::DualCamera* camera);
        virtual void cleanup();
        void setVibration(int type, int count, dss::DualCamera* camera);
        void moveVibMotion(dss::DualCamera* camera);
        void setCameraPos(dss::DualCamera* camera, dss::Fix32Vector3& move);
        void randomExecute(dss::DualCamera* camera);
        void setMoveLock(bool flag);
    };
}
