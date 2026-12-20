#pragma thumb on
#include "ov000/btl/BattleActor.hpp"
#include "ov000/btl/AutoAction.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/action/BattleActionFlow.hpp"
#include "main/status/RandomVariation.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionFlag.hpp"

namespace status {
    namespace confusion {
        int getActionIndex(CharacterType type, int flag, CharacterStatus* characterStatus);
    }
    namespace asobi {
        int getActionIndex(PlayerStatus* playerStatus, int flag);
    }
}

inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

void btl::BattleActor::setup(status::CharacterStatus* characterStatus)
{
    if (characterStatus) {
        characterStatus_ = characterStatus;
        agility_ = characterStatus->haveStatusInfo_.getAgility(0);
        agility_ *= 10;
        agility_ = status::getRandomVariation(agility_, 20, 20);
    }
    else {
        characterStatus_ = NULL;
    }
    useActionParam_.clear();
    useActionParam_.actorCharacterStatus_ = characterStatus;
    actionTargetSet_ = 0;
}

void btl::BattleActor::initialize()
{
    if (characterStatus_->haveStatusInfo_.isCharacterChange()) {
        characterStatus_->haveStatusInfo_.setCharacterChange(false);
        setActionTargetOnRound();
    }
    setActionTargetOnTurn(&useActionParam_);
    useActionParam_.currentTarget_ = 0;
    action::BattleActionFlowManager::getSingleton()->setup(&useActionParam_);
    end_ = false;
}

void btl::BattleActor::terminate()
{
    characterStatus_->execEndOfTurn();
    status::DeadMonsterCollection::getSingleton()->retireActor();
    status::PartyStatusUtility::delDeadCallBackMonster();
}

void btl::BattleActor::execute()
{
    if (!action::BattleActionFlowManager::getSingleton()->execute()) {
        end_ = true;
    }
}

int btl::BattleActor::isEnd()
{
    return end_;
}

int btl::BattleActor::isTurnEnd()
{
    return action::BattleActionFlowManager::getSingleton()->isTurnEnd();
}

void btl::BattleActor::setActionTargetOnRound()
{
    if (characterStatus_->haveStatusInfo_.isVenomAction()) {
        return;
    }
    characterStatus_->haveMonsterAction_.setActionSelect(status::HaveMonsterAction::StartRound, false);
    int actionIndex = characterStatus_->haveMonsterAction_.actionIndex_;
    useActionParam_.setActionIndex(actionIndex);
    useActionParam_.unknown10C_ = characterStatus_->sortIndex_;
    useActionParam_.actorCharacterStatus_ = characterStatus_;
    selectAI(&useActionParam_, true);
    setAsobiActionSelect(&useActionParam_);
    setAsobiActionIndex(&useActionParam_);
    if (status::UseAction::getUseType(actionIndex) == 0) {
        useActionParam_.setTargetCharacterStatus(0, useActionParam_.actorCharacterStatus_);
        useActionParam_.targetCount_ = 1;
    }
    BattleSelectTarget::setTarget(&useActionParam_, BattleSelectTargetParam::StartRound);
    setMonsterLeave(&useActionParam_);
}

void btl::BattleActor::setActionTargetOnTurn(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int count = status::g_Monster.getAliveCount();
    BattleSelectTarget::setActorAction(useActionParam, BattleSelectTargetParam::StartTurn);
    selectAI(&useActionParam_, false);
    setAsobiActionIndex(&useActionParam_);
    if (status::UseAction::getUseType(useActionParam_.actionIndex_) == 0) {
        useActionParam->setTargetCharacterStatus(0, actor);
        useActionParam->targetCount_ = 1;
    }
    BattleSelectTarget::setTarget(useActionParam, BattleSelectTargetParam::StartTurn);
    setActionTargetOnSpecial(&useActionParam_);
    bool flag = false;
    int actionIndex = useActionParam_.actionIndex_;
    if (actionIndex == 0xF7) {
        flag = true;
    }
    if (actionIndex == 0xF8) {
        flag = true;
    }
    if (actionIndex == 0xF9) {
        flag = true;
    }
    if (actionIndex == 0xFA) {
        flag = true;
    }
    if (actionIndex == 0xFB) {
        flag = true;
    }
    if (actionIndex == 0xFC) {
        flag = true;
    }
    if (actionIndex == 0xFD) {
        flag = true;
    }
    if (actionIndex == 0xFE) {
        flag = true;
    }
    if (actionIndex == 0xFF) {
        flag = true;
    }
    if (actionIndex == 0x100) {
        flag = true;
    }
    if (!flag && actor->haveBattleStatus_.isMultiAction()) {
        actor->haveStatusInfo_.setActionMultiple(true);
    }
}

void btl::BattleActor::setActionTargetOnSpecial(status::UseActionParam* useActionParam)
{
    selectSpecialAction(useActionParam);
    selectSpiritSongAction(useActionParam);
    selectVenomAction(useActionParam);
    selectRecoveryAction(useActionParam);
    if (useActionParam->actionIndex_ == 0) {
        status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
        useActionParam->setActionIndex(0x47);
        useActionParam->setTargetCharacterStatus(0, actor);
        useActionParam->targetCount_ = 1;
    }
}

