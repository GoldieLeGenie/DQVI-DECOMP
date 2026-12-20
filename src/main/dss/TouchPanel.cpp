#include "main/dss/MainHeap.hpp"

// NitroSDK touch panel (libs/NitroSDK/src/spi/tp.c)
extern "C" {
    int func_02011134(void* calibrate);                 // TP_GetUserInfo
    void func_020111ac(const void* calibrate);          // TP_SetCalibrateParam
    void func_0201125c();                               // TP_RequestRawSampling (request)
    unsigned int func_020112bc(void* result);           // TP_GetRawResult (wait)
    void func_02011464(void* disp, const void* raw);    // TP_GetCalibratedPoint
}

TouchPanel::TouchPanel()
{
    touch_ = 0;
    x_ = 0;
    y_ = 0;
    trigger_ = 0;
    release_ = 0;
    oldTouch_ = 0;
}

void TouchPanel::initialize()
{
    if (func_02011134(calibrate_) == 0) {
        return;
    }
    func_020111ac(calibrate_);
}

void TouchPanel::read()
{
    do {
        func_0201125c();
    } while (func_020112bc(raw_) != 0);
    func_02011464(&pointX_, raw_);
    switch (pointTouch_) {
    case 0:
        touch_ = 0;
        break;
    case 1:
        touch_ = 1;
        break;
    }
    if (touch_ == 1 && pointValidity_ != 0) {
        return;
    }
    trigger_ = touch_ & (touch_ ^ oldTouch_);
    release_ = oldTouch_ & (touch_ ^ oldTouch_);
    oldTouch_ = touch_;
    x_ = pointX_;
    y_ = pointY_;
}

void TouchPanel::update()
{
    read();
}

TouchPanel g_TouchPanel;
