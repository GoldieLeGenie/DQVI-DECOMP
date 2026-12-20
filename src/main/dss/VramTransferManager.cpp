#include "main/dss/VramTransferManager.hpp"
#include "nitro/os.hpp"

// work areas of the texture and palette VRAM managers, defined in reverse order
// so that the palette one comes first in .bss
static unsigned int sTexVramWork[0x200];
static unsigned int sPlttVramWork[0x200];
VramTransferManager g_VramTransferManager;


ARM VramTransferManager::VramTransferManager()
{
    texUsed_ = 0;
    transferPending_ = 0;
    vblankTransfer_ = 1;
}

ARM VramTransferManager::~VramTransferManager()
{
}

ARM void VramTransferManager::initTransferQueue()
{
    func_0201a1dc(tasks_, 0x80);
}


ARM void VramTransferManager::initVramManagers(int texSize, int plttSize)
{
    texSize_ = texSize;
    texUsed_ = 0;
    plttUsed_ = 0;
    texVramFree_ = texSize;
    func_0201a508(texSize, 0, sTexVramWork, func_0201a504(0x80), 1);
    if (texSize_ == 0x40000) {
        int handle1 = allocTexVram(0x20000);
        int handle2 = allocTexVram(0x20000);
        freeTexVram(handle1);
        freeTexVram(handle2);
    }
    func_0201a72c(plttSize, sPlttVramWork, func_0201a728(0x80), 1);
}

ARM void VramTransferManager::onPartTerminate()
{
}

ARM int VramTransferManager::allocTexVram(int size)
{
    return (*data_0209b598)(size, 0, 0);
}

ARM void VramTransferManager::freeTexVram(unsigned int handle)
{
    (*data_0209b59c)(handle);
}

ARM int VramTransferManager::getTexVramAddr(unsigned int handle)
{
    return (handle & 0xffff) << 3;
}

ARM int VramTransferManager::getTexVramSize(unsigned int handle)
{
    return ((handle & 0x7fff0000) >> 16) << 4;
}

ARM int VramTransferManager::allocPlttVram(int size)
{
    int handle = (*data_0209b5a0)(size, 0, 0);
    plttUsed_ += size;
    return handle;
}

ARM void VramTransferManager::freePlttVram(unsigned int handle)
{
    (*data_0209b5a4)(handle);
    plttUsed_ -= getPlttVramSize(handle);
}

ARM int VramTransferManager::getPlttVramAddr(unsigned int handle)
{
    return (handle & 0xffff) << 3;
}

ARM int VramTransferManager::getPlttVramSize(unsigned int handle)
{
    return ((handle & 0xffff0000) >> 16) << 3;
}

ARM void VramTransferManager::transferToVram(int type, void* src, int address, unsigned int size, int flag)
{
    if (vblankTransfer_ != 0) {
        func_0201a234(type, address, src, size);
        if (flag != 0) {
            doTransfers();
        }
        return;
    }
    if (flag != 0 && func_0201a278() != 0) {
        OS_Wait();
        doTransfers();
        while ((int)*(volatile unsigned short*)0x04000006 > 1) {
        }
    }
    unsigned int remain = size;
    do {
        unsigned int length;
        if (remain > 0x8000) {
            length = 0x8000;
            flag = 1;
        } else {
            length = remain;
        }
        func_0201a234(type, address, src, length);
        if (flag != 0) {
            OS_Wait();
            doTransfers();
            while ((int)*(volatile unsigned short*)0x04000006 > 1) {
            }
        }
        address += length;
        src = (unsigned char*)src + length;
        remain -= length;
    } while (remain != 0);
}

ARM void VramTransferManager::doTransfers()
{
    func_0201a1f4();
    transferPending_ = 0;
}
