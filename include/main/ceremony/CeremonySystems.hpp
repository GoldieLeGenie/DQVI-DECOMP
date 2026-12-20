#pragma once
#include <globaldefs.h>
#include "main/dss/GameSystemManager.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/ceremony/CeremonyCamera.hpp"
#include "main/ceremony/CeremonyEndingFin.hpp"
#include "main/ceremony/CeremonyEndingSystem.hpp"

// DQ VI: the systems CeremonySystem runs (in main; DQ V had them in ov004)
namespace ceremony {

    // DQ VI: the opening (staff roll scroll, lens flare, then the two logo animations)
    struct CeremonyOpeningSystem : args::GameSystem {
        enum {
            OPENING_WAIT = 0,
            OPENING_STAFF = 1,
            OPENING_LOGO = 2,
            OPENING_END = 3,                    // the stream ended: back to the title
            OPENING_SKIP = 4,                   // skipped by a key
            OPENING_STOP = 5,
        };

        LZDataObject staffData_;             // 0x004
        DSSAObject2D staff_;                    // 0x014
        LZDataObject staffTexData_;          // 0x0B4
        TextureObject* staffTex_;               // 0x0C4
        LZDataObject flareData_;             // 0x0C8
        DSSAObject2D flare_;                    // 0x0D8
        LZDataObject flareTexData_;          // 0x178
        TextureObject* flareTex_;               // 0x188
        LZDataObject logoData_[2];           // 0x18C
        DSSAObject2D logo_[2];                  // 0x1AC
        LZDataObject logoTexData_;           // 0x2EC
        TextureObject* logoTex_;                // 0x2FC
        int state_;                             // 0x300
        int frame_;                             // 0x304

        CeremonyOpeningSystem();
        ~CeremonyOpeningSystem();
        static CeremonyOpeningSystem* getSingleton();
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
        virtual void draw();
        void setState(int state);
        void drawStaff();
        void drawLogo();
        void drawFlare();
        void makePath(char* path, int size, int kind, int index);   // kind: 0 logo tex, 1 logo dssa, 2/3 staff, 4/5 flare
    };


}

#include "main/ceremony/CeremonyEndingFinWestern.hpp"
