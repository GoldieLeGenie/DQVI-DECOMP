#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

class DssRand {
public:
    struct RandomGenerator {
        unsigned int state;      // Offset +0 (0x0211a7c4)
        unsigned int multiplier; // Offset +4 (0x0211a7c8)
        unsigned int increment;  // Offset +8 (0x0211a7cc)
        int unused0c;              // Offset +C DQ VI: 0 at construction

        RandomGenerator();
        void initSeed();         // DQ VI: the generator is an object
        int rand(int n);
    };

    static void initSeed();     // seed from OS_GetLowEntropyData (MATH_InitRand32-like)
    static int rand(int n);
    static RandomGenerator DssRand; 
};

extern "C" void OS_GetLowEntropyData(unsigned int buffer[8]);
