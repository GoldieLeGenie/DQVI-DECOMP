#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingDssaDraw.hpp"
#include "ov002/curling/CurlingEntityData.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): every behavior and entity data of the course
    struct CurlingStorage {
        enum { MONSTER_MAX = 16, ATTACHMENT_MAX = 7, BAKUDANIWA_MAX = 4, DATA_MAX = 32 };

        CurlingMonsterDraw monsterDraw_[MONSTER_MAX];           // 0x00000
        CurlingAttachmentDraw attachmentDraw_[ATTACHMENT_MAX];  // 0x10A00
        CurlingBakudaniwaDraw bakudaniwaDraw_[BAKUDANIWA_MAX];  // 0x17E60
        CurlingStoneDraw stoneDraw_;                            // 0x1C0E0
        CurlingStoneMove stoneMove_;                            // 0x1E218
        CurlingWallAction wallAction_;                          // 0x1E21C
        CurlingDefaultMove defaultMove_;                        // 0x1E220
        CurlingShuttleMove shuttleMove_;                        // 0x1E224
        CurlingMonsterAction monsterAction_;                    // 0x1E228
        CurlingItemAction itemAction_;                          // 0x1E22C
        CurlingCliffAction cliffAction_;                        // 0x1E230
        CurlingEquipAction equipAction_;                        // 0x1E234
        CurlingMagicAction magicAction_;                        // 0x1E238
        CurlingAccelerateAction accelerateAction_;              // 0x1E23C
        CurlingEraseAction eraseAction_;                        // 0x1E240
        CurlingStampAction stampAction_;                        // 0x1E244
        CurlingLandingAction landingAction_;                    // 0x1E248
        CurlingEntityData data_[DATA_MAX];                      // 0x1E24C

        CurlingStorage();
        ~CurlingStorage();
        static CurlingStorage* getSingleton();
        void initialize();
        CurlingBehavior* getContainer(int type);
        CurlingEntityData* getData(int type);
    };
}
