#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/btl/BattleSecondCheck.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

namespace status {
    namespace confusion {
        int getActionIndex(CharacterType type, int flag, CharacterStatus* characterStatus);
        void setDebugActionIndex(int actionIndex);
    }
    namespace asobi {
        int getActionIndex(PlayerStatus* playerStatus, int flag);
        void setDebugActionIndex(int actionIndex);
    }
}

#define ACTION(type) ((dq6::level::ActionParam::ACTIONTYPE)(type))

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline char dq6::level::ActionParam::getKakutou() { return (byte_4B & 0x8) >> 3; }
inline bool status::HaveStatus::isBattleNpc() const { return playerType_ == TYPE_BATTLENPC || playerType_ == TYPE_CALLBACKMONSTER; }
inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

void btl::BattleSelectTarget::setTarget(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call)
{
    if (useActionParam->actionIndex_ == 0) {
        return;
    }

    unsigned char brain = useActionParam->actorCharacterStatus_->haveBattleStatus_.brains_;
    if (call == BattleSelectTargetParam::StartRound && brain == 2) {
        return;
    }
    if (call == BattleSelectTargetParam::StartTurn && brain == 2) {
        useActionParam->actorCharacterStatus_->setActionCommandTarget(0, (status::CharacterStatus*)NULL);
        int count = useActionParam->targetCount_;
        useActionParam->targetCount_ = 0;
        for (int i = 0; i < count; i++) {
            useActionParam->setTargetCharacterStatus(i, NULL);
        }
    }

    while (!setTargetSet(useActionParam, call)) {
    }
}

bool btl::BattleSelectTarget::setTargetSet(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call)
{
    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0) {
        return true;
    }

    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    BattleSelectTargetParam targetParam;
    targetParam.clear();
    targetParam.actionIndex_ = useActionParam->actionIndex_;
    targetParam.actorCharacterStatus_ = actor;
    targetParam.callTarget_ = call;

    if (useActionParam->actorCharacterStatus_->selectCommand_ == AISelect) {
        if (call == BattleSelectTargetParam::StartTurn) {
            targetParam.targetGroup_ = actor->selectedGroup_;
            int count = useActionParam->targetCount_;
            targetParam.targetCount_ = count;
            for (int i = 0; i < count; i++) {
                targetParam.setTargetCharacterStatus(i, useActionParam->targetCharacterStatus_[i]);
            }
        }
    }
    else {
        targetParam.targetGroup_ = actor->selectedGroup_;
        int count = useActionParam->targetCount_;
        if (call == BattleSelectTargetParam::StartTurn) {
            targetParam.targetCount_ = count;
            for (int i = 0; i < count; i++) {
                targetParam.setTargetCharacterStatus(i, useActionParam->targetCharacterStatus_[i]);
            }
        }
    }

    bool result = true;
    switch (status::UseAction::getUseType(actionIndex)) {
    case status::UseAction::Myself:
        result = setTargetMyself(actor, &targetParam);
        break;
    case status::UseAction::Friend:
        result = setTargetFriend(actor, actionIndex, &targetParam);
        break;
    case status::UseAction::Enemy:
        result = setTargetEnemy(actor, actionIndex, &targetParam);
        break;
    case status::UseAction::Both:
        result = setTargetBoth(actionIndex, &targetParam);
        break;
    case status::UseAction::None:
        result = setTargetNone(actor, &targetParam);
        break;
    }

    bool ret;
    if (actor->characterType_ == MONSTER) {
        ret = setTargetCoffin(&targetParam, result);
    }
    else {
        ret = setTargetForce(&targetParam, result);
    }
    if (status::g_SlimeArenaData.arenaBattle_ && !checkStadiumAction(targetParam.actionIndex_)) {
        ret = false;
    }

    if (ret) {
        int i;
        int count = targetParam.targetCount_;
        checkActorDisableAction(targetParam.actionIndex_);
        for (i = 0; i < count; i++) {
            useActionParam->setTargetCharacterStatus(i, targetParam.getTargetCharacterStatus(i));
        }
        useActionParam->targetCount_ = count;
        checkActorDisableAction(targetParam.actionIndex_);
        if (count != 0) {
            if (setWeaponArea(actor, targetParam.actionIndex_) == status::UseAction::One) {
                int group = targetParam.getTargetCharacterStatus(0)->characterGroup_;
                actor->setActionCommandTarget(group, targetParam.getTargetCharacterStatus(0));
            }
            else {
                actor->setActionCommandTarget(targetParam.getTargetCharacterStatus(0)->characterGroup_, (status::CharacterStatus*)NULL);
            }
        }
        else {
            actor->setActionCommandTarget(targetParam.actorCharacterStatus_->characterGroup_, targetParam.actorCharacterStatus_);
        }
        actor->haveMonsterAction_.setActionIndex(targetParam.actionIndex_);
    }
    else {
        setNextAction(&targetParam);
        useActionParam->setActionIndex(targetParam.actorCharacterStatus_->haveMonsterAction_.actionIndex_);
        useActionParam->targetCount_ = 0;
        useActionParam->clearTargetCharacterStatus();
    }
    return ret;
}

