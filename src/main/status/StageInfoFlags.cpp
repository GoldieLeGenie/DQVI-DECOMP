#include "main/status/StageInfo.hpp"
#pragma always_inline off

THUMB void status::StageInfo::setSymbolFlag(int index)
{
    symbolFlag_[index / 8].flag_ |= 1 << (index % 8);
}

THUMB bool status::StageInfo::getSymbolFlag(int index)
{
    dss::BitFlag<unsigned char>& flag = symbolFlag_[index / 8];
    return (flag.flag_ & (1 << (index % 8))) ? true : false;
}

THUMB void status::StageInfo::initSymbolFlag()
{
    for (int i = 0; i < 48; i++) {
        symbolFlag_[i].clear();
    }
}

THUMB void status::StageInfo::setFurnFlag(int index)
{
    furnFlag_[index / 8].flag_ |= 1 << (index % 8);
}

THUMB bool status::StageInfo::getFurnFlag(int index)
{
    dss::BitFlag<unsigned char>& flag = furnFlag_[index / 8];
    return (flag.flag_ & (1 << (index % 8))) ? true : false;
}

THUMB void status::StageInfo::removeFurnFlag(int index)
{
    furnFlag_[index / 8].flag_ &= ~(1 << (index % 8));
}

THUMB void status::StageInfo::initFurnFlag()
{
    for (int i = 0; i < 256; i++) {
        furnFlag_[i].clear();
    }
}

THUMB void status::StageInfo::setDoorOpenFlag(int index)
{
    doorFlag_[index / 8].flag_ |= 1 << (index % 8);
}

THUMB void status::StageInfo::removeDoorOpenFlag(int index)
{
    doorFlag_[index / 8].flag_ &= ~(1 << (index % 8));
}

THUMB bool status::StageInfo::getDoorOpenFlag(int index)
{
    dss::BitFlag<unsigned char>& flag = doorFlag_[index / 8];
    return (flag.flag_ & (1 << (index % 8))) ? true : false;
}

THUMB void status::StageInfo::initDoorOpenFlag()
{
    for (int i = 0; i < 36; i++) {
        doorFlag_[i].clear();
    }
}

THUMB void status::StageInfo::setFurnBreakFlag(int index)
{
    breakFlag_[index / 8].flag_ |= 1 << (index % 8);
}

THUMB bool status::StageInfo::getFurnBreakFlag(int index)
{
    dss::BitFlag<unsigned char>& flag = breakFlag_[index / 8];
    return (flag.flag_ & (1 << (index % 8))) ? true : false;
}

THUMB void status::StageInfo::initFurnBreakFlag()
{
    for (int i = 0; i < 32; i++) {
        breakFlag_[i].clear();
    }
}

