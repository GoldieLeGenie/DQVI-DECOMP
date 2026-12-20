#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"

/* vtable 0x0209a760 */
struct SpriteShadow : Sprite2D {
    virtual void draw();

    SpriteShadow();
    ~SpriteShadow();
    void setPosition(int x, int y);
    void setup();                    // setup with the shadow texture
    void cleanup();
};

/* vtable 0x0209a780 */
struct SpriteCharacter : Sprite2D {
    enum {
        FLAG_ENABLE = 1,
        FLAG_DISPLAY = 2,
        FLAG_ANIM = 4,
        FLAG_STAY = 8,
        FLAG_SHADOW = 16,
        FLAG_RELOAD = 32,
        FLAG_ANIM_NEUTRAL = 256,
        FLAG_PINGPONG = 512,                    // DQ VI: the frames go back after pingPongNum_
        FLAG_DEFAULT = 795
    };

    dss::Flag flag_;                            // 0x38
    int unused_3c;                                 // 0x3C
    DataObject data_;                           // 0x40
    SpriteShadow shadow_;                       // 0x50
    TextureObject* shownTexture_;               // 0x88 texture shown
    int unused_8c[7];                              // 0x8C
    TextureObject* directionTextures_[8];       // 0xA8 textures of the file, one per direction
    short direction_;                           // 0xC8
    short dispDirection_;                       // 0xCA
    unsigned short textureNum_;                 // 0xCC
    unsigned short frameWidth_;                 // 0xCE width
    unsigned short frameHeight_;                // 0xD0 height
    unsigned short anmIndex_;                   // 0xD2 animation counter
    unsigned char frameTime_;                   // 0xD4 DQ VI: frames per animation frame
    unsigned char frameNum_;                    // 0xD5 DQ VI: animation frames
    unsigned char pingPongNum_;                 // 0xD6 DQ VI

    static dss::BitFlag<unsigned char> allFlag_;

    SpriteCharacter();
    ~SpriteCharacter();
    virtual void draw();
    virtual void setAlpha(int alpha);
    virtual void execute();
    void setup(const char* name, unsigned short width, unsigned short height, int flag);
    void cleanup();
    void resetFrame();
    void initialize(unsigned short width, unsigned short height);
    int getFrame();                             // DQ VI: current animation frame
    void setFrame(int frame);                   // DQ VI
    void selectDirectionTexture(int dir);             // shows the texture of a direction
    void setPosition(int x, int y);
    void setPosition(dss::Vector2<int> pos);
    void reload();
    void setDirection(unsigned short dir);
    void setDisplayEnable(int flag);
    int isDisplayEnable();
    void setPingPong(int flag);                 // DQ VI
    void setAnimFlag(int flag);
    void setShadowFlag(int flag);
    static void setAllCharaAnim(int flag);
    static int getAllCharaAnim();
    static int isAllAnimation();
    static void loadShadowTexture();             // loads data/common.tex
    static void releaseShadowTexture();             // releases data/common.tex
    static void reloadShadowTexture();             // reloads data/common.tex
};