void btl::BattleSelectTarget::setTargetPlayer(BattleSelectTargetParam* targetParam, CONTAIN_CALLBACKMONSTER contain)
{
    targetParam->clearSourceCharacter();
    if (contain == NOT_CONTAIN_CALLBACKMONSTER) {
        status::g_Party.setBattleModeCarriageOutside();
    }
    else {
        status::g_Party.setBattleMode();
    }
    int playerCount = status::g_Party.getCount();
    int count = 0;
    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
            count++;
        }
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetPlayerWithDeath(BattleSelectTargetParam* targetParam, CONTAIN_CALLBACKMONSTER contain)
{
    targetParam->clearSourceCharacter();
    if (contain == NOT_CONTAIN_CALLBACKMONSTER) {
        status::g_Party.setBattleModeCarriageOutside();
    }
    else {
        status::g_Party.setBattleMode();
    }
    int playerCount = status::g_Party.getCount();
    int count = 0;
    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)) {
            targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
            count++;
        }
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetPlayerAll(BattleSelectTargetParam* targetParam)
{
    targetParam->clearSourceCharacter();
    status::g_Party.setBattleModeCarriageInOut();
    int playerCount = status::g_Party.getCount();
    int count = 0;
    if (!status::g_Party.isCarriageEnableOnGame()) {
        status::g_Party.setBattleModeCarriageOutside();
        playerCount = status::g_Party.getCount();
    }
    for (int i = 0; i < playerCount; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
            count++;
        }
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetPlayerAllWithDeath(BattleSelectTargetParam* targetParam)
{
    targetParam->clearSourceCharacter();
    status::g_Party.setBattleModeCarriageInOut();
    int playerCount = status::g_Party.getCount();
    int count = 0;
    if (!status::g_Party.isCarriageEnableOnGame()) {
        status::g_Party.setBattleModeCarriageOutside();
        playerCount = status::g_Party.getCount();
    }
    for (int i = 0; i < playerCount; i++) {
        targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
        count++;
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetMonster(BattleSelectTargetParam* targetParam)
{
    targetParam->clearSourceCharacter();
    int monsterCount = status::g_Monster.getCount();
    int count = 0;
    for (int i = 0; i < monsterCount; i++) {
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()
            && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isEscapeFlag()
            && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDisappearFlag()) {
            targetParam->setSourceCharacterStatus(count, &status::g_Monster.getMonsterStatus(i));
            count++;
        }
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetMonsterWithDeath(BattleSelectTargetParam* targetParam)
{
    targetParam->clearSourceCharacter();
    int monsterCount = status::g_Monster.getCount();
    int count = 0;
    for (int i = 0; i < monsterCount; i++) {
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isEscapeFlag()
            && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDisappearFlag()) {
            targetParam->setSourceCharacterStatus(count, &status::g_Monster.getMonsterStatus(i));
            count++;
        }
    }
    targetParam->sourceCount_ = count;
}

void btl::BattleSelectTarget::setTargetPlayerAndMonster(BattleSelectTargetParam* targetParam, int playerMax, int monsterMax)
{
    targetParam->clearSourceCharacter();
    int actionIndex = targetParam->actionIndex_;
    int count = 0;
    bool alive = status::UseAction::isTargetDeadOrAlive(actionIndex);
    bool playerFirst;
    if (targetParam->actorCharacterStatus_->characterType_ == PLAYER) {
        playerFirst = true;
    }
    else {
        playerFirst = false;
    }
    if (actionIndex == 0x19f) {
        if (!playerFirst) {
            playerFirst = true;
        }
        else {
            playerFirst = false;
        }
    }

    if (playerFirst) {
        for (int i = 0; i < playerMax; i++) {
            if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() || !alive) {
                targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
                count++;
            }
        }
        for (int i = 0; i < monsterMax; i++) {
            if ((!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath() || !alive)
                && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isEscapeFlag()
                && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDisappearFlag()) {
                targetParam->setSourceCharacterStatus(count, &status::g_Monster.getMonsterStatus(i));
                count++;
            }
        }
    }
    else {
        for (int i = 0; i < monsterMax; i++) {
            if ((!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath() || !alive)
                && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isEscapeFlag()
                && !status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDisappearFlag()) {
                targetParam->setSourceCharacterStatus(count, &status::g_Monster.getMonsterStatus(i));
                count++;
            }
        }
        for (int i = 0; i < playerMax; i++) {
            if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() || !alive) {
                targetParam->setSourceCharacterStatus(count, &status::g_Party.getPlayerStatus(i));
                count++;
            }
        }
    }
    targetParam->sourceCount_ = count;
}

bool btl::BattleSelectTarget::setTargetBoth(int actionIndex, BattleSelectTargetParam* targetParam)
{
    targetParam->actionIndex_ = actionIndex;
    status::g_Party.setBattleModeCarriageOutside();
    int playerCount = status::g_Party.getCount();
    int monsterCount = status::g_Monster.getCount();
    setTargetPlayerAndMonster(targetParam, playerCount, monsterCount);

    bool result = true;
    switch (status::UseAction::getUseArea(actionIndex)) {
    case status::UseAction::Zero:
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::One:
        targetParam->targetGroup_ = -1;
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::Group:
        result = setTargetGroup(targetParam);
        break;
    case status::UseAction::All:
        result = setTargetAll(targetParam);
        break;
    case status::UseAction::Horse:
    case status::UseAction::UsuallyHorse:
    case status::UseAction::BattleHorse:
        status::g_Party.setBattleModeCarriageInOut();
        playerCount = status::g_Party.getCount();
        if (!status::g_Party.isCarriageEnableOnGame()) {
            status::g_Party.setBattleModeCarriageOutside();
            playerCount = status::g_Party.getCount();
        }
        setTargetPlayerAndMonster(targetParam, playerCount, monsterCount);
        result = setTargetAllWithCarriage(targetParam);
        break;
    }
    return setTargetCoffin(targetParam, result);
}

bool btl::BattleSelectTarget::setTargetNone(status::CharacterStatus* actor, BattleSelectTargetParam* targetParam)
{
    targetParam->setSourceCharacterStatus(0, actor);
    targetParam->sourceCount_ = 1;
    return setTargetOne(targetParam);
}

bool btl::BattleSelectTarget::setTargetMyself(status::CharacterStatus* actor, BattleSelectTargetParam* targetParam)
{
    targetParam->setSourceCharacterStatus(0, actor);
    targetParam->sourceCount_ = 1;
    if (targetParam->callTarget_ == BattleSelectTargetParam::StartTurn
        && !actor->haveStatusInfo_.isAsobiSelect()
        && targetParam->targetCount_ > 0
        && !targetParam->getTargetCharacterStatus(0)->haveStatusInfo_.isDeath()) {
        return true;
    }
    if (!BattleSecondCheck::myselfCheck(targetParam)) {
        return false;
    }
    targetParam->setTargetCharacterStatus(0, targetParam->actorCharacterStatus_);
    targetParam->targetCount_ = 1;
    return true;
}

bool btl::BattleSelectTarget::setTargetFriend(status::CharacterStatus* actor, int actionIndex, BattleSelectTargetParam* targetParam)
{
    bool alive = status::UseAction::isTargetDeadOrAlive(actionIndex);
    if (actor->characterType_ == PLAYER) {
        if (alive) {
            setTargetPlayer(targetParam, NOT_CONTAIN_CALLBACKMONSTER);
        }
        else {
            setTargetPlayerWithDeath(targetParam, NOT_CONTAIN_CALLBACKMONSTER);
        }
        if (checkFriendTarget(targetParam)) {
            return true;
        }
    }
    if (actor->characterType_ == MONSTER) {
        if (status::UseAction::isTargetDeadOrAlive(actionIndex)) {
            setTargetMonster(targetParam);
        }
        else {
            setTargetMonsterWithDeath(targetParam);
        }
    }

    bool result = true;
    switch (status::UseAction::getUseArea(actionIndex)) {
    case status::UseAction::Zero:
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::One:
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::Group:
        result = setTargetGroup(targetParam);
        break;
    case status::UseAction::All:
        result = setTargetAll(targetParam);
        break;
    case status::UseAction::Horse:
    case status::UseAction::UsuallyHorse:
    case status::UseAction::BattleHorse:
        if (actor->characterType_ == PLAYER) {
            if (status::UseAction::isTargetDeadOrAlive(actionIndex)) {
                setTargetPlayerAll(targetParam);
            }
            else {
                setTargetPlayerAllWithDeath(targetParam);
            }
        }
        result = setTargetAllWithCarriage(targetParam);
        break;
    }
    return result;
}

bool btl::BattleSelectTarget::checkFriendTarget(BattleSelectTargetParam* targetParam)
{
    int count;
    bool alive;
    int i;
    status::CharacterStatus* target;
    status::CharacterStatus* actor;
    actor = targetParam->actorCharacterStatus_;
    target = actor->selectedTargetStatus_;
    alive = status::UseAction::isTargetDeadOrAlive(targetParam->actionIndex_);

    if (targetParam->callTarget_ == 2) {
        return false;
    }
    bool npc = true;
    int playerType = targetParam->actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerType_;
    if (playerType != status::HaveStatus::TYPE_BATTLENPC && playerType != status::HaveStatus::TYPE_CALLBACKMONSTER) {
        npc = false;
    }
    if (npc) {
        return false;
    }
    if (playerType == status::HaveStatus::TYPE_CALLBACKMONSTER) {
        return false;
    }
    if (status::UseAction::getUseArea(targetParam->actionIndex_) != status::UseAction::One) {
        return false;
    }
    if (target != NULL && actor->haveBattleStatus_.brains_ == 0) {
        setTargetPlayerWithDeath(targetParam, NOT_CONTAIN_CALLBACKMONSTER);
        if (alive && targetParam->callTarget_ == BattleSelectTargetParam::StartTurn) {
            setTargetPlayer(targetParam, NOT_CONTAIN_CALLBACKMONSTER);
            if (target->haveStatusInfo_.isDeath()) {
                return false;
            }
        }
        status::g_Party.setBattleMode();
        count = status::g_Party.getCarriageOutCount();
        for (i = 0; i < count; i++) {
            if (&status::g_Party.getPlayerStatus(i) == target) {
                targetParam->setTargetCharacterStatus(0, target);
                targetParam->targetCount_ = 1;
                return true;
            }
        }
        return false;
    }
    return false;
}

status::UseAction::UseArea btl::BattleSelectTarget::setWeaponArea(status::CharacterStatus* actor, int actionIndex)
{
    if (actor->characterType_ == MONSTER) {
        return status::UseAction::getUseArea(actionIndex);
    }
    if (actionIndex != 0x46 && actionIndex != 0x211) {
        return status::UseAction::getUseArea(actionIndex);
    }
    if (status::isGroupTargetEquipment(actor, actionIndex)) {
        return status::UseAction::Group;
    }
    if (status::isAllTargetEquipment(actor, actionIndex)) {
        return status::UseAction::All;
    }
    return status::UseAction::getUseArea(actionIndex);
}

bool btl::BattleSelectTarget::setTargetEnemy(status::CharacterStatus* actor, int actionIndex, BattleSelectTargetParam* targetParam)
{
    status::UseAction::UseArea area = status::UseAction::One;
    if (actor->characterType_ == PLAYER) {
        setTargetMonster(targetParam);
        area = setWeaponArea(actor, actionIndex);
    }
    else if (actor->characterType_ == MONSTER) {
        setTargetPlayer(targetParam, NOT_CONTAIN_CALLBACKMONSTER);
        area = status::UseAction::getUseArea(actionIndex);
    }

    bool result = true;
    switch (area) {
    case status::UseAction::Zero:
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::One:
        result = setTargetOne(targetParam);
        break;
    case status::UseAction::Group:
        result = setTargetGroup(targetParam);
        break;
    case status::UseAction::All:
        result = setTargetAll(targetParam);
        break;
    case status::UseAction::Horse:
    case status::UseAction::UsuallyHorse:
    case status::UseAction::BattleHorse:
        result = setTargetAllWithCarriage(targetParam);
        break;
    }
    return result;
}

bool btl::BattleSelectTarget::setTargetOne(BattleSelectTargetParam* targetParam)
{
    if (targetParam->callTarget_ == BattleSelectTargetParam::StartTurn && checkTurnSelectOne(targetParam)) {
        return true;
    }
    return setPersonalTarget(targetParam);
}

bool btl::BattleSelectTarget::checkTurnSelectOne(BattleSelectTargetParam* targetParam)
{
    if (targetParam->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return false;
    }
    if (targetParam->actionIndex_ == 0) {
        return false;
    }
    if (targetParam->targetCount_ == 0) {
        return false;
    }
    int maxNum = targetParam->sourceCount_;
    if (maxNum == 0) {
        return false;
    }

    status::CharacterStatus* targetStatus = targetParam->getTargetCharacterStatus(0);
    int count = targetParam->targetCount_;
    for (int i = 0; i < count; i++) {
        targetParam->setTargetCharacterStatus(i, NULL);
    }
    targetParam->targetCount_ = 0;
    for (int i = 0; i < maxNum; i++) {
        status::CharacterStatus* status = targetParam->getSourceCharacterStatus(i);
        if (status == targetStatus) {
            targetParam->setTargetCharacterStatus(0, status);
            targetParam->targetCount_ = 1;
            return true;
        }
    }
    return false;
}

bool btl::BattleSelectTarget::checkTurnSelectGroup(BattleSelectTargetParam* targetParam)
{
    int maxNum;
    int group = targetParam->targetGroup_;
    bool alive = true;

    if (targetParam->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return false;
    }
    if (targetParam->actionIndex_ == 0) {
        return false;
    }
    if (status::UseAction::isTargetDeadOrAlive(targetParam->actionIndex_)) {
        maxNum = targetParam->getSourceCountForGroup(group);
    }
    else {
        maxNum = targetParam->getSourceCountForGroupDead(group);
        alive = false;
    }
    if (maxNum == 0) {
        return false;
    }

    int count = targetParam->targetCount_;
    for (int i = 0; i < count; i++) {
        targetParam->setTargetCharacterStatus(i, NULL);
    }
    targetParam->targetCount_ = 0;
    for (int i = 0; i < maxNum; i++) {
        if (alive) {
            targetParam->setTargetCharacterStatus(i, targetParam->getSourceCharacterStatusForGroup(group, i));
        }
        else {
            targetParam->setTargetCharacterStatus(i, targetParam->getSourceCharacterStatusForGroupDead(group, i));
        }
    }
    targetParam->targetCount_ = maxNum;
    return true;
}

bool btl::BattleSelectTarget::checkActorDisableAction(int actionIndex)
{
    if (actionIndex == 0x3a) {
        return true;
    }
    if (actionIndex == 0x1f1) {
        return true;
    }
    if (actionIndex == 0x58) {
        return true;
    }
    return false;
}

bool btl::BattleSelectTarget::checkTurnSelectAll(BattleSelectTargetParam* targetParam)
{
    bool alive;
    status::CharacterStatus* targetStatus;
    int maxNum = targetParam->sourceCount_;
    alive = true;

    if (targetParam->actorCharacterStatus_->haveBattleStatus_.brains_ == 2) {
        return false;
    }
    if (targetParam->actionIndex_ == 0) {
        return false;
    }
    if (targetParam->actionIndex_ == 0x58) {
        alive = false;
    }
    if (maxNum == 0) {
        return false;
    }

    int count = targetParam->targetCount_;
    for (int i = 0; i < count; i++) {
        targetParam->setTargetCharacterStatus(i, NULL);
    }
    targetParam->targetCount_ = 0;
    int targetCount = 0;
    for (int i = 0; i < maxNum; i++) {
        targetStatus = targetParam->getSourceCharacterStatus(i);
        status::HaveStatusInfo& statusInfo = targetStatus->haveStatusInfo_;
        if (!statusInfo.isEscapeFlag() && !statusInfo.isDisappearFlag() && (alive || statusInfo.isDeath())) {
            if (!checkActorDisableAction(targetParam->actionIndex_) || targetStatus != targetParam->actorCharacterStatus_) {
                targetParam->setTargetCharacterStatus(targetCount, targetStatus);
                targetCount++;
            }
        }
    }
    targetParam->targetCount_ = targetCount;
    if (targetCount == 0) {
        return false;
    }
    return true;
}

bool btl::BattleSelectTarget::checkStadiumAction(int actionIndex)
{
    if (dq6::level::ActionParam::getRecord(actionIndex)->getKakutou()) {
        return true;
    }
    return false;
}

bool btl::BattleSelectTarget::setPersonalTarget(BattleSelectTargetParam* targetParam)
{
    status::CharacterStatus* targetCharacterStatus[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        targetCharacterStatus[i] = NULL;
    }
    unsigned char targetCharacterGroup[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        targetCharacterGroup[i] = 0;
    }
    unsigned char targetCharacterIndex[18] = { 0 };
    for (int i = 0; i < 18; i++) {
        targetCharacterIndex[i] = 0;
    }

    status::CharacterStatus* actorStatus = targetParam->actorCharacterStatus_;
    int targetCount;
    int actorIndex;
    int count;
    int targetGroup = targetParam->targetGroup_;
    targetCount = targetParam->getSourceCountForGroupDead(targetGroup);
    actorIndex = -1;

    if (!BattleSecondCheck::personalCheckFirst(targetParam)) {
        return false;
    }

    int tempCount = 0;
    for (int i = 0; i < targetCount; i++) {
        if (BattleSecondCheck::personalCheckLast(targetParam, targetGroup, i)) {
            targetCharacterStatus[tempCount] = targetParam->getSourceCharacterStatusForGroupDead(targetGroup, i);
            targetCharacterGroup[tempCount] = targetGroup;
            targetCharacterIndex[tempCount] = i;
            if (actorStatus == targetCharacterStatus[tempCount]) {
                actorIndex = tempCount;
            }
            tempCount++;
        }
    }

    if (tempCount == 0 || targetParam->actorCharacterStatus_->characterType_ == MONSTER) {
        for (int i = 0; i < 4; i++) {
            if (targetGroup != i) {
                count = targetParam->getSourceCountForGroupDead(i);
                if (count > 0) {
                    for (int j = 0; j < count; j++) {
                        if (BattleSecondCheck::personalCheckLast(targetParam, i, j)) {
                            targetCharacterStatus[tempCount] = targetParam->getSourceCharacterStatusForGroupDead(i, j);
                            targetCharacterGroup[tempCount] = i;
                            targetCharacterIndex[tempCount] = j;
                            if (actorStatus == targetCharacterStatus[tempCount]) {
                                actorIndex = tempCount;
                            }
                            tempCount++;
                        }
                    }
                }
            }
        }
    }

    if (tempCount == 0) {
        return false;
    }

    int index;
    if (targetParam->actionIndex_ == 0x46 || targetParam->actionIndex_ == 0x211) {
        unsigned char normalTarget[18] = { 0 };
        for (int i = 0; i < 18; i++) {
            normalTarget[i] = 0;
        }
        int normalCount = 0;
        for (int i = 0; i < tempCount; i++) {
            status::HaveStatusInfo& statusInfo = targetCharacterStatus[i]->haveStatusInfo_;
            if (!statusInfo.statusChange_.isEnable(ACTION(0x37)) && !statusInfo.statusChange_.isEnable(ACTION(0x38))) {
                normalTarget[normalCount] = i;
                normalCount++;
            }
        }
        if (normalCount > 0) {
            index = normalTarget[DssRand::rand(normalCount)];
        }
        else {
            index = DssRand::rand(tempCount);
        }
    }
    else {
        index = BattleSecondCheck::secondCheckTarget(targetParam, tempCount, actorIndex);
        if (index == -1) {
            return false;
        }
    }

    targetParam->setTargetCharacterStatus(0, targetCharacterStatus[index]);
    targetParam->targetCount_ = 1;
    if (targetParam->actionIndex_ == 0x4d) {
        targetParam->getTargetCharacterStatus(0)->haveStatusInfo_.setStrawOneSelectTarget(true);
    }
    targetParam->targetGroup_ = targetCharacterGroup[index];
    return true;
}

bool btl::BattleSelectTarget::setTargetGroup(BattleSelectTargetParam* targetParam)
{
    int groupList[4] = { -1 };
    for (int k = 0; k < 4; k++) {
        groupList[k] = -1;
    }
    int targetGroup = targetParam->targetGroup_;
    int groupCount = 0;
    int i = 0;

    if (targetParam->callTarget_ == BattleSelectTargetParam::StartTurn && checkTurnSelectGroup(targetParam)) {
        return true;
    }
    if (!BattleSecondCheck::multipleCheckFirst(targetParam)) {
        return false;
    }

    int memberCount = targetParam->getSourceCountForGroupDead(targetGroup);
    int enableCount = 0;
    int mahokantaCount = 0;
    for (; i < memberCount; i++) {
        if (BattleSecondCheck::personalCheckMahokanta(targetParam->getSourceCharacterStatusForGroupDead(targetGroup, i))) {
            mahokantaCount++;
        }
        if (BattleSecondCheck::personalCheckLast(targetParam, targetGroup, i)) {
            enableCount++;
        }
    }
    if (BattleSecondCheck::multipleCheckPercent(targetParam, memberCount, enableCount, mahokantaCount)) {
        groupList[groupCount] = targetGroup;
        groupCount++;
    }

    if (groupCount == 0 || targetParam->actorCharacterStatus_->characterType_ == MONSTER) {
        groupCount = 0;
        groupList[0] = -1;
        for (int group = 0; group < 4; group++) {
            memberCount = targetParam->getSourceCountForGroupDead(group);
            if (memberCount != 0) {
                enableCount = 0;
                mahokantaCount = 0;
                for (int j = 0; j < memberCount; j++) {
                    if (BattleSecondCheck::personalCheckMahokanta(targetParam->getSourceCharacterStatusForGroupDead(group, j))) {
                        mahokantaCount++;
                    }
                    if (BattleSecondCheck::personalCheckLast(targetParam, group, j)) {
                        enableCount++;
                    }
                }
                if (BattleSecondCheck::multipleCheckPercent(targetParam, memberCount, enableCount, mahokantaCount)) {
                    groupList[groupCount] = group;
                    groupCount++;
                }
            }
        }
    }

    if (groupCount == 0) {
        return false;
    }

    targetGroup = groupList[DssRand::rand(groupCount)];
    memberCount = targetParam->getSourceCountForGroupDead(targetGroup);
    for (i = 0; i < memberCount; i++) {
        targetParam->setTargetCharacterStatus(i, targetParam->getSourceCharacterStatusForGroupDead(targetGroup, i));
    }
    targetParam->targetCount_ = memberCount;
    targetParam->targetGroup_ = targetGroup;
    return true;
}

bool btl::BattleSelectTarget::setTargetAllWithCarriage(BattleSelectTargetParam* targetParam)
{
    return setTargetAll(targetParam);
}

bool btl::BattleSelectTarget::setTargetAll(BattleSelectTargetParam* targetParam)
{
    int targetCount = targetParam->sourceCount_;
    int enableCount = 0;
    int mahokantaCount = 0;

    if (targetParam->callTarget_ == BattleSelectTargetParam::StartTurn && checkTurnSelectAll(targetParam)) {
        return true;
    }
    if (!BattleSecondCheck::personalCheckFirst(targetParam)) {
        return false;
    }

    for (int i = 0; i < targetCount; i++) {
        if (BattleSecondCheck::personalCheckMahokanta(targetParam->getSourceCharacterStatus(i))) {
            mahokantaCount++;
        }
        if (BattleSecondCheck::everyCheckLast(targetParam, i)) {
            enableCount++;
        }
    }

    if (!BattleSecondCheck::everyCheckPercent(targetParam, enableCount, mahokantaCount)) {
        status::CharacterStatus* actor = targetParam->actorCharacterStatus_;
        if (actor->haveStatusInfo_.haveStatus_.isPlayer() && targetParam->actionIndex_ == 0x1f0) {
            targetParam->setTargetCharacterStatus(0, actor);
            targetParam->targetCount_ = 1;
            return true;
        }
        return false;
    }

    int acceptCount = 0;
    for (int i = 0; i < targetCount; i++) {
        status::CharacterStatus* targetStatus = targetParam->getSourceCharacterStatus(i);
        status::HaveStatusInfo& statusInfo = targetStatus->haveStatusInfo_;
        if (!statusInfo.isEscapeFlag() && !statusInfo.isDisappearFlag()) {
            if (!checkActorDisableAction(targetParam->actionIndex_) || targetStatus != targetParam->actorCharacterStatus_) {
                targetParam->setTargetCharacterStatus(acceptCount, targetStatus);
                acceptCount++;
            }
        }
    }
    targetParam->targetCount_ = acceptCount;
    return true;
}

void btl::BattleSelectTarget::setNextAction(BattleSelectTargetParam* targetParam)
{
    status::CharacterStatus* actor = targetParam->actorCharacterStatus_;
    actor->haveMonsterAction_.setActionDisable2nd();
    actor->haveMonsterAction_.setActionSelect((status::HaveMonsterAction::CallStart)2, true);
    if (actor->haveStatusInfo_.statusChange_.isEnable(ACTION(0x24))) {
        status::confusion::setDebugActionIndex(0);
        actor->haveMonsterAction_.setActionIndex(status::confusion::getActionIndex(actor->characterType_, status::UseActionFlag::eventBattle_, actor));
        actor->setSelectCommand(NoSelect, 0);
    }
    if (actor->haveStatusInfo_.isAsobiSelect()) {
        status::asobi::setDebugActionIndex(0);
        int actionIndex = status::asobi::getActionIndex((status::PlayerStatus*)actor, status::UseActionFlag::eventBattle_);
        actor->haveMonsterAction_.setActionIndex(actionIndex);
        actor->haveStatusInfo_.asobiActionIndex_ = actionIndex;
    }
}

void btl::BattleSelectTarget::setActorAction(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isDeath()) {
        return;
    }
    if (actor->haveMonsterAction_.actionIndex_ == 0x205) {
        useActionParam->setActionIndex(actor->haveMonsterAction_.actionIndex_);
        return;
    }
    if (call != 2) {
        if (call == BattleSelectTargetParam::StartTurn) {
            if (actor->characterType_ == MONSTER && actor->haveBattleStatus_.brains_ == 2) {
                actor->haveMonsterAction_.setActionSelect(status::HaveMonsterAction::StartTurn, false);
            }
        }
        else {
            actor->haveMonsterAction_.setActionSelect(status::HaveMonsterAction::StartRound, false);
        }
    }
    if (useActionParam->actionIndex_ == 0) {
        if (call == BattleSelectTargetParam::StartTurn) {
            actor->haveMonsterAction_.setActionSelect(status::HaveMonsterAction::StartTurn, false);
        }
        else {
            actor->haveMonsterAction_.setActionSelect(status::HaveMonsterAction::StartRound, false);
        }
    }
    if (actor->haveStatusInfo_.isManeMane()) {
        actor->haveMonsterAction_.setActionIndex(0x1f7);
    }
    int actionIndex = actor->haveMonsterAction_.actionIndex_;
    if (actor->haveStatusInfo_.statusChange_.isEnable(ACTION(0x24))) {
        actionIndex = status::confusion::getActionIndex(actor->characterType_, status::UseActionFlag::eventBattle_, actor);
        actor->haveMonsterAction_.setActionIndex(actionIndex);
        actor->setSelectCommand(NoSelect, 0);
    }
    useActionParam->setActionIndex(actionIndex);
    useActionParam->unknown10C_ = actor->sortIndex_;
}

