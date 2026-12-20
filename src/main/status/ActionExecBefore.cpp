#include "main/status/ActionExecBefore.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index)
{
    return monsters_[index];
}

THUMB bool status::ActionExecBefore::execBefore(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0xe5) {
        UseActionFlag::workParam_[0] = DssRand::rand(5);
    }
    if (actionIndex == 0x17) {
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (actionIndex == 0x3a && useActionParam->actorCharacterStatus_->characterType_ == MONSTER) {
        btl::BattleMonsterDraw2::getSingleton().getMonster(useActionParam->actorCharacterStatus_->haveStatusInfo_.drawCtrlId_).setTransOfEnd();
    }
    if (actionIndex == 0xe6) {
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setKillMyself(true);
    }
    if (actionIndex == 0x19f) {
        UseActionFlag::workParam_[0] = g_Monster.getMonsterCallIndex();
        UseActionFlag::workParam_[1] = g_Monster.getMonsterCallType();
    }
    PartyStatusUtility::setActionStartAlive();
    g_Monster.setActionStartAlive();
    if (actionIndex == 0x1a1) {
        UseActionFlag::workParam_[0] = g_Monster.getMonsterCallIndex();
        UseActionFlag::workParam_[1] = g_Monster.getMonsterCallType();
    }
    if (actionIndex == 0xcb) {
        if (useActionParam->actorCharacterStatus_->characterIndex_ == 0x84) {
            UseActionFlag::workParam_[0] = 0x6a;
        } else {
            UseActionFlag::workParam_[0] = 0x97;
        }
    }
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        CharacterStatus* target = useActionParam->targetCharacterStatus_[i];
        if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setConditionAliveAction(true);
        } else {
            target->haveStatusInfo_.setConditionAliveAction(false);
        }
    }
    return true;
}

THUMB bool status::ActionExecBefore::execBeforeOne(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actionIndex == 0x1f2) {
        if (useActionParam->preActionIndex_ == 0x3a) {
            actor->haveStatusInfo_.setActionDisable(true);
        }
        if (useActionParam->preActionIndex_ == 0x17) {
            actor->haveStatusInfo_.setActionDisable(true);
        }
    }
    if (actionIndex == 0x1f5 && useActionParam->preActionIndex_ == 0xe6) {
        actor->haveStatusInfo_.setActionDisable(true);
    }
    return true;
}
