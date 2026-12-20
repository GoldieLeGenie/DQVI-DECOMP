#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/FileLoader.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "nitro/g3.hpp"

/* vtable 0x0209e56c (DQ VI: 0x280 bytes, Thumb) */
struct DisplayCharacter : BillboardCharacter {
    virtual void draw();
    virtual void setAlpha(int alpha);
    virtual void setRender(Render* render);
    virtual void removeRender();

    enum {
        FLAG_HEAD_SLEEP_OFFSET = 0x2000,        // DQ VI: sleeping, even frames use sleepHeadOffset2_
        FLAG_BOX_TEST_OFF = 0x4000,
    };

    Billboard head_;                            // 0x1A8
    short headHeight_;                          // 0x258 quarter of the body height (sleep drawing)
    unsigned short hueFrames_;                  // 0x25A hue change frame count
    unsigned short hueFrame_;                   // 0x25C hue change frame
    unsigned char hueType_;                     // 0x25E hue change palette tone (0: none)
    unsigned short huePalette_[16];             // 0x260 hue changed palette

    static const int SLEEP_DIRECTION;

    static int shadowType_;
    static int headEnable_;
    static dss::Fix32 workScale_;
    static dss::Fix32 drawOffsetY_;             // DQ VI: added to the body and head y while drawing
    static dss::Fix32Vector3 boxTestRotate_;
    static dss::Fix32Vector3 boxTestScale_;
    static GXBoxTestParam boxTestParam_;
    static dss::Fix32 boxTestRate_;
    static dss::Fix32 nearBodyOffset_;
    static dss::Fix32 nearHeadOffset_;
    static dss::Fix32 sleepHeight_;
    static dss::Fix32 sleepBodyOffset_;
    static dss::Fix32 sleepHeadOffset_;
    static dss::Fix32 sleepHeadOffset2_;        // DQ VI: FLAG_HEAD_SLEEP_OFFSET on even frames
    static dss::Fix32Vector3 sleepOffset_[8];
    static char defaultName_[0x80];             // DQ VI: file loaded when the character file is missing

    int box_testx1();
    bool isOutOfView();                    // camera far from the character
    void drawSleepCharacter();
    void drawSleep(dss::Fix32Vector3& position, BillboardVertex& vertex, BillboardTexCoord& texCoord);
    void execHueChange();

    DisplayCharacter();
    ~DisplayCharacter();
    void setShadowType(int type);
    void exec();
    void setBoxTestOff(int flag);
    void setHeadSleepOffset(int flag);          // DQ VI: FLAG_HEAD_SLEEP_OFFSET
    static void setHeadEnable(int flag);        // DQ VI
    void setSleep(int flag);
    void setCharacterSize(int width, int height);
    void setup(const char* name, dss::File::LoadSwitch loadSwitch);
    void setupHead();                           // DQ VI: head and body billboards from the loaded texture
    void cleanup();
    void freeTextureVram();                    // releases the texture VRAM
    void setTextureWithHead(void* data);          // sets the texture from a loaded pack
    void resetTextureWithHead();                    // restores the default texture
    void setAnimPalletFlag(int flag);            // palette rgb rate on/off
    void setPaletteRgbRate(const dss::Fix32Vector3* rate);   // palette rgb rate
    void setShadowPos(dss::Fix32Vector3& pos);
    void setShadowAlpha(int alpha);
    void setShadowStay(int flag);
    void setShadowFlag(int flag);
    void setSleepFlag(int flag);
    void setShadowOnlyFlag(int flag);
    void setHueChange(int type, int frame);
    bool isHueChange();
    void setPaletteTone(int type);              // DQ VI: palette tone on every direction texture
    void requestReload();
    void setColor(int color);
    unsigned char getAlpha();
    void setCurrentFrame(int frame);                // DQ VI (0x02031674, ARM)
};
