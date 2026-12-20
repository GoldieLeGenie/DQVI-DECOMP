#include "wm_internal.h"

#pragma thumb on

u32 func_020128b0(void* buf, UnkWmCallbackFunc callback, u16 dmaNo) {
    return func_020128bc(buf, callback, dmaNo, 0);
}

u32 func_020128bc(void* buf, UnkWmCallbackFunc callback, u16 dmaNo, u32 flags) {
    UnkWmArm9Buf* p;
    u32 result = func_02011f8c(buf, dmaNo);

    if (result != 0) {
        return result;
    }
    func_02012128(0, callback);
    p = func_0201223c();
    result = func_02012174(0, 4, p->unk_000, p->status, p->unk_010, flags);
    if (result != 0) {
        return result;
    }
    return 2;
}

u32 func_020128f8(UnkWmCallbackFunc callback) {
    u32 result = func_0201225c();

    if (result != 0) {
        return result;
    }
    func_02012128(1, callback);
    result = func_02012174(1, 0);
    if (result != 0) {
        return result;
    }
    return 2;
}

u32 func_0201291c(UnkWmCallbackFunc callback) {
    u32 result = func_0201228c(1, 2);

    if (result != 0) {
        return result;
    }
    func_02012128(2, callback);
    result = func_02012174(2, 0);
    if (result != 0) {
        return result;
    }
    return 2;
}
