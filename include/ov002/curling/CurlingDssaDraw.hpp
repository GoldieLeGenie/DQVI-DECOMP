#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingBehavior.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/object/DSSACharacter.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): DSSA character of a curling entity
    struct CurlingDssaDraw : CurlingBehavior {
        int active_;                            // 0x0004
        DSSACharacter character_;               // 0x0008
        TextureObject texture_;                 // 0x1010
        FileDataObject textureData_;         // 0x1080
        FileDataObject characterData_;       // 0x1090

        CurlingDssaDraw();
        ~CurlingDssaDraw();
        virtual void setup(int type, CurlingEntityData* data);
        virtual void cleanup();
        virtual void exec(CurlingEntityData* data);
        virtual bool isEnd() { return character_.isEnd(); }
        void draw(CurlingEntityData* data);
        bool isAvailable();
    };

    // DQ VI (ov002, iOS name): DSSA character of the stone (with the jump effect h707)
    struct CurlingStoneDraw : CurlingDssaDraw {
        DSSACharacter effect_;                  // 0x10A0
        TextureObject effectTexture_;           // 0x20A8
        FileDataObject effectTextureData_;   // 0x2118
        FileDataObject effectCharacterData_; // 0x2128

        CurlingStoneDraw();
        ~CurlingStoneDraw();
        virtual void setup(int type, CurlingEntityData* data);
        virtual void cleanup();
        virtual void exec(CurlingEntityData* data);
    };

    // DQ VI (ov002, iOS name): DSSA character of the bakudan iwa (rock bomb)
    struct CurlingBakudaniwaDraw : CurlingDssaDraw {
        CurlingBakudaniwaDraw();
        ~CurlingBakudaniwaDraw();
        virtual void exec(CurlingEntityData* data);
    };

    // DQ VI (ov002, iOS name): DSSA character attached to the stone
    struct CurlingAttachmentDraw : CurlingDssaDraw {
        CurlingAttachmentDraw();
        ~CurlingAttachmentDraw();
        virtual void exec(CurlingEntityData* data);
    };

    // DQ VI (ov002, iOS name): DSSA character of a monster (knocked down like a pin)
    struct CurlingMonsterDraw : CurlingDssaDraw {
        CurlingMonsterDraw();
        ~CurlingMonsterDraw();
        virtual void exec(CurlingEntityData* data);
    };
}
