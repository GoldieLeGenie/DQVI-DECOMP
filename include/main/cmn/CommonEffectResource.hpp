#pragma once
#include <globaldefs.h>
#include "main/cmn/ResourceStorage.hpp"
#include "main/cmn/CommonEffectData.hpp"

namespace cmn {
    struct CommonEffectResource : ResourceStorage {
        CommonEffectData storage_[10];      /* 0x308 */

        CommonEffectResource();
        ~CommonEffectResource();
        virtual void initialize();
        virtual void terminate();
        CommonEffectData* getResource(unsigned short id);
        virtual int loadResource(int id);
        virtual void releaseResource(unsigned short id);
        int getResourceStock();
    };
}
