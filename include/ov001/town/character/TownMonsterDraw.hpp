#pragma once
#include <globaldefs.h>
#include "ov001/town/character/TownCharacterDrawBase.hpp"
#include "main/object/DSSACharacter.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/data/DataObject.hpp"

namespace twn {
    // DQ VI (iOS twn::TownMonsterDraw), vtable 0x02155de0, 0x10AC bytes
    struct TownMonsterDraw : TownCharacterDrawBase {
        DSSACharacter monster_;                 // 0x0010
        TextureObject texture_;                 // 0x1018
        FileDataObject textureData_;         // 0x1088
        FileDataObject animData_;            // 0x1098
        int is2DDraw_;                          // 0x10A8

        TownMonsterDraw();
        ~TownMonsterDraw();
        virtual void setup(TOWN_CHARACTER& chara, int no);
        virtual void cleanup();
        virtual void execute();
        virtual void draw();
        virtual void setDir(int dir);
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual void setAnimation(int flag);
        virtual void setNearCharacter(int flag);
        virtual void changePose(int pose, dss::Fix32Vector3& pos);
        virtual void requestReload(int pose, dss::Fix32Vector3& pos);
        virtual void setScale(dss::Fix32 scale);
        virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
        virtual void setMotion(int motion, int flag);
        virtual bool isMotion();
        virtual void setCurrentFrame(int frame);
        virtual int getCurrentFrame();
        virtual int getMaxFrame();
        virtual dss::Fix32Vector3 getNullPosition(int index, int no);
        virtual void start2DDraw(int no);
        virtual void setAlpha(unsigned char alpha);
    };
}
