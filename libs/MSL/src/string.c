#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define K1 0x80808080
#define K2 0xFEFEFEFF

size_t strlen(const char* str) {
    int length = -1;
    do {
        length++;
    } while (*str++);
    return length;
}

char* strncpy(char* dest, const char* src, size_t n) {
    const char* p = src;
    char*       q = (char*)dest;

    n++;

    while (--n != 0) {
        if ((*q++ = *p++) == 0) {
            while (--n != 0) {
                *q++ = 0;
            }
            break;
        }
    }

    return dest;
}

int strncmp(char* str1, char* str2, size_t n) {
    const unsigned char* p1 = (unsigned char*)str1;
    const unsigned char* p2 = (unsigned char*)str2;
    unsigned int         c1, c2;

    n++;

    while (--n) {
        if ((c1 = *p1++) != (c2 = *p2++)) {
            return (c1 - c2);
        } else if (!c1) {
            break;
        }
    }

    return 0;
}

char* strchr(const char* str, int chr) {
    const char* p = str;
    char        c = chr;
    char        ch;

    while ((ch = *p++)) {
        if (ch == c) {
            return ((char*)(p - 1));
        }
    }

    return (c ? 0 : (char*)(p - 1));
}