void btl::BattleActor::setAsobiActionSelect(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        return;
    }
    bool asobi = status::PartyStatusJobUtility::isJobAsobi(actor);
    bool flag = false;
    if (actor->haveMonsterAction_.actionIndex_ == 0xA4) {
        flag = true;
    }
    if (asobi || flag) {
        actor->haveStatusInfo_.setAsobiSelect(true);
        actor->haveStatusInfo_.asobiActionIndex_ = status::asobi::getActionIndex((status::PlayerStatus*)actor, status::UseActionFlag::eventBattle_);
    }
    else {
        actor->haveStatusInfo_.setAsobiSelect(false);
    }
}

void btl::BattleActor::setAsobiActionIndex(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        return;
    }
    if (!actor->haveStatusInfo_.isAsobiSelect()) {
        return;
    }
    int actionIndex = actor->haveStatusInfo_.asobiActionIndex_;
    actor->haveMonsterAction_.setActionIndex(actionIndex);
    useActionParam->setActionIndex(actionIndex);
    actor->selectedGroup_ = -1;
}

btl::AutoAction btl::autoAction;


void btl::BattleActor::selectAI(status::UseActionParam* useActionParam, int roundCheck)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!roundCheck && status::isPriorityAction(roundActionIndex_)) {
        return;
    }
    if (actor->haveStatusInfo_.isVenomAction()) {
        return;
    }
    if (useActionParam->actionIndex_ == 0x20F) {
        return;
    }
    if (actor->haveMonsterAction_.actionIndex_ == 0x20F) {
        return;
    }
    if (actor->haveMonsterAction_.actionIndex_ == 0x213) {
        return;
    }
    if (actor->haveStatusInfo_.isRoundAfterRecoveryAction()) {
        return;
    }
    if (actor->haveStatusInfo_.haveStatus_.command_ == 5) {
        return;
    }
    if (actor->characterType_ != PLAYER) {
        return;
    }
    if (!actor->haveStatusInfo_.haveStatus_.isPlayer()) {
        return;
    }
    if (actor->characterType_ != PLAYER) {
        if (!actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            return;
        }
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        return;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN)) {
        return;
    }
    autoAction.setup((status::PlayerStatus*)actor, status::g_BattleResult.battleTurnCount_, roundCheck);
    useActionParam->setActionIndex(actor->haveMonsterAction_.actionIndex_);
    for (int i = 0; i < 8; i++) {
        useActionParam->setTargetCharacterStatus(i, NULL);
    }
    if (roundCheck) {
        roundActionIndex_ = useActionParam->actionIndex_;
    }
}

void btl::BattleActor::selectSpecialAction(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    setMonsterLeave(useActionParam);
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN)) {
        int actionIndex = status::confusion::getActionIndex(actor->characterType_, status::UseActionFlag::eventBattle_, actor);
        actor->haveMonsterAction_.setActionIndex(actionIndex);
        useActionParam->setActionIndex(actionIndex);
        BattleSelectTarget::setTarget(useActionParam, BattleSelectTargetParam::StartSpecial);
        actor->setSelectCommand(NoSelect, 0);
    }
}

void btl::BattleActor::selectVenomAction(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isVenomAction()) {
        actor->haveStatusInfo_.setVenomAction(false);
        actor->haveMonsterAction_.setActionIndex(0x20F);
        actor->setSelectCommand(NoSelect, 0);
        useActionParam->setActionIndex(0x20F);
        useActionParam->setTargetCharacterStatus(0, actor);
        useActionParam->targetCount_ = 1;
    }
}

void btl::BattleActor::selectRecoveryAction(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isRoundAfterRecoveryAction()) {
        actor->haveStatusInfo_.setRoundAfterRecoveryAction(false);
        actor->haveMonsterAction_.setActionIndex(0x213);
        actor->setSelectCommand(NoSelect, 0);
        useActionParam->setActionIndex(0x213);
        useActionParam->setTargetCharacterStatus(0, actor);
        useActionParam->targetCount_ = 1;
    }
}

void btl::BattleActor::selectSpiritSongAction(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isVenomAction()) {
        return;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_SPIRIT_SONG)) {
        actor->haveStatusInfo_.setSpiritSong(false);
        useActionParam->setActionIndex(0x1F6);
        useActionParam->setTargetCharacterStatus(0, actor);
        useActionParam->targetCount_ = 1;
        BattleSelectTarget::setTarget(useActionParam, BattleSelectTargetParam::StartSpecial);
    }
}

void btl::BattleActor::setMonsterLeave(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isMonsterLeave()) {
        actor->haveMonsterAction_.setActionIndex(0x10C);
        useActionParam->setActionIndex(0x10C);
        BattleSelectTarget::setTarget(useActionParam, BattleSelectTargetParam::StartSpecial);
    }
}
