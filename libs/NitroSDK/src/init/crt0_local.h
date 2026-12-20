#ifndef CRT0_LOCAL_H
#define CRT0_LOCAL_H

// Module parameter block at 0x02000b9c (0x3c bytes, right after the startup code), read by Entry (_start),
// do_autoload and the ROM tools
typedef struct ModuleParams {
    /* 0x00 */ void*         autoload_list;         // autoload block list {dest, size, bss size}
    /* 0x04 */ void*         autoload_list_end;
    /* 0x08 */ void*         autoload_start;        // data of the first autoload block
    /* 0x0c */ void*         bss_start;
    /* 0x10 */ void*         bss_end;
    /* 0x14 */ void*         compressed_static_end; // 0 = static module not compressed
    /* 0x18 */ unsigned long sdk_version;
    /* 0x1c */ unsigned long magic_be;
    /* 0x20 */ unsigned long magic_le;
    /* 0x24 */ char          backup_id[24];         // backup device id string
} ModuleParams;

// _start_ModuleParams in the SDK: dsd finds the block by the name BuildInfo
extern ModuleParams BuildInfo;

// Autoload block list: written by the ROM builder after the static module (inside the .bss address range)
extern unsigned char data_020a2e20[];
extern unsigned char data_020a2e38[];

// Static .bss bounds (linker script symbols)
extern unsigned char ARM9_BSS_START[];
extern unsigned char ARM9_BSS_END[];

// DTCM base (0x027e0000) and DTCM base + 0x21 (protection region 2 setting), linker-provided addresses
extern unsigned char data_027e0000[];

void _fp_init(void); // _fp_init (libs/Runtime/src/runtime_init.c)
void NitroStartUp(void);
void __call_static_initializers(void);
void func_01ff80b4(void); // IRQ handler (ITCM)
int  main(void);

void Entry(void); // _start in the SDK
void MIi_UncompressBackward(void* bottom);
void AutoloadCallback(void* argv[]); // _start_AutoloadDoneCallback in the SDK (name needed by dsd)
void OSi_ReferSymbol(void* symbol); // OSi_ReferSymbol (name kept: libs/NitroSDK/src/card/card_backup.c uses it)

#endif
