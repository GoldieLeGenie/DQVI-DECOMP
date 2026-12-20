#include <semihosting.h>

void _ExitProcess(void) {
    sys_Exit();
}

void* __clear(void* dst, unsigned long size) {
    char* ptr = (char*)dst;
    if (dst != 0 && size != 0) {
        do {
            *ptr++ = 0;
        } while (--size);
    }
    return dst;
}
