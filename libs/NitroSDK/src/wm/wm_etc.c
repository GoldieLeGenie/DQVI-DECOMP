#include "wm_internal.h"

#pragma thumb on

u16 data_020a6720[0x40] ATTRIBUTE_ALIGN(32); // game info send buffer

typedef struct UnkWmSetLifeTimeReq {
    u16 apiid;
    u16 arg0;
    u16 arg1;
    u16 arg2;
    u16 arg3;
} UnkWmSetLifeTimeReq;

u32 func_02013704(UnkWmCallbackFunc callback, const u16* userGameInfo, u16 size, u32 ggid, u16 tgid, u8 attr) {
    u32 result = func_0201228c(2, 7, 9);

    if (result != 0) {
        return result;
    }
    if (userGameInfo == NULL) {
        return 6;
    }
    if (size > 0x70) {
        return 6;
    }
    MI_CpuCopyU16(userGameInfo, data_020a6720, size);
    DC_CleanRange(data_020a6720, size);
    func_02012128(24, callback);
    result = func_02012174(24, 5, data_020a6720, size, ggid, tgid, attr);
    if (result != 0) {
        return result;
    }
    return 2;
}

u32 func_02013774(UnkWmCallbackFunc callback, u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    UnkWmSetLifeTimeReq req;
    UnkWmArm9Buf* p = func_0201223c();
    u32 result = func_0201228c(1, 2);

    if (result != 0) {
        return result;
    }
    func_02012128(30, callback);
    req.apiid = 30;
    req.arg0 = arg0;
    req.arg1 = arg1;
    req.arg2 = arg2;
    req.arg3 = arg3;
    result = func_020121f0(&req, sizeof(UnkWmSetLifeTimeReq));
    if (result != 0) {
        return result;
    }
    return 2;
}
