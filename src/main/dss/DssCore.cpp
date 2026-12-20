#include "main/dss/DssCore.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/data/FileLoader.hpp"
#include "nitro/os.hpp"
#include "nitro/gx.h"
#include <stdio.h>

extern "C" {
    unsigned int func_020913a8(void);           // OS_GetConsoleType
    void func_0200de7c(void);
    void func_0200dfac(void);
    void GXx_SetMasterBrightness_(void* reg, int brightness);
}

DebugConsole g_DebugConsole;
static unsigned char s_fileHeaderBuffer[0x400] __attribute__((aligned(32)));
static unsigned char s_lzReadBuffer[0x800] __attribute__((aligned(32)));


ARM void initDebugHook()
{
}

ARM void updateDebugHook()
{
}

ARM int getTick()
{
    return func_02091e7c();
}

THUMB void DebugConsole::init()
{
}

THUMB void DebugConsole::reset()
{
    clear();
}

THUMB void DebugConsole::clear()
{
    clearScreenBuffer(getDebugScreenBuffer(), -1);
}

THUMB void DebugConsole::clearRect(int x, int y, int w, int h)
{
    clearScreenBufferRect(getDebugScreenBuffer(), x, y, w, h, -1);
}

THUMB void DebugConsole::print(int x, int y, const char* str)
{
    drawScreenBufferText(getDebugScreenBuffer(), x, y, str);
}

THUMB void DebugConsole::printf(int x, int y, const char* format, ...)
{
    char buf[0x41];
    va_list args;
    va_start(args, format);
    dss::vsnprintf(buf, sizeof(buf), format, args);
    drawScreenBufferText(getDebugScreenBuffer(), x, y, buf);
}

ARM void dssVBlankIntr()
{
    *(volatile unsigned int*)((unsigned int)data_027e0000 + 0x3ff8) |= 1;
}

ARM void initSystem(int exArena)
{
    if (exArena != 0) {
        OS_EnableMainExArena();
        g_mainExArenaEnabled = 1;
    }
    OS_InitAllSystems();
    func_020110ec();
    FX_Init();
    GX_SetPower(GX_POWER_ALL);
    GX_Init();
    GX_SetDefaultDMA(2);
    func_02091de4();
    OS_InitThread();
    GX_DispOff();
    GXS_DispOff();
    func_02090830(1, dssVBlankIntr);
    func_0209096c(1);
    OS_EnableIrq();
    func_0200a5d8(3);
    GX_VBlankIntr(TRUE);
    func_0201a854();
}

ARM void clearVram()
{
    GX_SetBankForLcdc(GX_VRAM_ALL);
    MI_CpuFill(0, (void*)0x06800000, 0xa4000);
    GX_DisableBankForLcdc();
    MI_CpuFill(0xc0, (void*)0x07000000, 0x400);
    MI_CpuFill(0xc0, (void*)0x07000400, 0x400);
    MI_CpuFill(0, (void*)0x05000000, 0x400);
    MI_CpuFill(0, (void*)0x05000400, 0x400);
}

// DQ VI: console type checks
ARM bool isNitroConsole()
{
    return (func_020913a8() & 0xf0000000) == 0x80000000;
}

ARM bool isDebuggerConsole()
{
    return (func_020913a8() & 0xf0000000) == 0x10000000;
}

ARM void dss::File::init(int)
{
    loadFsTable();
    readOffset_ = 0;
    readSize_ = 0;
}

ARM void dss::File::loadFsTable()
{
    unsigned int size = FS_TryLoadTable(NULL, 0);
    FS_TryLoadTable(allocAppHeap(&g_MainHeap, size, 0x20), size);
}

ARM int dss::File::loadToBuffer(const char* fname, void* dst, int a)
{
    int size;
    if (a == 0) {
        size = loadFileNormal(fname, dst);
        readOffset_ = 0;
    } else {
        size = loadFileSwitching(fname, dst);
        readOffset_ = 0;
    }
    DC_CleanAll();
    return size;
}

ARM int dss::File::loadPartToBuffer(const char* fname, void* dst, int offset, int size, int a)
{
    readOffset_ = offset;
    readSize_ = size;
    return loadToBuffer(fname, dst, a);
}

ARM int dss::File::loadFileNormal(const char* fname, void* dst)
{
    int size = readRomFile(fname, dst);
    DC_CleanAll();
    return size;
}

ARM int dss::File::loadFileSwitching(const char* fname, void* dst)
{
    int size = readRomFile(fname, dst);
    DC_CleanAll();
    return size;
}

