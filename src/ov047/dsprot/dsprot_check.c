// DS Protect runtime (ov047): the checks that hash the results of the (encrypted) test functions.
#include "ov047/dsprot.h"

/* Encrypted test stubs of this overlay, addressed as data (+0x1000 obfuscation). */
extern char func_ov047_0218d380[];
extern char func_ov047_0218d3bc[];
extern char func_ov047_0218d3f8[];
extern char func_ov047_0218d434[];
extern char func_ov047_0218d9b4[];
extern char func_ov047_0218d9f0[];
extern char func_ov047_0218dfc4[];
extern char func_ov047_0218e000[];
extern char func_ov047_0218e054[];
extern char func_ov047_0218e090[];

#define DSPROT_PTR(f) ((u32)((f) + 0x1000) + 0x320)
#define DSPROT_CALL(p) ((UnkDSProtCheck)((u32)(p) - 0x1320))()

u32 DSProt_RunChecks0(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[2] = 0;
    checks[0] = DSPROT_PTR(func_ov047_0218dfc4);
    checks[1] = DSPROT_PTR(func_ov047_0218d3f8);
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 241 != 0) {
        sum = callback(arg);
    }
    return sum;
}

u32 DSProt_RunChecks1(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[2] = 0;
    checks[0] = DSPROT_PTR(func_ov047_0218e000);
    checks[1] = DSPROT_PTR(func_ov047_0218d434);
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 251 == 0) {
        sum = callback(arg);
    }
    return sum;
}

u32 DSProt_RunChecks2(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[2] = 0;
    checks[0] = DSPROT_PTR(func_ov047_0218d9b4);
    checks[1] = DSPROT_PTR(func_ov047_0218d380);
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 241 != 0) {
        sum = callback(arg);
    }
    return sum;
}

u32 DSProt_RunChecks3(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[2] = 0;
    checks[0] = DSPROT_PTR(func_ov047_0218d9f0);
    checks[1] = DSPROT_PTR(func_ov047_0218d3bc);
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 251 == 0) {
        sum = callback(arg);
    }
    return sum;
}

u32 DSProt_RunChecks4(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[0] = DSPROT_PTR(func_ov047_0218e054);
    checks[1] = 0;
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 241 != 0) {
        sum = callback(arg);
    }
    return sum;
}

u32 DSProt_RunChecks5(UnkDSProtCallback callback, u32 arg) {
    u32 checks[32];
    u32* p;
    u32 sum;

    checks[0] = DSPROT_PTR(func_ov047_0218e090);
    checks[1] = 0;
    sum = 0x30eb87;
    p = checks;
    do {
        sum += DSPROT_CALL(*p);
    } while (*++p != 0);
    if (sum % 251 == 0) {
        sum = callback(arg);
    }
    return sum;
}
