#include "ov000/btl/BattleActorMacro.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/text/TextAPI.hpp"

inline int status::HaveStatus::getPlayerIndex() const { return playerIndex_; }
inline int status::HaveStatusInfo::getPlayerIndex() const { return haveStatus_.getPlayerIndex(); }
inline int status::MonsterStatus::getMonsterIndex() { return characterIndex_; }
inline int status::MonsterStatus::getSortIndexInGroup() { return sortIndex_; }
inline int status::MonsterStatus::getMosyasIndex() { return mosyasIndex_; }

#pragma thumb on

void btl::BattleActorMacro::setExecMacro(status::UseActionParam& useActionParam)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[0];
    setMacroActor(actor, actionIndex);
    setMacroTarget(target, actionIndex, 0);
    status::UseActionMacro::setExecMacro(actor, target, actionIndex);
}

void btl::BattleActorMacro::setResultMacro(status::UseActionParam& useActionParam, int currentTarget)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[currentTarget];
    if (target) {
        status::UseActionMacro::setResultMacro(actor, target, actionIndex);
        setMacroActor(actor, actionIndex);
        setMacroTarget(target, actionIndex, currentTarget);
    }
}

void btl::BattleActorMacro::setSpecialMacro(status::UseActionParam& useActionParam, int currentTarget)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[currentTarget];
    if (target) {
        status::UseActionMacro::setSpecialMacro(actor, target, actionIndex);
    }
    setMacroActor(actor, actionIndex);
    setMacroTarget(target, actionIndex, currentTarget);
}

void btl::BattleActorMacro::setMacroActor(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == NULL) {
        return;
    }
    if (actor->characterType_ == PLAYER) {
        TextAPI::setMACRO0(1, 0x50000000, actor->haveStatusInfo_.getPlayerIndex());
    }
    if (actor->characterType_ == MONSTER) {
        status::MonsterStatus* monster = (status::MonsterStatus*)actor;
        int monsterIndex = monster->getMonsterIndex();
        if (status::g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO0(1, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO0(1, 0x60000000, monsterIndex, monster->getSortIndexInGroup());
        }
        if (!actor->haveStatusInfo_.isMosyasStart() && actor->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x20)) {
            TextAPI::setMACRO0(1, 0x50000000, monster->getMosyasIndex(), 1, -1);
        }
    }
    if (actor->haveStatusInfo_.addDamage_) {
        TextAPI::setMACRO2(0x2B, 0xF0000000, actor->haveStatusInfo_.addDamage_);
    }
}

void btl::BattleActorMacro::setMacroTarget(status::CharacterStatus* target, int actionIndex, int currentTarget)
{
    if (target == NULL) {
        return;
    }
    if (target->characterType_ == PLAYER) {
        TextAPI::setMACRO0(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    }
    if (target->characterType_ == MONSTER) {
        status::MonsterStatus* monster = (status::MonsterStatus*)target;
        int monsterIndex = monster->getMonsterIndex();
        if (status::g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO0(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO0(0x12, 0x60000000, monsterIndex, monster->getSortIndexInGroup());
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x20)) {
            TextAPI::setMACRO0(0x12, 0x50000000, monster->getMosyasIndex(), 1, -1);
        }
    }
    TextAPI::setMACRO0(0x2B, 0xF0000000, target->haveStatusInfo_.effectValue_);
}

void btl::BattleActorMacro::setAddMacro(status::UseActionParam& useActionParam, int currentTarget)
{
    status::UseActionMacro::setAddMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[currentTarget], useActionParam.actionIndex_);
    setMacroActor(useActionParam.actorCharacterStatus_, 0);
    setMacroTarget(useActionParam.targetCharacterStatus_[currentTarget], 0, 0);
}

void btl::BattleActorMacro::setStatusReleaseMacro(status::UseActionParam& useActionParam)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    setMacroActor(actor, 0);
    status::UseActionMacro::setStatusChangeMacro(actionIndex, actor);
}
