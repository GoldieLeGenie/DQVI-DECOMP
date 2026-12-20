#include "main/dss/OverlaySlot.hpp"
#include "nitro/fs.hpp"
#include "main/dss/Pad.hpp"

ARM OverlaySlot::OverlaySlot()
{
    loaded_ = 0;
    id_ = 0;
}

ARM OverlaySlot::~OverlaySlot()
{
}

ARM void OverlaySlot::load(int id, int byChunks)
{
    unload();
    if (byChunks == 0) {
        loadOverlay(id);
    } else {
        loadOverlayByChunks(id);
    }
    loaded_ = 1;
    id_ = id;
}

ARM void OverlaySlot::unload()
{
    if (loaded_ == 0) {
        return;
    }
    FS_UnloadOverlay(NULL, id_);
    loaded_ = 0;
}

ARM void loadOverlay(int id)
{
    FS_LoadOverlay(NULL, id);
}

// loads the overlay itself, 0x800 bytes at a time
ARM void loadOverlayByChunks(int id)
{
    FSOverlayInfo info;
    FSFile file;
    FS_LoadOverlayInfo(&info, 0, id);
    func_0200a5f0(&file);
    func_0200a77c(&file, FS_GetOverlayFileID(&info));
    FS_ClearOverlayImage(&info);
    unsigned char* dst = (unsigned char*)info.ram_address;
    unsigned int read = 0;
    while (read < file.endRomOffset - file.startRomOffset) {
        int size = func_0200a8e0(&file, dst, 0x800);
        func_0200a818(&file);
        read += size;
        dst += 0x800;
    }
    func_0200a7f0(&file);
    func_0200acf8(&info);
}

ARM void unloadOverlay(int id)
{
    FS_UnloadOverlay(NULL, id);
}

unsigned int g_padLockKey = 0x120071fe;

ARM void dss::Pad::setInputWait(int frames)
{
    inputWait_ = frames;
}

ARM int isPadInputBlocked()
{
    return g_padLockKey == 0x1200f1fe;
}
