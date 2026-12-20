#include "main/status/StageInfo.hpp"
#pragma always_inline off

THUMB void status::StageInfo::resetVeil(bool flag)
{
    if (flag) {
        for (int i = 0; i < 16; i++) {
            mapVeil_[i].set(0xffff);
            mapVeilOther_[i].set(0xffff);
        }
        mapVeilSmall_.set(0xffff);
        for (int i = 0; i < 48; i++) {
            symbolFlag_[i].clear();
        }
    } else {
        for (int i = 0; i < 16; i++) {
            mapVeil_[i].clear();
            mapVeilOther_[i].clear();
        }
        mapVeilSmall_.clear();
        for (int i = 0; i < 48; i++) {
            symbolFlag_[i].set(0xff);
        }
    }
}

THUMB void status::StageInfo::setMapVeil(int x, int y, int flag)
{
    int mx = x * 16 / 256;
    int my = y * 16 / 256;
    if (flag == 0) {
        mapVeil_[my].flag_ &= ~(1 << mx);
    } else if (flag == 1 || flag == 2) {
        mapVeilOther_[my].flag_ &= ~(1 << mx);
    } else if (flag == 3) {
        mx = x - 64;
        my = y - 64;
        mx = mx * 4 / 64;
        my = my * 4 / 64;
        int index = mx + my * 4;
        if (index >= 0 && index < 16) {
            mapVeilSmall_.flag_ &= ~(1 << index);
        }
    }
}

THUMB bool status::StageInfo::getMapVeil(int x, int y, int flag)
{
    if (flag == 0) {
        dss::BitFlag<unsigned short>& value = mapVeil_[y];
        return (value.flag_ & (1 << x)) ? true : false;
    } else if (flag == 1 || flag == 2) {
        dss::BitFlag<unsigned short>& value = mapVeilOther_[y];
        return (value.flag_ & (1 << x)) ? true : false;
    } else {
        return (mapVeilSmall_.flag_ & (1 << (x + y * 4))) ? true : false;
    }
}
