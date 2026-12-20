#pragma once

// sleep callback of the PM library
struct UnkPmSleepCallback {
    void (*func_)(void* arg);                   // 0x00
    void* arg_;                                 // 0x04
    UnkPmSleepCallback* next_;                  // 0x08
};

// PM functions without a name in the libs headers
extern "C" {
    void func_02011a00(unsigned int trigger, unsigned int logic, unsigned int keyPattern);  // go to sleep mode
    int func_02011d5c(int on);                  // LCD power
    int func_020791f4(void);                    // LCD power state
    int func_02011d70(void);                    // DQ VI: LCD power state
    void func_02011e04(UnkPmSleepCallback* info);   // add a pre-sleep callback
    void func_02011e24(UnkPmSleepCallback* info);   // add a post-sleep callback
}
