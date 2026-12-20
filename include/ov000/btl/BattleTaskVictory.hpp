#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS names): the end of battle tasks registered by BattleFinishTask. Each one has nextMessage_ at 0x94: another
    // victory message follows, so its last message keeps the cursor. Code at ov000 0x02132214-0x021336a8 and
    // 0x0213599c-0x02135fb8, not decompiled yet (global objects, see build/wip/README.txt): only the sizes are known.
    struct BattleTaskVictory00 : BaseTask {
        int nextMessage_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskDefeatMonster : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94
        BattleTaskVictory00 victory00_;                 // 0x98

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    struct BattleTaskGetExp : BaseTask {
        int nextMessage_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskExp : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94
        BattleTaskGetExp getExp_;                       // 0x98

        BattleTaskExp() {}
        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // "<player> reached level <n>"
    struct BattleExecLevelup : BaseTask {
        int playerIndex_;                               // 0x08
        int level_;                                     // 0x0C

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleExecLevelupMaxHp : BaseTask {
        int value_;                                     // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleExecLevelupMaxMp : BaseTask {
        int value_;                                     // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DS: only the player name is shown
    struct BattleExecLevelupAbility : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // strength, agility, protection, wisdom, cool
    struct BattleExecLevelupStatus : BaseTask {
        int nextMessage_;                               // 0x08
        int strength_;                                  // 0x0C
        int agility_;                                   // 0x10
        int protection_;                                // 0x14
        int wisdom_;                                    // 0x18
        int cool_;                                      // 0x1C

        void setStatus(int strength, int agility, int protection, int wisdom, int cool) {
            strength_ = strength;
            agility_ = agility;
            protection_ = protection;
            wisdom_ = wisdom;
            cool_ = cool;
        }
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // the spells learnt (one message per frame of execute)
    struct BattleExecLevelupSpell : BaseTask {
        int nextMessage_;                               // 0x08
        int playerIndex_;                               // 0x0C
        int index_;                                     // 0x10
        int action_[5];                                 // 0x14

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        virtual void execute();                         // iOS exec
    };

    // the levelup jingle
    struct BattleExecLevelupBgm : BaseTask {
        int count_;                                     // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskLevelup : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        int player_;                                    // 0x098 party index
        BattleExecLevelup levelup_;                     // 0x09C
        BattleExecLevelupMaxHp maxHp_;                  // 0x0AC
        BattleExecLevelupMaxMp maxMp_;                  // 0x0B8
        BattleExecLevelupAbility ability_;              // 0x0C4
        BattleExecLevelupStatus status_;                // 0x0D0
        BattleExecLevelupSpell spell_;                  // 0x0F0
        BattleExecLevelupBgm bgm_;                      // 0x118

        BattleTaskLevelup() {}
        virtual void initialize_user();
        void setParameter();
        virtual void terminate_user();
        virtual void interruptResister(int index);
        virtual int isEnd();
    };

    struct BattleTaskLevelupAll : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        BattleTaskLevelup levelup_[8];                  // 0x098 one per party member

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // "<player> is now a level <n> <job>"
    struct BattleExecJobLevelup00 : BaseTask {
        int playerIndex_;                               // 0x08
        int jobLevel_;                                  // 0x0C
        int job_;                                       // 0x10

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // the job abilities learnt
    struct BattleExecJobLevelup01 : BaseTask {
        int playerIndex_;                               // 0x08
        int nextMessage_;                               // 0x0C
        int index_;                                     // 0x10
        int action_[3];                                 // 0x14

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        void nextAction();
    };

    // the job abilities learnt at the first job change
    struct BattleExecJobLevelup01b : BaseTask {
        int nextMessage_;                               // 0x08
        int index_;                                     // 0x0C
        int playerIndex_;                               // 0x10
        int action_[3];                                 // 0x14

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        void nextAction();
    };

    struct BattleTaskJobLevelup : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        int player_;                                    // 0x098 party index
        BattleExecJobLevelup00 exec00_;                 // 0x09C
        BattleExecJobLevelup01 exec01_;                 // 0x0B0

        BattleTaskJobLevelup() {}
        virtual void initialize_user();
        virtual void terminate_user();
        virtual void interruptResister(int index);
        virtual int isEnd();
        void setParameter();
    };

    struct BattleTaskJobLevelupAll : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        BattleTaskJobLevelup jobLevelup_[8];            // 0x098 one per party member

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    struct BattleTaskJobLv1 : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        int player_;                                    // 0x098 party index
        BattleExecJobLevelup01b exec_;                  // 0x09C

        BattleTaskJobLv1() {}
        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    struct BattleTaskJobLv1All : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x094
        BattleTaskJobLv1 jobLv1_[8];                    // 0x098 one per party member

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // the gold found on the monsters
    struct BattleTaskGold00 : BaseTask {
        int nextMessage_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // the job gold bonus of one party member
    struct BattleTaskGold01 : BaseTask {
        int nextMessage_;                               // 0x08
        int gold_;                                      // 0x0C
        int player_;                                    // 0x10 player index

        BattleTaskGold01() {}
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskGold : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94
        BattleTaskGold00 gold00_;                       // 0x98
        BattleTaskGold01 gold01_[4];                    // 0xA4

        BattleTaskGold() {}

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // the dropped item: "the monster dropped a treasure chest"
    struct BattleExecItem00 : BaseTask {
        int monster_;                                   // 0x08
        int item_;                                      // 0x0C

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // the leader opens the chest
    struct BattleExecItem01 : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // "it contains <item>"
    struct BattleExecItem02 : BaseTask {
        int item_;                                      // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // the item goes to a party member (mini medal: the medal count)
    struct BattleExecItem03 : BaseTask {
        int nextMessage_;                               // 0x08
        int item_;                                      // 0x0C

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskItem : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94
        BattleExecItem00 item00_;                       // 0x98
        BattleExecItem01 item01_;                       // 0xA8
        BattleExecItem02 item02_;                       // 0xB0
        BattleExecItem03 item03_;                       // 0xBC

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
