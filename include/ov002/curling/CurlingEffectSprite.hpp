#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingEffectBase.hpp"
#include "main/cmn/CommonEffect.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): effect drawn with a common flat effect
    struct CurlingEffectSprite : CurlingEffectBase {
        cmn::CommonEffectFlat flat_;            // 0x18
        int loop_;                              // 0xE8 keep the last frame instead of ending

        CurlingEffectSprite();
        ~CurlingEffectSprite();
        virtual void execute();
        virtual void draw();
        virtual void setup(int effect);
        virtual void cleanup();
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual bool isFinish();
        virtual void setResource(void* resource);
        virtual void setLoop(bool loop);
    };

    // DQ VI (ov002, iOS name): pool of the curling effects
    struct CurlingEffectStorage {
        enum { SPRITE_MAX = 32 };

        CurlingEffectSprite sprites_[SPRITE_MAX];   // 0x0000

        CurlingEffectStorage();
        ~CurlingEffectStorage();
        void initialize();
        void terminate();
        CurlingEffectBase* getContainer(int type);
    };
}
