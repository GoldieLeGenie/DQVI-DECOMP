#include "gx_internal.h"

#define REG_GXFIFO (*(vu32 *)0x04000400)

void func_0200ee20(const void *src, volatile void *dest);
void func_0200ee44(const void *src, volatile void *dest);
void func_0200f888(const void *src, volatile void *dest);

/* Matrix load/multiply commands sent through the geometry FIFO */
#pragma thumb on
void func_0200de2c(const void *mtx) {
    REG_GXFIFO = 0x16;
    func_0200ee44(mtx, &REG_GXFIFO);
}

void func_0200de40(const void *mtx) {
    REG_GXFIFO = 0x17;
    func_0200ee20(mtx, &REG_GXFIFO);
}

void func_0200de54(const void *mtx) {
    REG_GXFIFO = 0x19;
    func_0200ee20(mtx, &REG_GXFIFO);
}

void func_0200de68(const void *mtx) {
    REG_GXFIFO = 0x1a;
    func_0200f888(mtx, &REG_GXFIFO);
}
