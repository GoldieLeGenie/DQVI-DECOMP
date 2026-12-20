#pragma ipa file
#include "main/menu/MenuIconDisplay.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "nitro/g2.hpp"

static const int s_hopping[39] = {
    0, 0, -2, -2, -3, -3, -3, -3, -2, -2, -1, -1, 0, 0, -1, -1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -99,
};

THUMB void HoppingDigit::clear()
{
    frame_ = -99;
}

THUMB void HoppingDigit::start(int number, int delay)
{
    frame_ = 0;
    number_ = number;
    x_ = 0;
    y_ = 0;
    drawY_ = 0;
    frame_ = (signed char)-delay;
}

THUMB void HoppingDigit::setPosition(int x, int y)
{
    x_ = x;
    y_ = y;
}

THUMB void HoppingDigit::update(OamBuffer* oam)
{
    if (frame_ == -99) {
        return;
    }
    frame_++;
    if (frame_ < 0) {
        return;
    }
    drawY_ = y_ + s_hopping[frame_];
    if (s_hopping[frame_] == -99) {
        frame_ = -99;
    }
}

THUMB void HoppingDigit::draw(OamBuffer* oam)
{
    int name;
    if (frame_ < 0) {
        return;
    }
    switch (number_) {
        case 0:
            name = 0x110;
            break;
        case 1:
            name = 0x111;
            break;
        case 2:
            name = 0x112;
            break;
        case 3:
            name = 0x113;
            break;
        case 4:
            name = 0x130;
            break;
        case 5:
            name = 0x131;
            break;
        case 6:
            name = 0x132;
            break;
        case 7:
            name = 0x133;
            break;
        case 8:
            name = 0x150;
            break;
        case 9:
            name = 0x151;
            break;
        default:
            return;
    }
    G2_SetOBJAttr(oam->allocEntry(), x_, drawY_, 0, GX_OAM_MODE_NORMAL, FALSE, GX_OAM_EFFECT_NONE, GX_OAM_SHAPE_8x8, GX_OAM_COLORMODE_16, name, 15, 0);
}

THUMB int HoppingDigit::isFree()
{
    if (frame_ == -99) {
        return 1;
    }
    return 0;
}

THUMB HoppingNumberDisplay::HoppingNumberDisplay()
{
}

THUMB void HoppingNumberDisplay::setup(int id)
{
    id_ = id;
    setType(2);
    for (int i = 0; i < 40; i++) {
        digit_[i].clear();
    }
}

THUMB void HoppingNumberDisplay::update(OamBuffer* main, OamBuffer* sub)
{
    for (int i = 0; i < 40; i++) {
        digit_[i].update(sub);
    }
}

THUMB void HoppingNumberDisplay::execute(OamBuffer* main, OamBuffer* sub)
{
}

THUMB void HoppingNumberDisplay::draw(OamBuffer* main, OamBuffer* sub)
{
    setEnable(1);
    if (isDrawable(main, sub)) {
        for (int i = 0; i < 40; i++) {
            digit_[i].draw(sub);
        }
    }
}

THUMB int HoppingNumberDisplay::getFreeDigit()
{
    for (int i = 0; i < 40; i++) {
        if (digit_[i].isFree()) {
            return i;
        }
    }
    return -1;
}

// starts the digits of value; digits receives the index of each digit (-1: none free)
THUMB void HoppingNumberDisplay::startNumber(int x, int y, int value, int delay, int* digits)
{
    char buf[8];
    delay++;
    dss::sprintf_s(buf, 8, "%d", value);
    char* p = buf;
    for (int pos = 0; *p != 0; pos++) {
        int index = getFreeDigit();
        if (index >= 0) {
            digit_[index].start(*p - '0', delay);
            setDigitPosition(index, x, y, value, pos);
            delay += 4;
        }
        digits[pos] = index;
        p++;
    }
}

// places the digit pos of value, the number centered on x
THUMB void HoppingNumberDisplay::setDigitPosition(int index, int x, int y, int value, int pos)
{
    if (value < 10) {
        x -= 4;
    } else if (value < 100) {
        x -= 8;
    } else {
        x -= 12;
    }
    x += pos * 8;
    digit_[index].setPosition(x, y - 8);
}
