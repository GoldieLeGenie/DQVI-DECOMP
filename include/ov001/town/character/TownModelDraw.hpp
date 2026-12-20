#pragma once
#include <globaldefs.h>
#include "ov001/town/character/TownCharacterDrawBase.hpp"
#include "main/object/ModelObject.hpp"

namespace twn {
    // DQ VI (iOS twn::TownModelDraw), vtable 0x02155cdc, 0x314 bytes
    struct TownModelDraw : TownCharacterDrawBase {
        ModelObject model_;                     // 0x010

        TownModelDraw();
        ~TownModelDraw();
        virtual void setup(TOWN_CHARACTER& chara, int no);
        virtual void cleanup();
        void readData(int index);
        virtual void execute();
        virtual void draw();
        virtual void setDir(int dir);
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual void setRotation(dss::Vector3<short>& rot);
        virtual void setAnimation(int flag);
        virtual void changePose(int pose, dss::Fix32Vector3& pos);
        virtual void requestReload(int pose, dss::Fix32Vector3& pos);
        virtual void setScale(dss::Fix32 scale);
        virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
        virtual void setMotion(int motion, int flag);
        virtual bool isMotion();
    };
}
