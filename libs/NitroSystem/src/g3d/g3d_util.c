#include "g3d_internal.h"


// Initializes the 3D engine and the G3D global state
#pragma thumb on
void func_0201658c(void) {
    func_0200de7c();
    func_02013fc8();
    *(vu32*)0x04000600 = (*(vu32*)0x04000600 & ~0xc0000000) | 0x80000000;
}

// Sets up the textures/palettes of a resource file in VRAM and binds them to its models
BOOL func_020827d0(void* pResData) {
    switch (*(u32*)pResData) {
    case 0x30444d42: // BMD0
    case 0x30585442: // BTX0
    {
        NNSG3dResTex* tex;
        u32 szTex;
        u32 szTex4x4;
        u32 szPltt;
        BOOL sucTex = TRUE;
        BOOL sucTex4x4 = TRUE;
        BOOL sucPltt = TRUE;
        u32 keyTex;
        u32 keyTex4x4;
        u32 keyPltt;

        tex = func_02016cd4((UnkBinFileHeader*)pResData);
        if (tex) {
            szTex = func_02013a0c(tex);
            szTex4x4 = func_02013a1c(tex);
            szPltt = func_02013ae8(tex);

            if (szTex) {
                keyTex = data_0209b598(szTex, FALSE, 0);
                if (keyTex == 0) {
                    sucTex = FALSE;
                }
            } else {
                keyTex = 0;
            }

            if (szTex4x4) {
                keyTex4x4 = data_0209b598(szTex4x4, TRUE, 0);
                if (keyTex4x4 == 0) {
                    sucTex4x4 = FALSE;
                }
            } else {
                keyTex4x4 = 0;
            }

            if (szPltt) {
                keyPltt = data_0209b5a0(szPltt, tex->tex4x4Info.flag & 0x8000, 0);
                if (keyPltt == 0) {
                    sucPltt = FALSE;
                }
            } else {
                keyPltt = 0;
            }

            if (!sucTex || !sucTex4x4 || !sucPltt) {
                if (sucPltt) {
                    data_0209b5a4(keyPltt);
                }
                if (sucTex4x4) {
                    data_0209b59c(keyTex4x4);
                }
                if (sucTex) {
                    data_0209b59c(keyTex);
                }
                return FALSE;
            }

            func_02013a2c(tex, keyTex, keyTex4x4);
            func_02013af8(tex, keyPltt);
            func_02013a3c(tex, TRUE);
            func_02013afc(tex, TRUE);
        }

        if (*(u32*)pResData == 0x30444d42) {
            NNSG3dResMdlSet* mdlSet = func_02016ccc((UnkBinFileHeader*)pResData);
            if (tex) {
                func_02013f0c(mdlSet, tex);
            }
        }
        return TRUE;
    }
    case 0x30414342: // BCA0
    case 0x30415642: // BVA0
    case 0x30414d42: // BMA0
    case 0x30505442: // BTP0
    case 0x30415442: // BTA0
        return TRUE;
    default:
        return FALSE;
    }
}

// Releases the VRAM of a resource file set up by func_020827d0
void func_0208294c(void* pResData) {
    switch (*(u32*)pResData) {
    case 0x30444d42: // BMD0
    {
        NNSG3dResMdlSet* mdlSet = func_02016ccc((UnkBinFileHeader*)pResData);
        if (func_02016cd4((UnkBinFileHeader*)pResData)) {
            func_02013f74(mdlSet);
        }
    }
    // fall through
    case 0x30585442: // BTX0
    {
        NNSG3dResTex* tex = func_02016cd4((UnkBinFileHeader*)pResData);
        if (tex) {
            u32 keyTex;
            u32 keyTex4x4;
            u32 keyPltt = func_02013b2c(tex);

            func_02013ab8(tex, &keyTex, &keyTex4x4);
            if (keyPltt) {
                data_0209b5a4(keyPltt);
            }
            if (keyTex4x4) {
                data_0209b59c(keyTex4x4);
            }
            if (keyTex) {
                data_0209b59c(keyTex);
            }
        }
        break;
    }
    case 0x30414342: // BCA0
    case 0x30415642: // BVA0
    case 0x30414d42: // BMA0
    case 0x30505442: // BTP0
    case 0x30415442: // BTA0
        break;
    }
}

