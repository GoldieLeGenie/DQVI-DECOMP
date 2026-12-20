#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "ov002/curling/CurlingEffectSprite.hpp"
#include "main/cmn/CommonEffectResource.hpp"

namespace curling {
    // DQ VI (ov002, iOS name)
    struct CurlingEffectManager {
        enum { EFFECT_MAX = 32 };

        CurlingEffectStorage storage_;          // 0x0000
        cmn::CommonEffectResource resource_;    // 0x1D80
        CurlingEffectBase* effects_[EFFECT_MAX];    // 0x2678

        static int effectCounter_;

        CurlingEffectManager();
        ~CurlingEffectManager();
        static CurlingEffectManager* getSingleton();
        void initialize();
        void terminate();
        int setup(int effect, dss::Fix32Vector3 pos, bool loop);
        void cleanup(int id);
        void draw();
        void execute();
        bool isFinish(int id);
    };
}
