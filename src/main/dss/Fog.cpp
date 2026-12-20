#include "main/dss/Fog.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssMath.hpp"
#include "nitro/g3.hpp"

// the FOV sin / cos table of dss::Camera::setFOV2 (DQ VI: in this file's .data)
int g_fovSinCosTable[40][2] = {
    { 0x00000000, 0x00001000 },
    { 0x00000047, 0x00000fff },
    { 0x0000008f, 0x00000ffe },
    { 0x000000d6, 0x00000ffa },
    { 0x0000011e, 0x00000ff6 },
    { 0x00000165, 0x00000ff0 },
    { 0x000001ac, 0x00000fea },
    { 0x000001f3, 0x00000fe1 },
    { 0x0000023a, 0x00000fd8 },
    { 0x00000281, 0x00000fce },
    { 0x000002c7, 0x00000fc2 },
    { 0x0000030e, 0x00000fb5 },
    { 0x00000354, 0x00000fa6 },
    { 0x00000399, 0x00000f97 },
    { 0x000003df, 0x00000f86 },
    { 0x00000424, 0x00000f74 },
    { 0x00000469, 0x00000f61 },
    { 0x000004ae, 0x00000f4d },
    { 0x000004f2, 0x00000f38 },
    { 0x00000536, 0x00000f21 },
    { 0x00000579, 0x00000f09 },
    { 0x000005bc, 0x00000ef0 },
    { 0x000005fe, 0x00000ed6 },
    { 0x00000640, 0x00000eba },
    { 0x00000682, 0x00000e9e },
    { 0x000006c3, 0x00000e80 },
    { 0x00000704, 0x00000e61 },
    { 0x00000744, 0x00000e42 },
    { 0x00000783, 0x00000e21 },
    { 0x000007c2, 0x00000dfe },
    { 0x00000800, 0x00000ddb },
    { 0x0000083e, 0x00000db7 },
    { 0x0000087b, 0x00000d92 },
    { 0x000008b7, 0x00000d6b },
    { 0x000008f2, 0x00000d44 },
    { 0x0000092d, 0x00000d1b },
    { 0x00000968, 0x00000cf2 },
    { 0x000009a1, 0x00000cc7 },
    { 0x000009da, 0x00000c9c },
    { 0x00000a12, 0x00000c6f },
};

int g_fogEnable;
dss::Fix32 g_fogRate[2];
int g_fogOffset[2];
unsigned int g_fogTable[2][8];

THUMB void initFog()
{
    g_fogEnable = 0;
    G3X_SetFog(0, 0, 10, 1000);
    signed char i = 0;
    int value = 0;
    for (; i < 8; value += 16, i++) {
        int a = dss::clamp<int>(value, 0, 0x7f);
        int b = dss::clamp<int>(a, 0, 0x7f);
        int g = dss::clamp<int>(a, 0, 0x7f);
        int r = dss::clamp<int>(a, 0, 0x7f);
        g_fogTable[0][i] = packRgba((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
        g_fogTable[1][i] = packRgba((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
    }
    G3X_SetFogTable(g_fogTable[0]);
    *(volatile unsigned int*)0x04000358 = 0x1f7fff;
}

THUMB void setFogOffset(int side, int offset)
{
    g_fogOffset[side] = offset;
}

THUMB void setFogRate(int side, dss::Fix32 rate)
{
    for (int i = 0; i < 8; i++) {
        int a = rate.value * (i * 16) >> 12;
        a = dss::clamp<int>(a, 0, 0x7f);
        int b = dss::clamp<int>(a, 0, 0x7f);
        int g = dss::clamp<int>(a, 0, 0x7f);
        int r = dss::clamp<int>(a, 0, 0x7f);
        if (i == 7) {
            r = 0x7f;
        }
        g_fogTable[side][i] = packRgba((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
    }
}

THUMB void setFogColor(int r, int g, int b)
{
    *(volatile unsigned int*)0x04000358 = (unsigned short)(r | (g << 5) | (b << 10)) | 0x1f0000;
}

THUMB void setFogEnable(int enable)
{
    g_fogEnable = enable;
    G3X_SetFog(0, 0, 10, 1000);
}

THUMB void updateFog()
{
    if (g_fogEnable == 0) {
        return;
    }
    if (getDisplayFrame() & 1) {
        G3X_SetFog(1, 0, 10, g_fogOffset[0]);
        G3X_SetFogTable(g_fogTable[0]);
    } else {
        G3X_SetFog(1, 0, 10, g_fogOffset[1]);
        G3X_SetFogTable(g_fogTable[1]);
    }
}
