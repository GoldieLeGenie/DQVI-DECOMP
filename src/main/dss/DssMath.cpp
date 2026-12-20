#include "main/dss/DssMath.hpp"

const dss::Fix32 g_FixPi(0x3244);
const dss::Fix32 g_FixHalfPi(0x1922);
const dss::Fix32 g_Fix360(0x168000);
const dss::Fix32 g_Fix180(0xb4000);
const dss::Fix32 g_Fix90(0x5a000);
const dss::Fix32 g_Fix16(0x10000);
const dss::Fix32 g_Fix8(0x8000);

ARM int packRgba(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return (r << 24) | (g << 16) | (b << 8) | a;
}

ARM int degreeToAngle(dss::Fix32 degree)
{
    return (unsigned short)(degree * g_Fix8 / g_Fix180).value;
}

// DQ VI
ARM int radianToAngle(dss::Fix32 radian)
{
    return (unsigned short)(g_Fix8 * radian / g_FixPi).value;
}
