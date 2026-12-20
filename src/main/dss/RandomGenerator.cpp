#include <globaldefs.h>
#include "main/dss/RandomGenerator.hpp"

DssRand::RandomGenerator DssRand::DssRand;

ARM DssRand::RandomGenerator::RandomGenerator()
{
    unused0c = 0;
}

ARM void DssRand::RandomGenerator::initSeed()
{
    unsigned int buffer[8];
    unsigned int seed = 0;
    OS_GetLowEntropyData(buffer);
    for (int i = 0; i < 8; i++) {
        seed += buffer[i];
    }
    state = seed;
    multiplier = 0x5d588b65;
    increment = 0x269ec3;
}

ARM int DssRand::RandomGenerator::rand(int n)
{
    unsigned int masked_n;
    state = multiplier * state + increment;
    masked_n = (unsigned int)n & 0xFFFF;
    unsigned int ret;
    if (masked_n == 0) {
        ret = state >> 16;
    } else {
        ret = ((state >> 16) * masked_n) >> 16;
    }
    return ret & 0xFFFF;
}

ARM void DssRand::initSeed()
{
    DssRand.initSeed();
}

ARM int DssRand::rand(int n)
{
    return DssRand.rand(n);
}