bool btl::BattleSelectTarget::setTargetCoffin(BattleSelectTargetParam* targetParam, bool result)
{
    int actionIndex = targetParam->actionIndex_;
    unsigned char typeID = dq6::level::ActionParam::getRecord(actionIndex)->typeID;
    if ((BattleSecondCheck::getSecondCheckParam(targetParam) == 0x25 || BattleSecondCheck::getSecondCheckParam(targetParam) == 0x4b)
        && !BattleSecondCheck::checkMegazaru(targetParam->actorCharacterStatus_)) {
        return false;
    }
    if (status::DeadMonsterCollection::getSingleton()->coffinCount_ == 0) {
        return result;
    }
    if (typeID == 4) {
        bool ret = false;
        switch (status::UseAction::getUseArea(actionIndex)) {
        case status::UseAction::One:
            if (result) {
                return result;
            }
            ret = reviveCoffin(targetParam);
            break;
        case status::UseAction::All:
        case status::UseAction::Horse:
            if (reviveAllCoffin(targetParam)) {
                ret = true;
            }
            if (targetParam->targetCount_ != 0) {
                ret = true;
            }
            break;
        }
        return ret;
    }
    return result;
}

bool btl::BattleSelectTarget::setTargetForce(BattleSelectTargetParam* targetParam, bool result)
{
    if (result) {
        return result;
    }
    if (targetParam->actorCharacterStatus_->haveBattleStatus_.brains_ != 0) {
        return result;
    }
    if (dq6::level::ActionParam::getRecord(targetParam->actionIndex_)->typeID != 4) {
        return result;
    }
    targetParam->setTargetCharacterStatus(0, targetParam->actorCharacterStatus_);
    targetParam->targetCount_ = 1;
    return true;
}

