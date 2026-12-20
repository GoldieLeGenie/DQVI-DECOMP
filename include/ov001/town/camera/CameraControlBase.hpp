#pragma once
#include <globaldefs.h>
#include "main/dss/Camera.hpp"

namespace twn {
    // DQ VI (iOS twn::CameraControlBase): base of the town camera controls (vtable 0x02156c70)
    struct CameraControlBase {
        // vtable                               // 0x00
        int no_;                                // 0x04

        CameraControlBase();
        virtual void setup(int no) = 0;
        virtual void execute(dss::DualCamera* camera) = 0;
        virtual void cleanup() = 0;
        virtual int isEndNo();                  // weak copy kept: 0x0213470c (TownCamera's range)
    };

    inline int CameraControlBase::isEndNo()
    {
        return -1;
    }
}
