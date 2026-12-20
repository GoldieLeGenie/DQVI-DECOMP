#include "main/cmn/ControlChangeColor.hpp"

#pragma thumb on

namespace cmn {
    ControlChangeColor g_ControlChangeColor;
}

void cmn::ControlChangeColor::initialize()
{
    for (int i = 0; i < CHANGE_COLOR_MAX; i++) {
        changeColor_[i].initialize();
    }
    for (int i = 0; i < FADE_COLOR_MAX; i++) {
        fadeColor_[i].initialize();
    }
}

char cmn::ControlChangeColor::setChangeRGB(dss::Fix32Vector3& rgb, int frame)
{
    char index = -1;
    for (int i = 0; i < CHANGE_COLOR_MAX; i++) {
        if (changeColor_[i].isEndChangeRGB() == true) {
            changeColor_[i].setChangeRGB(rgb, frame);
            index = i;
            break;
        }
    }
    return index;
}

char cmn::ControlChangeColor::setFade(unsigned char type, short frame, unsigned char alpha)
{
    char index = -1;
    for (int i = 0; i < FADE_COLOR_MAX; i++) {
        if (fadeColor_[i].isEndChangeAlpha() == true) {
            fadeColor_[i].setFade(type, frame, alpha);
            index = i;
        }
    }
    return index;
}
