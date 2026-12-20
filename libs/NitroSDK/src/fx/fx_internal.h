#ifndef FX_INTERNAL_H
#define FX_INTERNAL_H

#include <nitro/types.h>
#include <nitro/reg.h>
#include <nitro/fx/fx_matrix.h>

typedef struct {
    s32 _00, _01;
    s32 _10, _11;
} UnkMtx22;

typedef struct {
    s16 x, y, z;
} UnkVecFx16;

/* fx_division */
s32  FX_Divide(s32 numer, s32 denom);
s32  FX_Inverse(s32 denom);
s64  FX_Divide64(s32 denom);
s32  FX_Sqrt(s32 value);
s64  FX_GetDivResultFx64c(void);
s32  FX_GetDivResult(void);
void FX_InvAsync(s32 denom);
s32  FX_GetSqrtResult(void);
void FX_DivAsync(s32 numer, s32 denom);

/* matrix */
void MTX_Identity22_(UnkMtx22* m);
void MTX_Identity33_(Mtx33* m);
void MTX_ScaleApply33(const Mtx33* src, Mtx33* dst, s32 x, s32 y, s32 z);
void MTX_RotX33_(Mtx33* m, s32 sinVal, s32 cosVal);
void MTX_RotY33_(Mtx33* m, s32 sinVal, s32 cosVal);
void MTX_RotZ33_(Mtx33* m, s32 sinVal, s32 cosVal);
void MTX_Concat33(const Mtx33* a, const Mtx33* b, Mtx33* ab);
void MTX_MultVec33(const Vec* vec, const Mtx33* m, Vec* dst);
void MTX_Identity43_(Mtx43* m);
void func_0200b2a8(const Mtx43* src, Mtx44* dst);
void MTX_ScaleApply43(const Mtx43* src, Mtx43* dst, s32 x, s32 y, s32 z);
void MTX_RotX43_(Mtx43* m, s32 sinVal, s32 cosVal);
void MTX_RotY43_(Mtx43* m, s32 sinVal, s32 cosVal);
void MTX_RotZ43_(Mtx43* m, s32 sinVal, s32 cosVal);
s32  func_0200b368(const Mtx43* src, Mtx43* dst);
void MTX_Concat43(const Mtx43* a, const Mtx43* b, Mtx43* ab);
void MTX_MultVec43(const Vec* vec, const Mtx43* m, Vec* dst);
void func_0200bb70(Mtx44* m);
void func_0200bb9c(const Mtx44* src, Mtx43* dst);
void func_0200bbd0(const Mtx44* a, const Mtx44* b, Mtx44* ab);
void MTX_PerspectiveW(s32 fovySin, s32 fovyCos, s32 aspect, s32 n, s32 f, s32 scaleW, Mtx44* mtx);
void MTX_OrthoW(s32 t, s32 b, s32 l, s32 r, s32 n, s32 f, s32 scaleW, Mtx44* mtx);

/* vector */
void VEC_Add(const Vec* a, const Vec* b, Vec* ab);
void VEC_Subtract(const Vec* a, const Vec* b, Vec* ab);
s32  VEC_DotProduct(const Vec* a, const Vec* b);
void VEC_CrossProduct(const Vec* a, const Vec* b, Vec* axb);
s32  VEC_Mag(const Vec* v);
void VEC_Normalize(const Vec* src, Vec* dst);
void VEC_Fx16Normalize(const UnkVecFx16* src, UnkVecFx16* dst);
void VEC_MultAdd(s32 a, const Vec* v1, const Vec* v2, Vec* dst);
s32  VEC_Distance(const Vec* a, const Vec* b);

void MI_CpuCopy48(const void* src, void* dest);

#endif