ARM void* dss::File::allocAndLoad(const char* fname, int a, LoadSwitch sw)
{
    int size = 0;
    void* archive = 0;
    if (archive == 0) {
        size = getRomFileSize(fname);
    }
    size_ = size;
    void* p;
    if (a != 0) {
        p = allocAppHeap(&g_MainHeap, size, -0x20);
    } else {
        p = allocAppHeap(&g_MainHeap, size, 0x20);
    }
    loadToBuffer(fname, p, 0);
    return p;
}

ARM void* dss::File::loadCompressed(const char* fname, LoadSwitch sw, int b)
{
    void* p = 0;
    if (p == 0) {
        p = readCompressedFile(fname, b);
    }
    return p;
}

ARM int dss::File::getFileSize(const char* fname, LoadSwitch sw)
{
    int size = 0;
    void* archive = 0;
    if (archive == 0) {
        size = getRomFileSize(fname);
    }
    return size;
}

ARM int dss::File::getSize()
{
    return size_;
}

ARM bool dss::File::isExist(const char* fname, LoadSwitch sw)
{
    return getFileSize(fname, sw) != 0;
}

ARM unsigned int roundDown(unsigned int value, unsigned int align)
{
    return value & ~(align - 1);
}

ARM int dss::File::readRomFile(const char* fname, void* dst)
{
    g_fileLoadTick = func_02091e7c();
    func_0200a5f0(&file_);
    int ok = func_0200a7c4(&file_, fname);
    if (readOffset_ != 0) {
        func_0200a8f8(&file_, readOffset_, 0);
    }
    if (ok) {
        size_ = file_.endRomOffset - file_.startRomOffset;
        if (readSize_ != 0) {
            size_ = readSize_;
            readSize_ = 0;
        }
        int rest = size_;
        int chunk = 0x400;
        int* p = (int*)dst;
        while (true) {
            if (chunk <= rest) {
                rest -= chunk;
            } else {
                chunk = rest;
                rest = 0;
            }
            int read = func_0200a8ec(&file_, p, chunk);
            if (rest == 0 || read <= 0) {
                break;
            }
            p += chunk / 4;
        }
        func_0200a7f0(&file_);
    } else {
        size_ = 0;
    }
    g_fileLoadTick = (int)func_02091e7c() - g_fileLoadTick;
    return size_;
}

ARM void* dss::File::readCompressedFile(const char* fname, int top)
{
    unsigned char* buf = s_lzReadBuffer;
    MIUncompContextLZ context;
    func_0200a5f0(&file_);
    func_0200a7c4(&file_, fname);
    func_0200a8ec(&file_, buf, 4);
    size_ = *(unsigned int*)buf >> 8;
    void* dst;
    if (top != 0) {
        dst = allocAppHeap(&g_MainHeap, size_, -0x20);
    } else {
        dst = allocAppHeap(&g_MainHeap, size_, 0x20);
    }
    func_0200fdfc(&context, dst, buf);
    while (func_0200fe24(&context, buf, func_0200a8ec(&file_, buf, 0x400)) != 0) {
    }
    DC_CleanAll();
    func_0200a7f0(&file_);
    return dst;
}

ARM int dss::File::getRomFileSize(const char* fname)
{
    FSFile file;
    func_0200a5f0(&file);
    if (!func_0200a7c4(&file, fname)) {
        return 0;
    }
    return file.endRomOffset - file.startRomOffset;
}

ARM int dss::File::getUncompressedFileSize(const char* fname)
{
    FSFile file;
    func_0200a5f0(&file);
    if (!func_0200a7c4(&file, fname)) {
        return -1;
    }
    func_0200a8ec(&file, s_fileHeaderBuffer, 4);
    int size = *(unsigned int*)s_fileHeaderBuffer >> 8;
    func_0200a7f0(&file);
    return size;
}

ARM void resetBgObjVram()
{
    func_0200de7c();
    func_0200dfac();
    func_0201658c();
    *(volatile unsigned int*)0x04000000 &= ~0x07000000;
    *(volatile unsigned int*)0x04000000 &= ~0x38000000;
}

ARM void setMainBrightness(int brightness)
{
    GXx_SetMasterBrightness_((void*)0x0400006c, brightness);
}

ARM void setSubBrightness(int brightness)
{
    GXx_SetMasterBrightness_((void*)0x0400106c, brightness);
}

// Defined after their users so the code addresses them directly
// (g_DebugConsole stays at the top so .bss is emitted before the buffers)
int g_mainExArenaEnabled;
int g_fileLoadTick;
dss::File dss::g_File __attribute__((aligned(8)));

// __sinit_DssCore.cpp (g_DebugConsole ctor) is thumb
THUMB