// Converts a world position to a screen position, returns -1 when outside of the view volume
int func_020165b0(const VecFx32* world, int* px, int* py) {
    int ret;
    int x1;
    int dx;
    int y1;
    fx32 w;
    fx32 x;
    const MtxFx44* proj;
    VecFx32 vec;
    int dy;
    int x2;
    fx64 inv;
    int y2;
    fx32 y;

    proj = &data_020a67a0.projMtx;
    MTX_MultVec43(world, &data_020a67a0.cameraMtx, &vec);
    {
        fx64 tw = (fx64)vec.x * proj->_03 + (fx64)vec.y * proj->_13 + (fx64)vec.z * proj->_23;
        w = (fx32)(tw >> 12) + proj->_33;
    }
    FX_InvAsync(w);
    {
        fx64 tx = (fx64)vec.x * proj->_00 + (fx64)vec.y * proj->_10 + (fx64)vec.z * proj->_20;
        fx64 ty = (fx64)vec.x * proj->_01 + (fx64)vec.y * proj->_11 + (fx64)vec.z * proj->_21;
        x = (fx32)(tx >> 12) + proj->_30;
        y = (fx32)(ty >> 12) + proj->_31;
    }
    inv = FX_GetDivResultFx64c();
    x = (FX_Mul32x64c(x, inv) + FX32_ONE) / 2;
    y = (FX_Mul32x64c(y, inv) + FX32_ONE) / 2;

    if (x < 0 || y < 0 || x > FX32_ONE || y > FX32_ONE) {
        ret = -1;
    } else {
        ret = 0;
    }

    func_0201447c(&x1, &y1, &x2, &y2);
    dx = x2 - x1;
    dy = y2 - y1;
    *px = x1 + ((x * dx + 0x800) >> 12);
    *py = 191 - y1 - ((y * dy + 0x800) >> 12);
    return ret;
}

// Converts a screen position to a line in world space
int func_02016734(int px, int py, VecFx32* pNear, VecFx32* pFar) {
    int x1, y1, x2, y2;
    fx32 x, y;
    int ret;
    const MtxFx44* m;
    fx32 t;
    fx32 fw;
    fx64 inv;
    fx32 nx, ny, nz;
    fx32 fx, fy, fz;
    int h;

    func_0201447c(&x1, &y1, &x2, &y2);
    h = y2 - y1;
    x = FX_Divide((px - x1) << 12, (x2 - x1) << 12);
    y = FX_Divide((py + y1 - 191) << 12, -h << 12);

    if (x < 0 || y < 0 || x > FX32_ONE || y > FX32_ONE) {
        ret = -1;
    } else {
        ret = 0;
    }

    x = (x - 0x800) * 2;
    y = (y - 0x800) * 2;

    m = func_02014438();
    t = (fx32)(((fx64)x * m->_03 + (fx64)y * m->_13) >> 12) + m->_33;
    FX_InvAsync(t - m->_23);
    nx = (fx32)(((fx64)x * m->_00 + (fx64)y * m->_10) >> 12) + m->_30;
    ny = (fx32)(((fx64)x * m->_01 + (fx64)y * m->_11) >> 12) + m->_31;
    nz = (fx32)(((fx64)x * m->_02 + (fx64)y * m->_12) >> 12) + m->_32;

    if (pFar) {
        fx = nx + m->_20;
        fy = ny + m->_21;
        fz = nz + m->_22;
        fw = t + m->_23;
    }
    nx -= m->_20;
    ny -= m->_21;
    nz -= m->_22;

    inv = FX_GetDivResultFx64c();
    if (pFar) {
        FX_InvAsync(fw);
    }
    pNear->x = FX_Mul32x64c(nx, inv);
    pNear->y = FX_Mul32x64c(ny, inv);
    pNear->z = FX_Mul32x64c(nz, inv);

    if (pFar) {
        inv = FX_GetDivResultFx64c();
        pFar->x = FX_Mul32x64c(fx, inv);
        pFar->y = FX_Mul32x64c(fy, inv);
        pFar->z = FX_Mul32x64c(fz, inv);
    }
    return ret;
}

void* func_02016920(void* allocator) {
    return func_02092b1c(allocator, sizeof(NNSG3dRenderObj));
}

void func_0201692c(void* allocator, NNSG3dRenderObj* obj) {
    func_02092b28(allocator, obj);
}

void* func_02016934(void* allocator, const void* anm, const NNSG3dResMdl* mdl) {
    return func_02092b1c(allocator, func_020137bc(anm, mdl));
}

void func_0201694c(void* allocator, NNSG3dAnmObj* obj) {
    func_02092b28(allocator, obj);
}
