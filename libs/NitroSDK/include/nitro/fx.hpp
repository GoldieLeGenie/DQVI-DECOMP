#pragma once

typedef int fx32;
typedef short fx16;
typedef long long fx64;

#define FX32_SHIFT 12
#define FX32_ONE ((fx32)(1 << FX32_SHIFT))

extern "C" fx32 FX_MulFunc(fx32 v1, fx32 v2);

// this game's SDK calls FX_MulFunc instead of multiplying inline (a macro: as an inline
// function the calls of an argument list come out in another order)
#define FX_Mul(v1, v2) FX_MulFunc((v1), (v2))

struct VecFx32 {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct VecFx16 {
    fx16 x;
    fx16 y;
    fx16 z;
};

extern "C" void VEC_Normalize(const VecFx32* src, VecFx32* dst);   // VEC_Normalize
extern "C" void VEC_Subtract(const VecFx32* a, const VecFx32* b, VecFx32* ab);   // VEC_Subtract
extern "C" fx32 VEC_Distance(const VecFx32* a, const VecFx32* b);   // VEC_Distance
extern "C" void VEC_Fx16Normalize(const VecFx16* src, VecFx16* dst);   // VEC_Fx16Normalize

struct MtxFx43 {
    fx32 m[4][3];
};

struct MtxFx22 {
    fx32 m[2][2];
};

extern "C" void MTX_Identity22_(MtxFx22* m);   // MTX_Identity22_

struct MtxFx33 {
    fx32 m[3][3];
};

extern "C" void MTX_Identity33_(MtxFx33* m);   // MTX_Identity33_
extern "C" {
    void MTX_ScaleApply33(const MtxFx33* src, MtxFx33* dst, fx32 x, fx32 y, fx32 z);     // MTX_ScaleApply33
    void MTX_RotX33_(MtxFx33* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotX33_
    void MTX_RotY33_(MtxFx33* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotY33_
    void MTX_RotZ33_(MtxFx33* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotZ33_
    void MTX_Concat33(const MtxFx33* a, const MtxFx33* b, MtxFx33* ab);
    void MTX_MultVec33(const VecFx32* vec, const MtxFx33* m, VecFx32* dst);            // MTX_MultVec33
    void VEC_Add(const VecFx32* a, const VecFx32* b, VecFx32* ab);               // VEC_Add
    fx32 VEC_DotProduct(const VecFx32* a, const VecFx32* b);                            // VEC_DotProduct
    fx32 VEC_Mag(const VecFx32* v);                                              // VEC_Mag
    void VEC_CrossProduct(const VecFx32* a, const VecFx32* b, VecFx32* axb);              // VEC_CrossProduct
    void VEC_MultAdd(fx32 a, const VecFx32* v1, const VecFx32* v2, VecFx32* dst);    // VEC_MultAdd
}

struct MtxFx44 {
    fx32 m[4][4];
};

extern "C" void MTX_ScaleApply43(const MtxFx43* src, MtxFx43* dst, fx32 x, fx32 y, fx32 z);   // MTX_ScaleApply43
extern "C" {
    void MTX_Identity43_(MtxFx43* m);                                                     // MTX_Identity43_
    void MTX_RotX43_(MtxFx43* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotX43_
    void MTX_RotY43_(MtxFx43* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotY43_
    void MTX_RotZ43_(MtxFx43* m, fx32 sinVal, fx32 cosVal);                          // MTX_RotZ43_
    void MTX_Concat43(const MtxFx43* a, const MtxFx43* b, MtxFx43* ab);               // MTX_Concat43
    void MTX_MultVec43(const VecFx32* vec, const MtxFx43* m, VecFx32* dst);            // MTX_MultVec43
    void MTX_LookAt(const VecFx32* camPos, const VecFx32* camUp, const VecFx32* target, MtxFx43* mtx);   // MTX_LookAt
    void MTX_PerspectiveW(unsigned int fovySin, unsigned int fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, MtxFx44* mtx);   // MTX_PerspectiveW
    void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44* mtx);  // MTX_OrthoW
}
