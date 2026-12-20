#include "main/status/StageInfo.hpp"
#pragma always_inline off

THUMB void status::StageInfo::setTimeZone(TIME_ZONE time)
{
    timeZone_ = time;
}

THUMB TIME_ZONE status::StageInfo::getTimeZone() const
{
    return timeZone_;
}

