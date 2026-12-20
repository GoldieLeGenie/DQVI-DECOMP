#include "../nns_internal.h"


/* default texture VRAM allocator: always fails */
#pragma thumb on
u32 func_02019f44(u32 szByte, BOOL is4x4comp, u32 opt)
{
    return 0;
}

/* default texture VRAM free: always fails */
int func_02019f48(u32 key)
{
    return -1;
}

/* default palette VRAM allocator: always fails */
u32 func_02019f50(u32 szByte, BOOL is4pltt, u32 opt)
{
    return 0;
}

/* default palette VRAM free: always fails */
int func_02019f54(u32 key)
{
    return -1;
}

/* Current VRAM allocator functions (replaced by the linked VRAM managers, gfd_lnktex.c / gfd_lnkpltt.c).
   The definition order gives the ROM data layout (texture alloc, texture free, palette alloc, palette free). */
u32 (*data_0209b5a0)(u32 szByte, BOOL is4pltt, u32 opt) = func_02019f50;
int (*data_0209b59c)(u32 key) = func_02019f48;
u32 (*data_0209b598)(u32 szByte, BOOL is4x4comp, u32 opt) = func_02019f44;
int (*data_0209b5a4)(u32 key) = func_02019f54;
