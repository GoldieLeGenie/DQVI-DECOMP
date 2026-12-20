#pragma once
#include <globaldefs.h>
#include "main/cmn/ChangeColor.hpp"
#include "main/cmn/FadeColor.hpp"

namespace cmn {
    // DQ VI (iOS ControlChangeColor): the color changes and fades shared by the characters of a map
    struct ControlChangeColor {
        static const int CHANGE_COLOR_MAX = 4;
        static const int FADE_COLOR_MAX = 4;

        ChangeColor changeColor_[CHANGE_COLOR_MAX]; // 0x00
        FadeColor fadeColor_[FADE_COLOR_MAX];       // 0x70

        void initialize();
        char setChangeRGB(dss::Fix32Vector3& rgb, int frame);
        char setFade(unsigned char type, short frame, unsigned char alpha);
    };

    extern ControlChangeColor g_ControlChangeColor;
}
