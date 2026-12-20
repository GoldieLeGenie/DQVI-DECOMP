#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

extern const dss::Fix32 g_FixHalfPi;                // pi / 2
extern const dss::Fix32 g_Fix360;                // 360
extern const dss::Fix32 g_Fix180;                // 180
extern const dss::Fix32 g_Fix90;                // 90
extern const dss::Fix32 g_Fix16;                // 16
extern const dss::Fix32 g_Fix8;                // 8
extern const dss::Fix32 g_FixPi;                // pi

int packRgba(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // RGBA8
int degreeToAngle(dss::Fix32 degree);           // degree -> 16-bit angle
int radianToAngle(dss::Fix32 radian);           // DQ VI: radian -> 16-bit angle
