#pragma once

// C++ subset of nitro/fs.h
struct FSFile {
    char unk_00[0x24];
    unsigned int startRomOffset;                // 0x24
    unsigned int endRomOffset;                  // 0x28
    char unk_2c[0x1c];
};

// FSFileID / FSOverlayInfo of nitro/fs (FS_FileIdentifier / UnkOverlayInfo on the C side)
struct FSFileID {
    void* arc;                                  // 0x00
    unsigned int file_id;                       // 0x04
};

struct FSOverlayInfo {
    unsigned int id;                            // 0x00
    void* ram_address;                          // 0x04
    unsigned int ram_size;                      // 0x08
    unsigned int bss_size;                      // 0x0C
    void* sinit_init;                           // 0x10
    void* sinit_init_end;                       // 0x14
    unsigned int file_id;                       // 0x18
    unsigned int compressed;                    // 0x1C
    int target;                                 // 0x20
    FSFileID file_pos;                          // 0x24
};

extern "C" {
    int FS_LoadOverlayInfo(FSOverlayInfo* info, int target, unsigned int overlayID);
    FSFileID FS_GetOverlayFileID(FSOverlayInfo* info);
    int FS_ClearOverlayImage(FSOverlayInfo* info);
    void func_0200acf8(FSOverlayInfo* info);    // FS_StartOverlay
    void func_0200a5f0(FSFile* file);           // FS_InitFile
    int func_0200a77c(FSFile* file, FSFileID id);  // FS_OpenFileFast
    int func_0200a7f0(FSFile* file);            // FS_CloseFile
    int func_0200a818(FSFile* file);            // FS_WaitAsync
    int func_0200a8e0(FSFile* file, void* buf, int size);  // FS_ReadFileAsync
    int FS_LoadOverlay(void* overlay, unsigned int overlayID);
    int FS_UnloadOverlay(void* overlay, unsigned int overlayID);
    unsigned int FS_TryLoadTable(void* buf, unsigned int size);
    void func_0200a5f0(FSFile* file);           // FS_InitFile
    int func_0200a7c4(FSFile* file, const char* path);  // FS_OpenFile
    int func_0200a7f0(FSFile* file);            // FS_CloseFile
    int func_0200a8ec(FSFile* file, void* buf, int size);  // FS_ReadFile
    int func_0200a8f8(FSFile* file, int pos, int mode);     // FS_SeekFile
}
