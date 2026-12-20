#pragma once
#include "main/global/ProtectCheck.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/global/GlobalSystem.hpp"

namespace dq6 {
    enum FIELD_TYPE {
        FIELD_TYPE_0 = 0,
    };
}

struct Global {
    int currentGamePart_;                       // 0x00
    int fieldType_;                             // 0x04
    int nextFieldType_;                         // 0x08
    int areaNo_;                                // 0x0C
    int prevAreaNo_;                            // 0x10
    int nextMapNameId;                          // 0x14
    int prevMapNameId;                          // 0x18
    int minigameType_;                          // 0x1C getMinigame
    int minigameStatus_;                        // 0x20 getGameStatus
    int ceremonyType_;                          // 0x24 getCeremonyType
    int shiftPartyMessage_;                     // 0x28 DQ VI: part change flag (set by the start* functions)
    int partChangeFlag_;                        // 0x2C
    const char* ceremonyMapName_;               // 0x30 DQ VI: name of the current map (setMapNameId)

    Global();
    ~Global();
    void initialize();
    void loadGame();                            // DQ VI 0x0201ecb8 (iOS loadGame): next part 4
    void startFirstTown();
    void startDebugTown();
    void startTown(int mapNameId);
    void startTown(const char* name);
    void startCasino();
    void startBook();
    void startSurechigai();                     // DQ VI 0x0201eee4: next part MPEXCHANGE_PART
    void setMinigame(int type);
    int getMinigame();
    void setCeremonyType(int type);
    int getCeremonyType();
    void setGameStatus(int status);
    int getGameStatus();
    void setMapNameId(int id);                  // DQ VI 0x0201ef2c
    void getMapNameById(char* buff, int id);
    int getMapNameId();
    int getPrevMapNameId();
    int getNowAreaNo();
    bool isAreaChange();
    int getFieldType();
    void initFieldType();
    void startField();
    void startField(int mapId);
    int getFieldMapId();
    int getFieldMapId(dq6::FIELD_TYPE type);
    void startBattle();
    void acceptBattle();                        // DQ VI
    void endBattle(bool demolition);            // DQ VI 0x0201f0b8 (cmdPlayerDemolition passes true)
    void startTitle();                          // DQ VI 0x0201f148: ceremony type 1
    void startStaffroll();                      // ceremony type 2
    void startFin();                            // DQ VI 0x0201f1e0: ceremony type 3
    void startCurling();                        // DQ VI 0x0201f22c: curling part
    void startLogo();                           // DQ VI 0x0201f258: MENU_PART
    bool isNextPart(int part);
    void fadeOutBlack(int frame, bool flag);
    void fadeOutWhite(int frame, bool flag);
    void fadeInBlack(int frame);
    void fadeInWhite(int frame);
    void fadeIn(int frame);
    void updateArea();                          // DQ VI 0x0201f348: prevAreaNo_ = areaNo_, areaNo_ from nextMapNameId
    bool isProtectOK2();                        // DQ VI: anti-piracy checks (ov047), false when tripped
    bool isProtectOK1();
};

// Changes the game part once the fade is over
struct GlobalChangePart : GlobalPart {
    int nextPart_;                              // 0x04

    virtual void update();
    virtual void draw();                        // DQ VI: empty override
    virtual int isEnd();
    void setNextPart(int part);
};

extern GlobalChangePart g_GlobalChangePart;          // DQ VI

// DQ VI (0x0212c75c): object with an empty constructor and destructor, defined after GlobalChangePart
struct GlobalEmptyObject {
    int unused_00;                                 // 0x00

    GlobalEmptyObject();
    ~GlobalEmptyObject();
};

// Waits a number of frames
struct GlobalWaitPart : GlobalPart {
    int count_;                                 // 0x04
    int frames_;                                // 0x08

    virtual void update();
    virtual void draw();
    virtual int isEnd();
    int isRunning();
};

// Screen fade 
struct FadeEffector : GlobalPart {
    enum FadeState {
        FADE_NONE = 0,
        FADE_OUT_BLACK = 1,
        FADE_IN_BLACK = 2,
        FADE_OUT_WHITE = 3,
        FADE_IN_WHITE = 4,
    };
    FadeState state_;                          // 0x04
    int brightness_;                            // 0x08
    int count_;                                 // 0x0C
    int frames_;                                // 0x10
    int applyBrightness_;                                 // 0x14 write the brightness to the screens
    int fadeDisable_;                           // 0x18 skips the next fade

    FadeEffector();
    virtual void update();
    virtual void draw();
    virtual int isEnd();
    void setFadeOutBlack(int frame, bool flag);
    void setFadeOutWhite(int frame, bool flag);
    void setFadeDisable(bool flag);
    void setFadeInBlack(int frame);
    void setFadeInWhite(int frame);
    void setFadeIn(int frame);
    int isFadeEnd();
    int isFadeOutBlack();
    int isFadeInBlack();
    int isFadeOutWhite();
    bool isFadeDisable();
};

struct GlobalSpriteFade : GlobalPart {
    FadeEffector::FadeState state_;            // 0x04
    int alpha_;                                 // 0x08
    int count_;                                 // 0x0C
    int frames_;                                // 0x10
    Sprite2D sprite_[2];                     // 0x14 
    int mainEnable_;                            // 0x84 DQ VI: sprite_[0] enabled by the next fade (reset to 1)
    int subEnable_;                             // 0x88 DQ VI: sprite_[1] enabled by the next fade (reset to 1)

    GlobalSpriteFade();
    void flashWhite(int r, int g, int b, int frames);
    virtual void update();
    virtual void draw();
    virtual int isEnd();
};

extern Global g_Global;
extern FadeEffector fadeEffector;
extern GlobalSpriteFade g_GlobalSpriteFade;

