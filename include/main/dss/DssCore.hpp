#pragma once
#include <globaldefs.h>

// debug text 
struct DebugConsole {
    DebugConsole() { init(); }   // DQ VI: inline (__sinit_DssCore.cpp calls init)
    void init();                    // init
    void reset();                    // clear
    void clear();                    // clear
    void clearRect(int x, int y, int w, int h);  // clear a rect
    void print(int x, int y, const char* str);
    void printf(int x, int y, const char* format, ...);
};

extern DebugConsole g_DebugConsole;
extern int g_mainExArenaEnabled;                // main extended arena enabled
extern int g_fileLoadTick;                      // DQ VI: ticks spent in the last dss::File::readRomFile

void initDebugHook();
void updateDebugHook();
int getTick();                         // tick count
void dssVBlankIntr();                        // V-blank interrupt
void initSystem(int exArena);             // OS/system init
void clearVram();                        // clear the VRAM, OAM and palettes
bool isNitroConsole();                          // DQ VI
bool isDebuggerConsole();                       // DQ VI
unsigned int roundDown(unsigned int value, unsigned int align);  // round down
void resetBgObjVram();                        // reset the BG/OBJ VRAM
void setMainBrightness(int brightness);          // main screen master brightness
void setSubBrightness(int brightness);          // sub screen master brightness

extern "C" {
    unsigned long long func_02091e7c(void);     // OS_GetTick
    void func_020110ec(void);
    void FX_Init(void);
    void GX_SetDefaultDMA(int dma);
    void func_02091de4(void);
    void func_02090830(int type, void (*function)());   // OS_SetIrqFunction
    void func_0209096c(int mask);               // OS_EnableIrqMask
    void func_0200a5d8(int dma);                // FS_Init
    void func_0201a854(void);
    void func_02075b38(void);
    void func_02075cd8(void);
    void func_02075c44(void);
    void func_02075d70(void);
    void func_0201658c(void);
    void func_0207438c(void* reg, int brightness);  // master brightness
}

// LZ77 streaming decompression
struct MIUncompContextLZ {
    char contextData[0x14];
};

extern "C" {
    void func_0200fdfc(MIUncompContextLZ* context, void* dest, const void* header);  // MI_InitUncompContextLZ
    int func_0200fe24(MIUncompContextLZ* context, const void* data, unsigned int len);  // MI_ReadUncompLZ8
}
