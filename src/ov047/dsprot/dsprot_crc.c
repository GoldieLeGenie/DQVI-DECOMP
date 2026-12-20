// DS Protect runtime (ov047): CRC-32 variant (the polynomial is applied when the low bit is clear).
#include "ov047/dsprot.h"

#define CRC_STEP(c)                         \
    if ((c) & 1) {                          \
        (c) >>= 1;                          \
    } else {                                \
        (c) = ((c) >> 1) ^ 0xedb88320;      \
    }

u32 DSProt_Crc32(const u8* data, u32 size) {
    u32 crc = 0xffffffff;

    while (size-- != 0) {
        crc ^= *data++;
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
        CRC_STEP(crc)
    }
    return ~crc;
}
