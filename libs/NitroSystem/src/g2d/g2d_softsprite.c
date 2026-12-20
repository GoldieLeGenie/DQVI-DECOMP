#include <nitro/types.h>
#include <nitro/reg.h>

#pragma thumb on

/* Software sprites drawn as textured quads through the 3D geometry engine. */


// DQ VI: the sprite state records and their flags setter are not linked.

#define TEXCOORD(s, t) ((u32)(u16)(s16)((s) >> 8) | ((u32)(u16)(s16)((t) >> 8) << 16))

/* Draws a unit quad with the given texture coordinates. */
void func_0201d758(s32 u0, s32 u1, s32 v0, s32 v1) {
    REG_GFX_FIFO_POLYGONS_BEGIN = 1;
    REG_GFX_FIFO_VERTEX_TEXCOORD = TEXCOORD(u0, v1);
    REG_GFX_FIFO_VERTEX_16 = 0x10000000;
    REG_GFX_FIFO_VERTEX_16 = 0;
    REG_GFX_FIFO_VERTEX_TEXCOORD = TEXCOORD(u1, v1);
    REG_GFX_FIFO_VERTEX_16 = 0x10001000;
    REG_GFX_FIFO_VERTEX_16 = 0;
    REG_GFX_FIFO_VERTEX_TEXCOORD = TEXCOORD(u1, v0);
    REG_GFX_FIFO_VERTEX_16 = 0x1000;
    REG_GFX_FIFO_VERTEX_16 = 0;
    REG_GFX_FIFO_VERTEX_TEXCOORD = TEXCOORD(u0, v0);
    REG_GFX_FIFO_VERTEX_16 = 0;
    REG_GFX_FIFO_VERTEX_16 = 0;
    REG_GFX_FIFO_POLYGONS_END = 0;
}

/* Draws a textured rectangle at (x, y, z) of size (w, h) with texture coordinates (u0, v0)-(u1, v1). */
void func_0201d7cc(int x, int y, int z, int w, int h, int u0, int v0, int u1, int v1) {
    REG_GFX_FIFO_MATRIX_TRANSLATE = x << 12;
    REG_GFX_FIFO_MATRIX_TRANSLATE = y << 12;
    REG_GFX_FIFO_MATRIX_TRANSLATE = z << 12;
    REG_GFX_FIFO_MATRIX_SCALE = w << 12;
    REG_GFX_FIFO_MATRIX_SCALE = h << 12;
    REG_GFX_FIFO_MATRIX_SCALE = 0x1000;
    func_0201d758(u0 << 12, u1 << 12, v0 << 12, v1 << 12);
}
