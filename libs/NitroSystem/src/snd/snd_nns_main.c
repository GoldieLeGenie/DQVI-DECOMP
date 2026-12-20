// Keep the complete SDK sound state, including its reserved work buffer.
#pragma define_section sdk_state ".data" ".bss.keep" ".rodata" RW
#include "../nns_internal.h"

#pragma thumb on

typedef void (*UnkSleepCallbackFunc)(void* arg);

typedef struct UnkSleepCallbackInfo {
    UnkSleepCallbackFunc func;              /* 0x00 */
    void* arg;                              /* 0x04 */
    struct UnkSleepCallbackInfo* next;      /* 0x08 */
} UnkSleepCallbackInfo;

typedef struct UnkSndMainUnk {
    u8 unk_00[0x23d8];
} UnkSndMainUnk;

/* definition order chosen for the .bss layout (the compiler sorts the objects by size) */
__declspec(sdk_state) s8 data_020a9760;
__declspec(sdk_state) u32 data_02120904;
__declspec(sdk_state) UnkSleepCallbackInfo data_020a977c;         /* post-sleep callback */
__declspec(sdk_state) u32 data_02120908;
__declspec(sdk_state) BOOL data_0212090c;                         /* initialized */
__declspec(sdk_state) UnkSleepCallbackInfo data_020a9770;         /* pre-sleep callback */
__declspec(sdk_state) UnkSndMainUnk data_02120928;                /* not referenced by the code in the ROM */

void SND_Init(void);
void func_02011e14(UnkSleepCallbackInfo* info);
void func_02011e24(UnkSleepCallbackInfo* info);
void func_0201a99c(void);
void func_0201b3b8(void);
void func_0201ab34(void);
BOOL func_020107a4(u32 flag);
void func_0201abac(void);
void func_0201b3c8(void);
void func_0201c758(void);
BOOL func_020108d0(u32 flag);
void func_0201b4bc(void);
void func_02010534(u32 a, u32 b, u32 c, u32 d);
u32 func_02010a28(void);
void func_020109e4(u32 tag);
void func_0201b500(void);

void func_0201a8d4(void* arg);
void func_0201a8fc(void* arg);

void func_0201a854(void)
{
    if (data_0212090c) {
        return;
    }
    data_0212090c = TRUE;

    SND_Init();

    data_020a9770.func = func_0201a8d4;
    data_020a9770.arg = NULL;
    data_020a977c.func = func_0201a8fc;
    data_020a977c.arg = NULL;
    func_02011e14(&data_020a9770);
    func_02011e24(&data_020a977c);

    func_0201a99c();
    func_0201b3b8();
    func_0201ab34();

    data_020a9760 = -1;
    data_02120904 = 1;
}

void func_0201a8b0(void)
{
    while (func_020107a4(0)) {
    }

    func_0201abac();
    func_0201b3c8();
    func_0201c758();

    func_020108d0(0);
}

/* pre-sleep callback */
void func_0201a8d4(void* arg)
{
    u32 tag;

    func_0201b4bc();
    func_02010534(0, 0, 0, 0);
    tag = func_02010a28();
    func_020108d0(1);
    func_020109e4(tag);
}

/* post-sleep callback */
void func_0201a8fc(void* arg)
{
    func_0201b500();
}

/* Uses data_02120908 like the library code that is not linked into the ROM (keeps it in the pooled .bss). */
static void unkfunc_unused_24(void)
{
    data_02120908 = 0;
}
