#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/CommonEffectData.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/PaletteAnimationObject.hpp"
#include "main/object/ModelObject.hpp"


namespace cmn {
    struct CommonEffectSimple {
        CommonEffectData* effectData_;      /* 0x04 */
        dss::Fix32 rate_;                    /* 0x08 */

        CommonEffectSimple();
        virtual ~CommonEffectSimple();
        virtual void setup(CommonEffectData* data, int flag) = 0;
        virtual void cleanup(int flag) = 0;
        virtual void draw() = 0;
        virtual void start() = 0;
        virtual void setPosition(dss::Fix32Vector3& position) = 0;
        virtual void setScale(dss::Fix32 scale) = 0;
        virtual int isEnd() = 0;
        virtual int getType() = 0;
        virtual void setDisplayType(int type) = 0;
        virtual void setCurrentFrame(int frame) = 0;    // DQ VI
        virtual int getFrameCount() = 0;                // DQ VI
        int isEnable();

        static void operator delete(void* p);
    };

    struct CommonEffectFlat : CommonEffectSimple {
        // DQ VI has no texture_ here (CommonEffectData keeps the texture)
        PaletteAnimationObject paletteAnim_; /* 0x0C */
        DSSAObjectWithCamera dssaEffect_;   /* 0x2C */

        CommonEffectFlat();
        virtual ~CommonEffectFlat();
        void setAlpha(dss::Fix32 alpha);
        virtual void setup(CommonEffectData* data, int flag);
        virtual void cleanup(int flag);
        virtual void draw();
        virtual void start();
        virtual void setPosition(dss::Fix32Vector3& position);
        virtual void setScale(dss::Fix32 scale);
        virtual int isEnd();
        virtual int getType();
        virtual void setDisplayType(int type);
        virtual void setCurrentFrame(int frame);
        virtual int getFrameCount();
    };

    struct CommonEffectOrtho : CommonEffectSimple {
        PaletteAnimationObject paletteAnim_; /* 0x0C DQ VI: no texture_ before it */
        DSSAObject2D dssaEffect_;           /* 0x2C */

        CommonEffectOrtho();
        virtual ~CommonEffectOrtho();
        virtual void setup(CommonEffectData* data, int flag);
        virtual void cleanup(int flag);
        virtual void draw();
        virtual void start();
        virtual void setPosition(dss::Fix32Vector3& position);
        virtual void setScale(dss::Fix32 scale);
        virtual int isEnd();
        virtual int getType();
        virtual void setDisplayType(int type);
        virtual void setCurrentFrame(int frame);
        virtual int getFrameCount();
    };

    struct CommonEffectCubic : CommonEffectSimple {
        ModelObjectWithCamera model_;       /* 0x0C */

        CommonEffectCubic();
        virtual ~CommonEffectCubic();
        virtual void setup(CommonEffectData* data, int flag);
        virtual void cleanup(int flag);
        virtual void draw();
        virtual void start();
        virtual void setPosition(dss::Fix32Vector3& position);
        virtual void setScale(dss::Fix32 scale);
        virtual int isEnd();
        virtual int getType();
        virtual void setDisplayType(int type);
        virtual void setCurrentFrame(int frame);
        virtual int getFrameCount();
    };
}
