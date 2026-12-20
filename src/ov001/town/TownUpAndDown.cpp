#include "ov001/town/TownUpAndDown.hpp"
#include "main/cmn/CommonCalculate.hpp"

#pragma thumb on

void twn::TownUpAndDown::initialize()
{
    top_.set(0, 0, 0);
    bottom_.set(0, 0, 0);
    origin_.set(0, 0, 0);
    counter_ = 0;
    frame_ = 0;
}

void twn::TownUpAndDown::set(dss::Fix32Vector3& origin, dss::Fix32Vector3& bottom, dss::Fix32Vector3& top, short frame)
{
    top_ = top;
    bottom_ = bottom;
    origin_ = origin;
    frame_ = frame;
    counter_ = 0;
}

dss::Fix32Vector3 twn::TownUpAndDown::execute(dss::Fix32Vector3& pos, int add)
{
    dss::Fix32Vector3 ret(pos);
    position_ = pos;
    if (flag_.check(FLAG_STOP) == false) {
        counter_++;
    }
    if (counter_ >= frame_) {
        counter_ = 0;
    }
    dss::Fix32 rate;
    dss::Fix32 one;
    one.value = 0x1000;
    rate = cmn::CommonCalculate::getCosValueBy15(counter_, frame_);
    dss::Fix32Vector3 move = (top_ - bottom_) * (one - rate) / 2;
    if (add == 1) {
        ret += move;
    } else {
        ret = move + origin_;
    }
    if (flag_.check(FLAG_END) == true && counter_ == 0) {
        frame_ = 0;
    }
    return ret;
}

void twn::TownUpAndDown::move(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 diff = pos - origin_;
    origin_ = pos;
    top_ += diff;
    bottom_ += diff;
}

void twn::TownUpAndDown::setEnd()
{
    flag_.set(FLAG_END);
}

void twn::TownUpAndDown::setStop(int flag)
{
    if (flag == true) {
        flag_.set(FLAG_STOP);
    } else {
        flag_.remove(FLAG_STOP);
    }
}

void twn::TownUpAndDownManager::initialize()
{
    for (int i = 0; i < MOVE_MAX; i++) {
        move_[i].initialize();
    }
}

void twn::TownUpAndDownManager::terminate()
{
}

int twn::TownUpAndDownManager::add(dss::Fix32Vector3 pos, dss::Fix32Vector3 top, int frame)
{
    signed char index = -1;
    for (int i = 0; i < MOVE_MAX; i++) {
        if (move_[i].frame_ == 0) {
            move_[i].set(pos, pos, top, frame);
            index = i;
            break;
        }
    }
    return index;
}

twn::TownUpAndDownManager twn::g_TownUpAndDown;
