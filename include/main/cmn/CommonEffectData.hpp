#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/TextureObject.hpp"

namespace cmn {
    struct CommonEffectData {
        FileDataObject effectData_; /* 0x00 */
        DataObject paletteData_;       /* 0x10 data/pam/effect*.pam */
        int m_effect_type;             /* 0x20 */
        TextureObject texture_;        /* 0x24 copy of the archive's texture header */
        int textureCounter_;           /* 0x94 calls to trimTextureData before the texture data is dropped */

        CommonEffectData();
        ~CommonEffectData();
        void setup(int index);
        void setupTexture();
        void cleanup();
        void cleanupTexture();
        void trimTextureData();
        TextureObject* getTextureData();
        void* getAnimationData(int index);
        void* getPaletteAnimData();
        int getAnimationCount();
        int isPamEnable();
        void* getModelData();
        void* getAnimData(int index);
        int isEnable();
        int getEffectType();
        static int isSecondEffect(int index);
        static int getEffectSize(int index);   // DQ VI: uncompressed size of the effect file
    };
}