bool btl::BattleSelectTarget::reviveCoffin(BattleSelectTargetParam* targetParam)
{
    int i;
    int coffinCount = status::DeadMonsterCollection::getSingleton()->coffinCount_;
    int count = targetParam->targetCount_;
    for (i = 0; i < coffinCount; i++) {
        int index = status::DeadMonsterCollection::getSingleton()->reviveDeadMonster(i);
        if (index >= 0) {
            targetParam->setTargetCharacterStatus(count, &status::g_Monster.getMonsterStatus(index));
            targetParam->targetCount_ = count + 1;
            return true;
        }
    }
    return false;
}

bool btl::BattleSelectTarget::reviveAllCoffin(BattleSelectTargetParam* targetParam)
{
    int coffinCount;
    int count;
    int i;
    int targetCount;
    int coffin;
    int index;
    coffinCount = status::DeadMonsterCollection::getSingleton()->coffinCount_;
    count = targetParam->targetCount_;
    coffin = 0;
    for (i = 0; i < coffinCount; i++) {
        targetCount = targetParam->targetCount_;
        index = status::DeadMonsterCollection::getSingleton()->reviveDeadMonster(coffin);
        if (index >= 0) {
            targetParam->setTargetCharacterStatus(targetCount, &status::g_Monster.getMonsterStatus(index));
            targetParam->targetCount_ = targetCount + 1;
        }
        else {
            coffin++;
        }
    }
    if (count == targetParam->targetCount_) {
        return false;
    }
    return true;
}

