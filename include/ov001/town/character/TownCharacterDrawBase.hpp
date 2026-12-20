#pragma once
#include <globaldefs.h>
#include "ov001/town/character/TownCharacterBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCharacterDrawBase): drawing part of a town character, vtable 0x02156d90
    // (ctor 0x02148104, methods 0x02148114..0x02148194; execute 0x0212da34)
    struct TownCharacterDrawBase {
        // vtable                               // 0x00
        dss::Camera* camera_;                   // 0x04
        int enable_;                            // 0x08
        int display_;                           // 0x0C

        TownCharacterDrawBase();
        ~TownCharacterDrawBase();
        void setup();
        // slot order of the vtable
        virtual void setup(TOWN_CHARACTER& chara, int no) = 0;                // 0x00
        virtual void cleanup();                                               // 0x04
        virtual void execute();                                               // 0x08
        virtual void draw() = 0;                                              // 0x0C
        virtual void setDir(int dir) = 0;                                     // 0x10
        virtual void setPosition(dss::Fix32Vector3& pos) = 0;                 // 0x14
        virtual void setPosition(int a, int b, dss::Fix32Vector3& pos, dss::Fix32Vector3& rot);  // 0x18
        virtual void setRotation(unsigned short rot);                         // 0x1C
        virtual void setRotation(dss::Vector3<short>& rot);                   // 0x20
        virtual void setShadow(int flag);                                    // 0x24
        virtual void setAnimation(int flag) = 0;                              // 0x28
        virtual void setNearCharacter(int flag);                             // 0x2C
        virtual void setDisplay(int flag);                                   // 0x30
        virtual void setSleepCharacter(int flag);                            // 0x34
        virtual void setWriggleCharacter(int flag);                          // 0x38
        virtual void setAlpha(unsigned char alpha);                           // 0x3C
        virtual unsigned char getAlpha();                                     // 0x40
        virtual void changePose(int pose, dss::Fix32Vector3& pos) = 0;        // 0x44
        virtual void requestReload(int pose, dss::Fix32Vector3& pos) = 0;     // 0x48
        virtual void setHueChange(unsigned char type, unsigned short frame);  // 0x4C
        virtual bool isHueChange();                                           // 0x50
        virtual void allHueChange(unsigned char type);                        // 0x54
        virtual void setShadowOnly(int flag);                                 // 0x58
        virtual void setScale(dss::Fix32 scale);                              // 0x5C
        virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b) = 0;  // 0x60
        virtual void setColor(unsigned char r, unsigned char g, unsigned char b);   // 0x64
        virtual void setMotion(int motion, int flag);                         // 0x68
        virtual bool isMotion();                                              // 0x6C
        virtual void setCurrentFrame(int frame);                              // 0x70
        virtual int getCurrentFrame();                                        // 0x74
        virtual int getMaxFrame();                                            // 0x78
        virtual void setBoxTestOff(bool flag);                                // 0x7C
        virtual void setPhantomEnable(bool flag);                             // 0x80
        virtual dss::Fix32Vector3 getNullPosition(int index, int no);         // 0x84
        virtual void start2DDraw(int no);                                     // 0x88
        virtual void setSleepCloseup(int flag);                               // 0x8C
        int isDisplay();
    };
}
