#include "gx_internal.h"

// DQ VI links the Thumb build of this file: only the two switch functions are ARM.
#pragma thumb on

/* BG screen / character base address getters */

void *func_0200d98c(void) {
    return (void *)(((REG_BG0CNT & 0x1f00) >> 8) * 0x800 + (((REG_DISPCNT_V & 0x38000000) >> 27) * 0x10000 + 0x6000000));
}

void *func_0200d9b8(void) {
    s32 blockOffset = (REG_BG0CNT_SUB & 0x1f00) >> 8;
    return (void *)(0x6200000 + blockOffset * 0x800);
}

void *func_0200d9d4(void) {
    return (void *)(((REG_BG1CNT & 0x1f00) >> 8) * 0x800 + (((REG_DISPCNT_V & 0x38000000) >> 27) * 0x10000 + 0x6000000));
}

void *func_0200da00(void) {
    s32 blockOffset = (REG_BG1CNT_SUB & 0x1f00) >> 8;
    return (void *)(0x6200000 + blockOffset * 0x800);
}

#pragma thumb off
void *func_0200da1c(void) {
    u32 bgMode = REG_DISPCNT_V & 7;
    u32 bgcnt  = REG_BG2CNT;
    u32 offset = ((REG_DISPCNT_V & 0x38000000) >> 27) * 0x10000;
    u32 block  = (bgcnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x6000000 + offset + block * 0x800);
    case 5:
        if (bgcnt & 0x80) {
            return (void *)(0x6000000 + block * 0x4000);
        } else {
            return (void *)(0x6000000 + offset + block * 0x800);
        }
    case 6:
        return (void *)0x6000000;
    default:
        return NULL;
    }
}

#pragma thumb on
void *func_0200daa0(void) {
    u32 bgMode = REG_DISPCNT_SUB_V & 7;
    u32 bgcnt  = REG_BG2CNT_SUB;
    u32 block  = (bgcnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x6200000 + block * 0x800);
    case 5:
        if (bgcnt & 0x80) {
            return (void *)(0x6200000 + block * 0x4000);
        } else {
            return (void *)(0x6200000 + block * 0x800);
        }
    case 6:
        return NULL;
    default:
        return NULL;
    }
}

#pragma thumb off
void *func_0200db04(void) {
    u32 bgMode = REG_DISPCNT_V & 7;
    u32 bgcnt  = REG_BG3CNT;
    u32 offset = ((REG_DISPCNT_V & 0x38000000) >> 27) * 0x10000;
    u32 block  = (bgcnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x6000000 + offset + block * 0x800);
    case 3:
    case 4:
    case 5:
        if (bgcnt & 0x80) {
            return (void *)(0x6000000 + block * 0x4000);
        } else {
            return (void *)(0x6000000 + offset + block * 0x800);
        }
    case 6:
        return NULL;
    default:
        return NULL;
    }
}

#pragma thumb on
void *func_0200db88(void) {
    u32 bgMode = REG_DISPCNT_SUB_V & 7;
    u32 bgcnt  = REG_BG3CNT_SUB;
    u32 block  = (bgcnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x6200000 + block * 0x800);
    case 3:
    case 4:
    case 5:
        if (bgcnt & 0x80) {
            return (void *)(0x6200000 + block * 0x4000);
        } else {
            return (void *)(0x6200000 + block * 0x800);
        }
    case 6:
        return NULL;
    default:
        return NULL;
    }
}

void *func_0200dbec(void) {
    return (void *)(((REG_BG0CNT & 0x3c) >> 2) * 0x4000 + (((REG_DISPCNT_V & 0x7000000) >> 24) * 0x10000 + 0x6000000));
}

void *func_0200dc14(void) {
    s32 blockOffset = (REG_BG0CNT_SUB & 0x3c) >> 2;
    return (void *)(0x6200000 + blockOffset * 0x4000);
}

void *func_0200dc2c(void) {
    return (void *)(((REG_BG1CNT & 0x3c) >> 2) * 0x4000 + (((REG_DISPCNT_V & 0x7000000) >> 24) * 0x10000 + 0x6000000));
}

void *func_0200dc54(void) {
    s32 blockOffset = (REG_BG1CNT_SUB & 0x3c) >> 2;
    return (void *)(0x6200000 + blockOffset * 0x4000);
}

void *func_0200dc6c(void) {
    s32 bgMode = REG_DISPCNT_V & 7;
    u32 bgcnt  = REG_BG2CNT;

    if (bgMode < 5 || !(bgcnt & 0x80)) {
        u32 offset = (REG_DISPCNT_V & 0x7000000) >> 24;
        u32 block  = (bgcnt & 0x3c) >> 2;
        return (void *)(0x6000000 + offset * 0x10000 + block * 0x4000);
    }
    return NULL;
}

void *func_0200dca8(void) {
    s32 bgMode = REG_DISPCNT_SUB_V & 7;
    u32 bgcnt  = REG_BG2CNT_SUB;

    if (bgMode < 5 || !(bgcnt & 0x80)) {
        u32 block = (bgcnt & 0x3c) >> 2;
        return (void *)(0x6200000 + block * 0x4000);
    }
    return NULL;
}

void *func_0200dcd4(void) {
    s32 bgMode = REG_DISPCNT_V & 7;
    u32 bgcnt  = REG_BG3CNT;

    if (bgMode < 3 || (bgMode < 6 && !(bgcnt & 0x80))) {
        u32 offset = (REG_DISPCNT_V & 0x7000000) >> 24;
        u32 block  = (bgcnt & 0x3c) >> 2;
        return (void *)(0x6000000 + offset * 0x10000 + block * 0x4000);
    }
    return NULL;
}

void *func_0200dd14(void) {
    s32 bgMode = REG_DISPCNT_SUB_V & 7;
    u32 bgcnt  = REG_BG3CNT_SUB;

    if (bgMode < 3 || (bgMode < 6 && !(bgcnt & 0x80))) {
        u32 block = (bgcnt & 0x3c) >> 2;
        return (void *)(0x6200000 + block * 0x4000);
    }
    return NULL;
}