btl::BattleSelectTargetParam::BattleSelectTargetParam()
{
    clear();
}

btl::BattleSelectTargetParam::~BattleSelectTargetParam()
{
}

void btl::BattleSelectTargetParam::clear()
{
    for (int i = 0; i < CHARACTER_MAX; i++) {
        sourceCharacterStatus[i] = NULL;
    }
    for (int i = 0; i < CHARACTER_MAX; i++) {
        targetCharacterStatus[i] = NULL;
    }
    sourceCount_ = 0;
    targetCount_ = 0;
    actionIndex_ = 0;
    targetGroup_ = -1;
    targetIndex_ = -1;
    callTarget_ = StartRound;
}

void btl::BattleSelectTargetParam::setSourceCharacterStatus(int index, status::CharacterStatus* characterStatus)
{
    sourceCharacterStatus[index] = characterStatus;
}

status::CharacterStatus* btl::BattleSelectTargetParam::getSourceCharacterStatus(int index)
{
    return sourceCharacterStatus[index];
}

int btl::BattleSelectTargetParam::getSourceGroup(int index)
{
    return sourceCharacterStatus[index]->characterGroup_;
}

int btl::BattleSelectTargetParam::getSourceCountForGroup(int group)
{
    int count = 0;
    for (int i = 0; i < sourceCount_; i++) {
        if (group == sourceCharacterStatus[i]->characterGroup_ && !sourceCharacterStatus[i]->haveStatusInfo_.isDeath()) {
            count++;
        }
    }
    return count;
}

