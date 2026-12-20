#include "g3d_internal.h"

#pragma thumb on

NNSG3dRS*     data_020a6a04; // current render state
UnkG3dRSOnGlb data_020a6a08; // render state buffers

/* joint matrix / joint scale functions of the scaling rules (basic, Maya, SI3D) */
void func_020185b0(const NNSG3dJntAnmResult* r);
void func_0201862c(const NNSG3dJntAnmResult* r);
void func_02018d84(const NNSG3dJntAnmResult* r);
void func_02018604(NNSG3dJntAnmResult* r, const void* p, const u8* cmd, u32 flag);
void func_020186b4(NNSG3dJntAnmResult* r, const void* p, const u8* cmd, u32 flag);
void func_02018eb0(NNSG3dJntAnmResult* r, const void* p, const u8* cmd, u32 flag);
/* texture matrix functions of the texture matrix modes (Maya, SI3D, 3dsMax, XSI) */
void func_02018c3c(NNSG3dMatAnmResult* r);
void func_020190cc(NNSG3dMatAnmResult* r);
void func_02019794(NNSG3dMatAnmResult* r);
void func_02019dbc(NNSG3dMatAnmResult* r);

UnkJntMtxFunc data_0209b390[3] = {func_020185b0, func_0201862c, func_02018d84};   // indexed by scalingRule
UnkJntScaleFunc data_0209b39c[3] = {func_02018604, func_020186b4, func_02018eb0}; // indexed by scalingRule
UnkTexMtxFunc data_0209b3a8[4] = {func_02018c3c, func_020190cc, func_02019794, func_02019dbc}; // indexed by texMtxMode

// Executes SBC commands until the end flag is set
void G3d_RenderSBCCommands(NNSG3dRS* rs) {
    do {
        rs->flag &= ~0x40;
        data_0209b4b8[*rs->c & 0x1f](rs, *rs->c & 0xe0);
    } while (!(rs->flag & 0x20));
}

// Sets up a render state for a render object and runs its SBC
static inline NNSG3dResDict* GetNodeInfo(NNSG3dResMdl* mdl) {
    return mdl != NULL ? &mdl->nodeInfo : NULL;
}

static inline NNSG3dResMat* GetMat(NNSG3dResMdl* mdl) {
    if (mdl != NULL && mdl->ofsMat != 0) {
        return (NNSG3dResMat*)((u8*)mdl + mdl->ofsMat);
    }
    return NULL;
}

static inline NNSG3dResShp* GetShp(NNSG3dResMdl* mdl) {
    if (mdl != NULL && mdl->ofsShp != 0) {
        return (NNSG3dResShp*)((u8*)mdl + mdl->ofsShp);
    }
    return NULL;
}

void func_020149e4(NNSG3dRS* rs, NNSG3dRenderObj* obj) {
    MI_CpuFill(0, rs, sizeof(NNSG3dRS));
    rs->isMatCached[2] = 1;
    rs->flag = 1;

    if (obj->ptrUserSbc) {
        rs->c = obj->ptrUserSbc;
    } else {
        rs->c = (u8*)obj->resMdl + obj->resMdl->ofsSbc;
    }
    rs->pRenderObj = obj;
    rs->pResNodeInfo = GetNodeInfo(obj->resMdl);
    rs->pResMat = GetMat(obj->resMdl);
    rs->pResShp = GetShp(obj->resMdl);
    rs->funcJntScale = data_0209b39c[obj->resMdl->info.scalingRule];
    rs->funcJntMtx = data_0209b390[obj->resMdl->info.scalingRule];
    rs->funcTexMtx = data_0209b3a8[obj->resMdl->info.texMtxMode];
    rs->posScale = obj->resMdl->info.posScale;
    rs->invPosScale = obj->resMdl->info.invPosScale;

    if (obj->cbFunc && obj->cbCmd < 32) {
        rs->cbVecFunc[obj->cbCmd] = obj->cbFunc;
        rs->cbVecTiming[obj->cbCmd] = obj->cbTiming;
    }

    if (obj->flag & 1) {
        rs->flag |= 0x80;
    }
    if (obj->flag & 2) {
        rs->flag |= 0x100;
    }
    if (obj->flag & 4) {
        rs->flag |= 0x200;
    }
    if (obj->flag & 8) {
        rs->flag |= 0x400;
    }

    if (obj->cbInitFunc) {
        obj->cbInitFunc(rs);
    }

    G3d_RenderSBCCommands(rs);
    obj->flag &= ~1;
}

// Sets the hint bits of all the nodes/materials animated by an animation list
void func_02014b28(u32* hint, const NNSG3dAnmObj* anm) {
    while (anm) {
        int i;
        for (i = 0; i < anm->numMapData; i++) {
            if (anm->mapData[i] & 0x100) {
                hint[i >> 5] |= 1 << (i & 0x1f);
            }
        }
        anm = anm->next;
    }
}

void G3d_Render(NNSG3dRenderObj* obj) {
    NNSG3dRS rs;

    if ((obj->flag & 0x10) == 0x10) {
        func_0200f74c(0, obj->hintMatAnmExist, sizeof(obj->hintMatAnmExist));
        func_0200f74c(0, obj->hintJntAnmExist, sizeof(obj->hintJntAnmExist));
        func_0200f74c(0, obj->hintVisAnmExist, sizeof(obj->hintVisAnmExist));
        if (obj->anmMat) {
            func_02014b28(obj->hintMatAnmExist, obj->anmMat);
        }
        if (obj->anmJnt) {
            func_02014b28(obj->hintJntAnmExist, obj->anmJnt);
        }
        if (obj->anmVis) {
            func_02014b28(obj->hintVisAnmExist, obj->anmVis);
        }
        obj->flag &= ~0x10;
    }

    if (data_020a6a04) {
        func_020149e4(data_020a6a04, obj);
    } else {
        data_020a6a04 = &rs;
        func_020149e4(&rs, obj);
        data_020a6a04 = NULL;
    }
}
