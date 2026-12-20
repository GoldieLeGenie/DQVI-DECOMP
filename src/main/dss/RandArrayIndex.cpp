#pragma thumb on
#include "main/dss/DssUtils.hpp"
#include "main/dss/RandomGenerator.hpp"

// DQ VI: Thumb, with a local table (DQ V: ARM, in DssUtils.cpp with a static table)

int g_trialMode;                              // 1: trial version

unsigned char dss::getRandArrayIndex(unsigned char* ary, unsigned char count)
{
    unsigned char temp[256];
    int idx = 0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < ary[i]; j++) {
            temp[idx] = i;
            idx++;
        }
    }
    return temp[DssRand::rand(idx)];
}
