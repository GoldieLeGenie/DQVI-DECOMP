#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): one effect of the curling effect manager
    struct CurlingEffectBase {
        int effect_;                            // 0x04
        dss::Fix32Vector3 pos_;                 // 0x08
        int active_;                            // 0x14

        CurlingEffectBase();
        ~CurlingEffectBase();
        virtual void execute();
        virtual void draw() = 0;
        virtual void setup(int effect);
        virtual void cleanup();
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual bool isFinish();
    };
}
