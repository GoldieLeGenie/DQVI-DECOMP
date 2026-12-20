#include "main/status/RandomVariation.hpp"
#include "main/dss/RandomGenerator.hpp"

// DQ VI: takes a random entry out of the array (it is set to -1 and the next one moves into the hole)
THUMB int status::popRandomValue(int* array, int count)
{
    if (count == 0) {
        return -1;
    }
    int index = DssRand::rand(count);
    int value = array[index];
    array[index] = -1;
    for (int i = 0; i < count - 1; i++) {
        if (array[i] == -1) {
            array[i] = array[i + 1];
            array[i + 1] = -1;
        }
    }
    return value;
}

THUMB int status::getRandomVariation(int value, int under, int over)
{
    return value * (100 - under + DssRand::rand(under + over + 1)) / 100;
}
