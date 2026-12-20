#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn {
    // DQ VI (iOS ChangeColor): a palette rate moving to a target over some frames
    struct ChangeColor {
        dss::Fix32Vector3 step_;                // 0x00
        dss::Fix32Vector3 rgb_;                 // 0x0C
        short frame_;                           // 0x18 -1: done
        short state_;                           // 0x1A

        void initialize();
        void setChangeRGB(dss::Fix32Vector3& rgb, int frame);
        bool isEndChangeRGB();
        void getNextRGB(dss::Fix32Vector3& rgb);
    };
}
