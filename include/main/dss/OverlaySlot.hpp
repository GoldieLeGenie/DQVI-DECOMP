#pragma once
#include <globaldefs.h>

// Overlay loaded on demand (one at a time)
struct OverlaySlot {
    int loaded_;                                // 0x00
    int id_;                                    // 0x04

    OverlaySlot();
    ~OverlaySlot();
    void load(int id, int byChunks);  // load (unloads the previous one); byChunks: loadOverlayByChunks
    void unload();                    // unload
};

extern OverlaySlot gPartOverlaySlot;            // DQ VI: unloaded by the battle part
extern OverlaySlot gWindowOverlaySlot;            // DQ VI: window overlay (loadWindowOverlay)
extern OverlaySlot gMaterielMenuOverlaySlot;            // DQ VI: second slot (loadMaterielMenuOverlay)

void loadWindowOverlay(int type, int byChunks);  // DQ VI (0x0201f504): 1 = ov011, 2 = ov010, 3 = ov012, 4 = ov013
void unloadWindowOverlay();                        // unload the window overlay
void loadMaterielMenuOverlay(int type);             // DQ VI (0x0201f58c): loads overlay 16 + type (0..5) in the second slot
void loadOverlay(int id);                  // FS_LoadOverlay
void unloadOverlay(int id);                  // FS_UnloadOverlay
void loadOverlayByChunks(int id);           // loads the overlay itself, 0x800 bytes at a time
int isPadInputBlocked();                         // g_padLockKey has bit 15 set

extern unsigned int g_padLockKey;
