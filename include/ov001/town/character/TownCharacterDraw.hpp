#pragma once
#include <globaldefs.h>
#include "ov001/town/character/TownCharacterDrawBase.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/data/DataObject.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCharacterDraw): billboard town character, vtable 0x02155c08, 0x2A0 bytes
    struct TownCharacterDraw : TownCharacterDrawBase {
        DisplayCharacter character_;            // 0x010
        DataObject dataObject_;                 // 0x290 pose texture pack (changePose)

        TownCharacterDraw();
        ~TownCharacterDraw();
        virtual void setup(TOWN_CHARACTER& chara, int no);
        virtual void cleanup();
        virtual void draw();
        virtual void execute();
        virtual void setDir(int dir);
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual void setShadow(int flag);
        virtual void setAnimation(int flag);
        virtual void setNearCharacter(int flag);
        virtual void setDisplay(int flag);
        virtual void setSleepCharacter(int flag);
        virtual void setWriggleCharacter(int flag);
        virtual void changePose(int pose, dss::Fix32Vector3& pos);
        void restorePose();
        virtual void requestReload(int pose, dss::Fix32Vector3& pos);
        void requestReload();
        virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
        virtual void setCurrentFrame(int frame);
        virtual int getCurrentFrame();
        virtual void setPhantomEnable(bool flag);
        virtual void setSleepCloseup(int flag);
        virtual void setBoxTestOff(bool flag);
        virtual void setColor(unsigned char r, unsigned char g, unsigned char b);
        virtual void setShadowOnly(int flag);
        virtual void allHueChange(unsigned char type);
        virtual void setHueChange(unsigned char type, unsigned short frame);
        virtual bool isHueChange();
        virtual unsigned char getAlpha();
        virtual void setAlpha(unsigned char alpha);
        virtual void setRotation(unsigned short rot);
    };
}
