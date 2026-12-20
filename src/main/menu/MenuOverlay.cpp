#pragma ipa file
#pragma thumb on
#include "main/menu/MenuOverlay.hpp"
#include "main/dss/DssUtils.hpp"

extern unsigned int OVERLAY_10_ID;
extern unsigned int OVERLAY_11_ID;
extern unsigned int OVERLAY_13_ID;
extern unsigned int OVERLAY_17_ID;
extern unsigned int OVERLAY_21_ID;

OverlaySlot gPartOverlaySlot;
OverlaySlot gWindowOverlaySlot;
OverlaySlot gMaterielMenuOverlaySlot;

static int s_windowType = -1;
static int s_materielMenuType = -1;

void loadWindowOverlay(int type, int byChunks)
{
    if (s_windowType != type) {
        switch (type) {
        case 1:
            gWindowOverlaySlot.load((int)&OVERLAY_11_ID, byChunks);
            break;
        case 2:
            gWindowOverlaySlot.load((int)&OVERLAY_10_ID, byChunks);
            break;
        case 3:
            gWindowOverlaySlot.load((int)&OVERLAY_12_ID, byChunks);
            break;
        case 4:
            gWindowOverlaySlot.load((int)&OVERLAY_13_ID, byChunks);
            break;
        }
        s_windowType = type;
    }
}

void unloadWindowOverlay()
{
    gWindowOverlaySlot.unload();
    s_windowType = -1;
}

void loadMaterielMenuOverlay(int type)
{
    if (s_materielMenuType != type) {
        switch (type) {
        case 0:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_16_ID, 0);
            break;
        case 1:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_17_ID, 0);
            break;
        case 2:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_18_ID, 0);
            break;
        case 3:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_19_ID, 0);
            break;
        case 4:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_20_ID, 0);
            break;
        case 5:
            gMaterielMenuOverlaySlot.load((int)&OVERLAY_21_ID, 0);
            break;
        }
        s_materielMenuType = type;
    }
}
