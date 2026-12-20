#pragma once
#include "globaldefs.h"

namespace cmn {
    struct ResourceStorage {
        static const unsigned int RESOURCE_MAX = 256;

        unsigned int maxStorage_;                   // 0x004
        unsigned char refCounter_[RESOURCE_MAX];    // 0x008
        unsigned short index_[RESOURCE_MAX];        // 0x108

        ResourceStorage();
        ~ResourceStorage();
        virtual void initialize();
        virtual void terminate();
        void restoreResource(unsigned short id);
        int getRefCounter(unsigned short id);
        int getResource(unsigned short id);
        virtual int loadResource(int id) = 0;
        virtual void releaseResource(unsigned short id) = 0;
        int getEmptyArea();
        int getResourceArea(unsigned short id);
    };
}
