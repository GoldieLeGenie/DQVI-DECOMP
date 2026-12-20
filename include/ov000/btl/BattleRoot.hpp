#pragma once
#include <globaldefs.h>
#include "ov000/btl/BattleTask.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"

namespace status {
    struct PartyStatus;
}

namespace btl {
    // DQ VI layout (the tasks run by taskManager_)
    struct BattleRoot {
        EncountTask encountTask_;                   // 0x0000
        FirstReorderTask firstReorderTask_;         // 0x000C
        CommandTask commandTask_;                   // 0x0014
        RoundTask roundTask_;                       // 0x001C
        RoundEndTask roundEndTask_;                 // 0x050C
        StartTask startTask_;                       // 0x0514
        BattleEndTask battleEndTask_;               // 0x0840
        ExitTask exitTask_;                         // 0x2524
        ExitWaitTask exitWaitTask_;                 // 0x252C
        PartyReorderTask partyReorderTask_;         // 0x2534
        DemolitionTask demolitionTask_;             // 0x253C
        TimeReverseTask timeReverseTask_;           // 0x2544
        TimeReverseEndTask timeReverseEndTask_;     // 0x2550
        EscapeTask escapeTask_;                     // 0x2558
        int eventEncount_;                          // 0x2560
        status::PartyStatus* backupPartyStatus_;    // 0x2564
        unsigned char backupPlayerFlag_[30];        // 0x2568 PlayerDataAll::playerFlag_
        status::GameFlag backupGlobalFlag_;         // 0x2588 (the copy of g_AreaFlag, DQ V name)
        status::GameFlag backupAreaFlag_;           // 0x2608 (g_LocalFlag)
        status::GameFlag backupLocalFlag_;          // 0x2688 (g_GlobalFlag)
        status::BattleResult backupBattleResult_;   // 0x2708
        int backupMonsterIndex_[4];                 // 0x2BE4
        int backupMonsterCount_[4];                 // 0x2BF4
        int executeStop_;                           // 0x2C04 set: execute does nothing
        int battleEnd_;                             // 0x2C08 set: execute goes to the exit task

        BattleRoot();
        ~BattleRoot();
        static BattleRoot* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void setupBattle();
        void cleanupBattle();
        void setupMonster();
        void cleanupMonster();
        void store();
        void restore();
        bool isRoundEnd();
        bool isMenuEnd();
        bool isEncountMenuEnd();
        bool isBattleStart();
        void setExecuteStop(int flag);
        void setBattleEnd();
        bool isUseItem(int itemIndex);
    };

}
