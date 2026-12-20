#include "fx_internal.h"

// Initializes the fixed-point library (nothing to do)
#pragma thumb on
void FX_Init(void) {
}

// v1 * v2 in 20.12 fixed point, rounded
#pragma thumb off
s32 FX_MulFunc(s32 v1, s32 v2) {
    return (s32)(((s64)v1 * v2 + 0x800) >> 12);
}

// v32 * v64c (v64c: 32.32 fixed point), rounded
s32 FX_Mul32x64c(s32 v32, s64 v64c) {
    return (s32)((v64c * v32 + 0x80000000LL) >> 32);
}
