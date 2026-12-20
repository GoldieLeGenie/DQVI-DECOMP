#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

// DQ VI: the default sleeping pose offsets (DQ V's cmdSetSleepParam values). Every script command unit that
// includes this header gets its own copies, constructed by its static initializer.
static const dss::Fix32 s_sleepBodyOffset(0.27f);
static const dss::Fix32 s_sleepHeadOffset(0.173f);
static const dss::Fix32 s_sleepHeight(0.194f);
static const dss::Fix32 s_sleepBodyOffset2(0.254f);
static const dss::Fix32 s_sleepHeadOffset2(0.169f);
static const dss::Fix32 s_sleepHeight2(0.455f);
