#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov000/btl/BattleActor.hpp"

namespace status {
    struct CharacterStatus;
}

namespace btl
{
    // DQ VI: a task (vtable 0x0217FAC8)
    struct BattleActorManager : BaseTask {
        static const int PLAYER_MAX = 8;
        static const int MONSTER_MAX = 12;

        BattleActor actor_[PLAYER_MAX + MONSTER_MAX];   // 0x0008
        int actorCount_;                        // 0x81B8
        int turnCount_;                         // 0x81BC
        int escape_;                            // 0x81C0
        int escapeSuccess_;                     // 0x81C4
        int escapeCount_;                       // 0x81C8
        int eventFlag_;                         // 0x81CC
        int disableEscapeFlag_;                 // 0x81D0
        int eventTile_;                         // 0x81D4
        FirstAttack firstAttack_;               // 0x81D8

        BattleActorManager();
        ~BattleActorManager();
        void initialize();                      // iOS setup (BaseTask::initialize is the iOS setup)
        void terminate();
        void execute();
        int isEnd();
        static BattleActorManager* getSingleton();
        void initializeBattle();                // iOS initialize
        void selectActor();
        void selectActorPlayer();
        void selectActorMonster();
        BattleActor* add(status::CharacterStatus* character);
        void selectRecoveryActor();             // DQ VI
        void selectVenomActor();
        void setActorOrder(bool flag);
        void setActorAction();
        int getActorCount();
        BattleActor* getBattleActor(int index);
        void execStartOfRound();
        void execEndOfRound();
        void execStartOfBattle();
        void execEndOfBattle();
        void execLastOfBattle();                // DQ VI (iOS name)
        void execEndOfBattleStatusChangeRelease(); // DQ VI (iOS name)
        bool isBattleEnd(int flag);
        void setFirstAttack(FirstAttack firstAttack);
        FirstAttack getFirstAttack();
        void clearFirstAttack();
        void setEscape(bool flag);
        bool isEscape();
        bool isEscapeSuccess();
        void setEventBattle(int flag, int tile);
        void setMonsterLeave();                 // DQ VI (iOS name)
        void setDisableEscapeFlag(int flag);
    };
} // namespace btl
