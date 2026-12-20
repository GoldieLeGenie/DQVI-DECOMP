#pragma once
#include <globaldefs.h>
#include "main/global/GlobalSystem.hpp"

// DQ VI ids (from the registerTask calls at 0x0201e970); the ones not yet tied to a part keep DQ V's names
enum GAME_PART {
    MENU_PART = 0,
    TITLE_PART = 1,
    CEREMONY_PART = 10,
    CARDCHECK_PART = 14,
    GAME_END_PART = 15,
    BATTLE_MENU_PART = 16,
    MPEXCHANGE_PART = 18,
};

namespace args {
    // Base of the game parts (BattlePart, FieldPart, TownPart...): the GlobalSystem task, the GameTask slots call
    // the part virtuals
    struct GamePart : GameTask {
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0c();
        virtual void vf10();
        virtual void initialize();
        virtual void terminate();
        virtual void onExecutePart();
        virtual void onDrawPart();
        virtual void onWindowPart();
        virtual void onDebugPart();
        virtual void onSwapBuffersPart();

        int canExecutePart();                 // execute the part (no extra menu)
        void setupVram(int texSize, int plttSize);           // DQ VI: texture banks A-D, one 3D screen
        void setupVramDouble3D(int texSize, int plttSize);   // DQ VI: texture banks A-B, 3D on both screens
    };
}

// Parts run every frame on top of the current game part (fade, wait, debug menu...)
struct GlobalPart {
    virtual void update();
    virtual void draw();
    virtual int isEnd();
};

struct GlobalGamePartManager {
    GlobalPart* part_[8];                    // 0x00

    GlobalGamePartManager();
    ~GlobalGamePartManager();
    void updateParts();                    //
    void drawParts();                    //
    void addPart(GlobalPart* part);    // add
    void removePart(GlobalPart* part);    // remove
};

extern GlobalGamePartManager g_GlobalGamePartManager;
extern int g_GamePartSetupState;

void setFrameCallback(void (*callback)());       // set the per-frame callback

extern "C" {
    void ov000_entry(void);                     // called by the parts right after loading the overlay
    void ov001_entry(void);                     // idem ov001
    void ov002_entry(void);                     // idem ov002
    void ov003_entry(void);                     // idem ov003
    void ov004_entry(void);                     // idem ov004
    void ov005_entry(void);                     // idem ov005
    void ov006_entry(void);                     // idem ov006
    void ov010_entry(void);                     // idem ov010
    void ov008_entry(void);                     // idem ov008
    void ov009_entry(void);                     // idem ov009
    void* ov012_entry(void);                    // ov012 is a work area: returns it (0xcc00 bytes)
    void* ov021_entry(void);                    // ov021 is a work area: returns it (0x2800 bytes)
    void ov018_entry(void);                     // idem ov018
    void ov019_entry(void);                     // idem ov019

    struct OSThread* func_0201c83c(void);       // DQ VI: thread raised while an overlay loads during a stream
}