status::CharacterStatus* btl::BattleSelectTargetParam::getSourceCharacterStatusForGroup(int group, int index)
{
    int count = 0;
    for (int i = 0; i < sourceCount_; i++) {
        if (group == sourceCharacterStatus[i]->characterGroup_ && !sourceCharacterStatus[i]->haveStatusInfo_.isDeath()) {
            if (count == index) {
                return sourceCharacterStatus[i];
            }
            count++;
        }
    }
    return NULL;
}

int btl::BattleSelectTargetParam::getSourceCountForGroupDead(int group)
{
    int count = 0;
    for (int i = 0; i < sourceCount_; i++) {
        if (group == sourceCharacterStatus[i]->characterGroup_) {
            count++;
        }
    }
    return count;
}

status::CharacterStatus* btl::BattleSelectTargetParam::getSourceCharacterStatusForGroupDead(int group, int index)
{
    int count = 0;
    for (int i = 0; i < sourceCount_; i++) {
        if (group == sourceCharacterStatus[i]->characterGroup_) {
            if (count == index) {
                return sourceCharacterStatus[i];
            }
            count++;
        }
    }
    return NULL;
}

void btl::BattleSelectTargetParam::clearSourceCharacter()
{
    for (int i = 0; i < CHARACTER_MAX; i++) {
        sourceCharacterStatus[i] = NULL;
    }
    sourceCount_ = 0;
}

void btl::BattleSelectTargetParam::setTargetCharacterStatus(int index, status::CharacterStatus* characterStatus)
{
    targetCharacterStatus[index] = characterStatus;
}

status::CharacterStatus* btl::BattleSelectTargetParam::getTargetCharacterStatus(int index)
{
    return targetCharacterStatus[index];
}
