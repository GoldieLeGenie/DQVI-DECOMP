#pragma once
#include <globaldefs.h>
#include "ov000/btl/BattleActorExec2.hpp"
#include "ov000/btl/BattleSelectTargetParam.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/task/BaseTask.hpp"

namespace status {
    struct CharacterStatus;
    struct HaveBattleStatus;
}

namespace btl {
    // DQ VI: a task of BattleRoundExecute (one per actor of the round), 0x67C bytes
    struct BattleActor : BaseTask {
        enum ActorMode {
            ActorExecute = 0,
            ActorFinish = 1,
            ActorEnd = 2,
        };

        status::CharacterStatus* characterStatus_;      // 0x0008
        status::UseActionParam useActionParam_;         // 0x000C
        int agility_;                                   // 0x066C the order of the round (BattleActorManager::setActorOrder)
        int end_;                                       // 0x0670
        int roundActionIndex_;                          // 0x0674 the action chosen at the start of the round (selectAI)
        int actionTargetSet_;                           // 0x0678 tested before setActionTargetOnRound (BattleActorManager)

        BattleActor();
        ~BattleActor();
        void setup(status::CharacterStatus* characterStatus);
        virtual void initialize();                      // iOS setup
        virtual void terminate();                       // iOS cleanup
        virtual void execute();                         // iOS exec
        virtual int isEnd();
        int isTurnEnd();                                // DQ VI
        void setActionTargetOnRound();
        void setActionTargetOnTurn(status::UseActionParam* useActionParam);
        void setActionTargetOnSpecial(status::UseActionParam* useActionParam);
        void setAsobiActionSelect(status::UseActionParam* useActionParam);
        void setAsobiActionIndex(status::UseActionParam* useActionParam);
        void selectAI(status::UseActionParam* useActionParam, int roundCheck);
        void selectSpecialAction(status::UseActionParam* useActionParam);
        void selectVenomAction(status::UseActionParam* useActionParam);
        void selectRecoveryAction(status::UseActionParam* useActionParam);
        void selectSpiritSongAction(status::UseActionParam* useActionParam);
        void setMonsterLeave(status::UseActionParam* useActionParam);
    };
}
