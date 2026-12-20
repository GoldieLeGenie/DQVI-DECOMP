#include "g3d_internal.h"

#pragma thumb on

UnkGeState data_020a9708;

// Sets the geometry command buffer (only when none is set)
void func_020163bc(NNSG3dGeBuffer* buf) {
    if (data_020a9708.buf == NULL) {
        buf->idx = 0;
        data_020a9708.buf = buf;
    }
}

// Flushes and releases the geometry command buffer
NNSG3dGeBuffer* func_020163d0(void) {
    NNSG3dGeBuffer* buf;
    func_020163e4();
    buf = data_020a9708.buf;
    data_020a9708.buf = NULL;
    return buf;
}

// Sends the buffered geometry commands to the FIFO
void func_020163e4(void) {
    if (data_020a9708.busy) {
        func_0201641c();
    }
    if (data_020a9708.buf && data_020a9708.buf->idx) {
        MI_CpuFillFromSrc(&data_020a9708.buf->data[0], &REG_GFX_FIFO, data_020a9708.buf->idx * 4);
        data_020a9708.buf->idx = 0;
    }
}

// Waits for the end of a display list transfer
void func_0201641c(void) {
    while (data_020a9708.busy) {
    }
}

// Display list transfer end callback
void func_0201642c(void* arg) {
    *(u32*)arg = 0;
}

void func_02016434(u32 flag) {
    data_020a9708.useDmaAsync = flag;
}

// Sends a display list
void func_02016440(const u32* dl, u32 size) {
    if (size < 0x100 || GXi_DmaId == (u32)-1) {
        func_020164b0(*dl, dl + 1, (size >> 2) - 1);
    } else {
        func_020163e4();
        data_020a9708.busy = 1;
        if (data_020a9708.useDmaAsync) {
            func_0200f664(GXi_DmaId, dl, size, func_0201642c, (void*)&data_020a9708.busy);
        } else {
            func_0200f4f8(GXi_DmaId, dl, size, func_0201642c, (void*)&data_020a9708.busy);
        }
    }
}

// Sends (or buffers) a geometry command with its parameters
void func_020164b0(u32 op, const void* args, u32 num) {
    if (data_020a9708.buf) {
        if (data_020a9708.busy) {
            u32 idx = data_020a9708.buf->idx;
            if (idx + 1 + num <= 0xc0) {
                data_020a9708.buf->idx = idx + 1;
                data_020a9708.buf->data[idx] = op;
                if (num) {
                    MI_CpuCopy(args, &data_020a9708.buf->data[data_020a9708.buf->idx], num * 4);
                    data_020a9708.buf->idx += num;
                }
                return;
            }
        }
        if (data_020a9708.buf->idx) {
            func_020163e4();
        } else if (data_020a9708.busy) {
            func_0201641c();
        }
    } else if (data_020a9708.busy) {
        func_0201641c();
    }
    REG_GFX_FIFO = op;
    MI_CpuFillFromSrc(args, &REG_GFX_FIFO, num * 4);
}

// Gets the current position/vector matrices
void func_02016538(MtxFx43* m, MtxFx33* n) {
    MtxFx44 tmp;

    func_020163e4();
    REG_GFX_FIFO_MATRIX_MODE = 0;
    REG_GFX_FIFO_MATRIX_PUSH = 0;
    REG_GFX_FIFO_MATRIX_IDENTITY = 0;

    if (m) {
        while (func_0200e0a8(&tmp)) {
        }
        func_0200bb9c(&tmp, m);
    }
    if (n) {
        while (func_0200e0cc(n)) {
        }
    }

    REG_GFX_FIFO_MATRIX_POP = 1;
    REG_GFX_FIFO_MATRIX_MODE = 2;
}
