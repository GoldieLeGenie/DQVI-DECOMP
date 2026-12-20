#include "main/status/ActionCheckTarget.hpp"
#include "main/status/ActionEffectValue.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/btl/BattleSelectSpecialTarget.hpp"

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index)
{
    return (dq6::level::ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline void status::ActionEffectValue::clearEffectValue()
{
    specialTargetEffectValue_ = 0;
}

THUMB status::CharacterStatus* status::ActionCheckTarget::checkTargetSpecialSelect(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL) {
        return NULL;
    }
    if (target == NULL) {
        return NULL;
    }
    if (actor->haveStatusInfo_.isManemaneExec()) {
        return NULL;
    }
    if (isMultiTargetEquipment(actor, actionIndex)) {
        return NULL;
    }
    if (actor->haveStatusInfo_.isMultiAttack()) {
        ActionEffectValue::clearEffectValue();
        return NULL;
    }
    if (useActionParam->flag106_ || useActionParam->flag104_ || useActionParam->flag105_) {
        return NULL;
    }
    if (UseAction::isCrossFire(actionIndex) && actor->characterType_ == MONSTER) {
        if (btl::BattleSelectSpecialTarget::setTargetCrossFire(useActionParam)) {
            saveTargetAll(useActionParam);
            useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.clearUseActionEffectValue();
            return useActionParam->targetCharacterStatus_[0];
        }
    }
    if (UseAction::isSpecialSelectTarget(actionIndex)) {
        ActionEffectValue::setEffectValue(useActionParam, true);
        if (target->characterType_ == PLAYER) {
            btl::BattleSelectSpecialTarget::setTargetSpecial(useActionParam);
        }
        if (target->characterType_ == MONSTER) {
            btl::BattleSelectSpecialTarget::setTargetSpecial(useActionParam);
        }
        saveTargetAll(useActionParam);
        useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.clearUseActionEffectValue();
        return useActionParam->targetCharacterStatus_[0];
    }
    return NULL;
}

THUMB void status::ActionCheckTarget::saveTargetAll(UseActionParam* useActionParam)
{
    for (int i = 0; i < 18; i++) {
        useActionParam->saveTargetCharacterStatus_[i] = useActionParam->targetCharacterStatus_[i];
    }
    useActionParam->saveTargetCount_ = useActionParam->targetCount_;
}

THUMB void status::ActionCheckTarget::randomTargetCharacter(UseActionParam* useActionParam)
{
    bool flag = false;
    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0x98) {
        flag = true;
    }
    if (actionIndex == 0xdd) {
        flag = true;
    }
    if (actionIndex == 0x104) {
        flag = true;
    }
    if (flag) {
        CharacterStatus* target = NULL;
        if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
            target = randomTargetForMonster();
        }
        if (useActionParam->actorCharacterStatus_->characterType_ == MONSTER) {
            target = randomTargetForPlayer();
        }
        if (target) {
            useActionParam->setTargetCharacterStatus(useActionParam->currentTarget_, target);
        }
    }
}

THUMB status::CharacterStatus* status::ActionCheckTarget::randomTargetForPlayer()
{
    g_Party.setBattleMode();
    int partyCount = g_Party.getCount();
    CharacterStatus* list[8] = {};
    for (int i = 0; i < 8; i++) {
        list[i] = NULL;
    }
    int count = 0;
    for (int i = 0; i < partyCount; i++) {
        if (g_Party.isInsideCarriage(i)) {
            continue;
        }
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        list[count] = &g_Party.getPlayerStatus(i);
        count++;
    }
    if (count) {
        return list[DssRand::rand(count)];
    }
    return NULL;
}

THUMB status::CharacterStatus* status::ActionCheckTarget::randomTargetForMonster()
{
    int monsterCount = g_Monster.getCount();
    CharacterStatus* list[8] = {};
    for (int i = 0; i < 8; i++) {
        list[i] = NULL;
    }
    int count = 0;
    for (int i = 0; i < monsterCount; i++) {
        if (g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        list[count] = &g_Monster.getMonsterStatus(i);
        count++;
    }
    if (count) {
        return list[DssRand::rand(count)];
    }
    return NULL;
}

THUMB bool status::ActionCheckTarget::changeTargetCharacter(UseActionParam* useActionParam)
{
    bool ret = false;
    if (changeMahokantaTarget(useActionParam)) {
        ret = true;
    }
    if (ret) {
        return ret;
    }
    if (changeTargetForStrawAll(useActionParam)) {
        ret = true;
    }
    if (changeTargetForStrawOne(useActionParam)) {
        ret = true;
    }
    if (changeTargetForParry(useActionParam)) {
        ret = true;
    }
    return ret;
}

THUMB bool status::ActionCheckTarget::changeMahokantaTarget(UseActionParam* useActionParam)
{
    if (useActionParam->actionIndex_ == 0x1f0) {
        return false;
    }
    int index = useActionParam->currentTarget_;
    if (useActionParam->targetCharacterStatus_[index] == NULL) {
        return false;
    }
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (checkTargetMahokanta(useActionParam)) {
        saveTarget(useActionParam, -1);
        useActionParam->setTargetCharacterStatus(index, actor);
        actor->haveStatusInfo_.setMahokantaCounter(true);
        if (actor->haveStatusInfo_.isDeath()) {
            actor->haveStatusInfo_.setMahokantaDeath(true);
        }
        return true;
    }
    return false;
}

THUMB __declspec(noinline) void status::ActionCheckTarget::saveTarget(UseActionParam* useActionParam, int index)
{
    if (index == -1) {
        index = useActionParam->currentTarget_;
        useActionParam->saveTargetCharacterStatus_[index] = useActionParam->targetCharacterStatus_[index];
    } else {
        useActionParam->saveTargetCharacterStatus_[index] = useActionParam->targetCharacterStatus_[index];
    }
}

THUMB bool status::ActionCheckTarget::changeTargetForStrawOne(UseActionParam* useActionParam)
{
    int partyCount;
    int monsterCount;
    int actionIndex = useActionParam->actionIndex_;
    int index = useActionParam->currentTarget_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
    if (target == NULL) {
        return false;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_4C & 2) >> 1)) {
        return false;
    }
    if (!target->haveStatusInfo_.isStrawOneTarget()) {
        return false;
    }
    CharacterStatus* straw = NULL;
    if (target->characterType_ == PLAYER) {
        g_Party.setBattleModeCarriageOutside();
        partyCount = g_Party.getCount();
        int count = 0;
        int list[8] = {};
        for (int i = 0; i < 8; i++) {
            list[i] = 0;
        }
        for (int i = 0; i < partyCount; i++) {
            PlayerStatus* player = &g_Party.getPlayerStatus(i);
            if (g_Party.isInsideCarriage(i)) {
                continue;
            }
            if (player->haveStatusInfo_.isDeath()) {
                continue;
            }
            if (player->haveStatusInfo_.statusChange_.isStrawAll()) {
                continue;
            }
            if (!player->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DEFENCE)) {
                continue;
            }
            if (player->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) != 0x4d) {
                continue;
            }
            int strawIndex = g_Party.getPlayerStatus(i).strawTargetIndex_;
            if (strawIndex != target->characterIndex_) {
                continue;
            }
            if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isStrawOneActor()) {
                continue;
            }
            list[count] = i;
            count++;
        }
        if (count) {
            int playerIndex = list[DssRand::rand(count)];
            straw = &g_Party.getPlayerStatus(playerIndex);
        }
    }
    if (target->characterType_ == MONSTER) {
        monsterCount = g_Monster.getCount();
        int count = 0;
        int list[8] = {};
        for (int i = 0; i < 8; i++) {
            list[i] = 0;
        }
        for (int i = 0; i < monsterCount; i++) {
            MonsterStatus* monster = &g_Monster.getMonsterStatus(i);
            if (monster->haveStatusInfo_.isDeath()) {
                continue;
            }
            if (monster->haveStatusInfo_.statusChange_.isStrawAll()) {
                continue;
            }
            if (!monster->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DEFENCE)) {
                continue;
            }
            if (monster->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) != 0x4d) {
                continue;
            }
            if (!g_Monster.getMonsterStatus(i).haveStatusInfo_.isStrawOneActor()) {
                continue;
            }
            list[count] = i;
            count++;
        }
        if (count) {
            int monsterIndex = list[DssRand::rand(count)];
            straw = &g_Monster.getMonsterStatus(monsterIndex);
        }
    }
    if (straw && !straw->haveStatusInfo_.isDeath()) {
        actor->haveStatusInfo_.setStrawOneExec(true);
        actor->strawTarget3_ = straw;
        actor->strawTarget4_ = target;
        useActionParam->message_[index].addSpclMessage(straw->haveStatusInfo_.statusChange_.getResultMessage(ActionParam::ACTIONTYPE_DEFENCE, straw->characterType_));
        UseActionFlag::workParam_[0] = target->haveStatusInfo_.haveStatus_.playerIndex_;
        UseActionFlag::workParam_[1] = straw->haveStatusInfo_.haveStatus_.playerIndex_;
        useActionParam->setTargetCharacterStatus(index, straw);
        saveTarget(useActionParam, -1);
        useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.clearUseActionEffectValue();
        return true;
    }
    return false;
}

THUMB __declspec(noinline) void status::UseActionMessage::addSpclMessage(int message)
{
    spclMessage_[spclMessageCount_] = message;
    spclMessageCount_++;
}

THUMB bool status::ActionCheckTarget::changeTargetForStrawAll(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    int index = useActionParam->currentTarget_;
    if (useActionParam->targetCharacterStatus_[index] == NULL) {
        return false;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_4C & 2) >> 1)) {
        return false;
    }
    if (useActionParam->targetCharacterStatus_[index]->characterType_ == PLAYER) {
        CharacterStatus* straw = PartyStatusUtility::getStrawAll();
        if (straw) {
            useActionParam->setTargetCharacterStatus(index, straw);
            saveTarget(useActionParam, -1);
            useActionParam->targetCharacterStatus_[index]->haveStatusInfo_.clearUseActionEffectValue();
            return true;
        }
    } else {
        CharacterStatus* straw = g_Monster.getStrawAll();
        if (straw) {
            useActionParam->setTargetCharacterStatus(index, straw);
            saveTarget(useActionParam, -1);
            useActionParam->targetCharacterStatus_[index]->haveStatusInfo_.clearUseActionEffectValue();
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckTarget::isActionEnable(UseActionParam* useActionParam)
{
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (isRoundAfterAction(useActionParam->actionIndex_)) {
        return true;
    }
    if (isCarriageInside(useActionParam)) {
        return false;
    }
    if (!checkZaoraruZaoriku(useActionParam)) {
        return false;
    }
    if (!checkDeadOrAlive(useActionParam)) {
        return false;
    }
    checkBaikiruto(useActionParam);
    if (!checkAstoron(useActionParam)) {
        return false;
    }
    checkFubaha(useActionParam);
    if (checkDestroy(useActionParam)) {
        return false;
    }
    if (checkJouk(useActionParam)) {
        return false;
    }
    checkDefence(useActionParam);
    if (!checkPoison(useActionParam)) {
        return false;
    }
    if (!checkMegazaru(useActionParam)) {
        return false;
    }
    if (target) {
        if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setConditionAlive(true);
        }
        if (target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setConditionDeath(true);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
            target->haveStatusInfo_.setConditionSpazz(true);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
            target->haveStatusInfo_.setConditionSleep(true);
        }
        if (target->haveStatusInfo_.getMp() == 0) {
            target->haveStatusInfo_.setConditionMP0(true);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MANUSA)) {
            target->haveStatusInfo_.setConditionManusa(true);
        }
    }
    return true;
}

THUMB bool status::ActionCheckTarget::checkZaoraruZaoriku(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (HaveAction::isTownMode()) {
        if ((actionIndex == 0xb1 || actionIndex == 0xb2) && !target->haveStatusInfo_.isDeath()) {
            UseActionFlag::setFailedNoUseMp(true);
        }
    } else {
        if ((actionIndex == 0x38 || actionIndex == 0x39) && !target->haveStatusInfo_.isDeath()) {
            ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0xc3c3c, 0);
            return false;
        }
    }
    return true;
}

THUMB bool status::ActionCheckTarget::checkDeadOrAlive(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actionIndex == 0x1f3) {
        return true;
    }
    if (target == NULL) {
        return true;
    }
    if (((ActionParam::getRecord(actionIndex)->byte_4B & 2) >> 1) == 1 && target->haveStatusInfo_.isDeath()) {
        return false;
    }
    return true;
}

THUMB void status::ActionCheckTarget::checkBaikiruto(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target != NULL && actionIndex == 0x28) {
        StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_BAIKIRUTO)) {
            ActionMessageSetup::setExecMessage(actionIndex, useActionParam->message_[0], false);
            int mess = statusChange.getAgainDisableMessage(ActionParam::ACTIONTYPE_BAIKIRUTO);
            ActionMessageSetup::setResultMessage(useActionParam->message_[0], mess, 0);
        }
    }
}

THUMB bool status::ActionCheckTarget::checkAstoron(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (target == NULL) {
        return true;
    }
    if (actor == target) {
        return true;
    }
    if (UseAction::isAstoron(actionIndex)) {
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_ASTORON)) {
            int mess = target->haveStatusInfo_.statusChange_.getResultMessage(ActionParam::ACTIONTYPE_ASTORON, target->characterType_);
            ActionMessageSetup::setResultMessage(useActionParam->message_[index], mess, 0);
            useActionParam->effectValue_ = 0;
            useActionParam->setPlayerEffectValue(0);
            useActionParam->setMonsterEffectValue(0);
            actor->haveStatusInfo_.setAstoronFailed(true);
            return false;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_ASTORON2)) {
            int mess = target->haveStatusInfo_.statusChange_.getResultMessage(ActionParam::ACTIONTYPE_ASTORON2, target->characterType_);
            ActionMessageSetup::setResultMessage(useActionParam->message_[index], mess, 0);
            useActionParam->effectValue_ = 0;
            useActionParam->setPlayerEffectValue(0);
            useActionParam->setMonsterEffectValue(0);
            actor->haveStatusInfo_.setAstoronFailed(true);
            return false;
        }
    }
    return true;
}

THUMB void status::ActionCheckTarget::checkFubaha(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target != NULL && UseAction::isFubaha(actionIndex)) {
        target->haveStatusInfo_.setFubahaFlag(true);
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_FUBAHA)) {
            useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ / 2);
            useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ / 2);
        }
    }
}

THUMB void status::ActionCheckTarget::checkDefence(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target == NULL) {
        return;
    }
    if (ActionParam::getRecord(actionIndex)->typeID == 1) {
        StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
        if (statusChange.isDefenceEnable()) {
            if (statusChange.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) == 0x47) {
                if (useActionParam->playerEffectValue_ != 1) {
                    useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ / 2);
                }
                if (useActionParam->monsterEffectValue_ != 1) {
                    useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ / 2);
                }
                if (useActionParam->effectValue_ != 1) {
                    useActionParam->effectValue_ = useActionParam->effectValue_ / 2;
                }
                if (useActionParam->effectValueOrg_ != 1) {
                    useActionParam->effectValueOrg_ = useActionParam->effectValueOrg_ / 2;
                }
            } else if (statusChange.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) == 0x48) {
                int itemIndex = dq6::level::g_LevelDataUtility.getItemIndexFromAddAction(actionIndex);
                if (!(char)((dq6::level::ItemData::getRecord(itemIndex)->byte_29 & 2) >> 1)) {
                    useActionParam->effectValue_ = useActionParam->effectValue_ / 5;
                    useActionParam->effectValueOrg_ = useActionParam->effectValueOrg_ / 5;
                    useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ / 5);
                    useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ / 5);
                }
            }
        }
        if (statusChange.isStrengthDefenceEnable()) {
            if ((char)((ActionParam::getRecord(actionIndex)->byte_48 & 0x10) >> 4)) {
                useActionParam->effectValue_ = useActionParam->effectValue_ / 10;
                useActionParam->effectValueOrg_ = useActionParam->effectValueOrg_ / 10;
                useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ / 10);
                useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ / 10);
            }
        }
        if (statusChange.isSutemi()) {
            if (ActionParam::getRecord(actionIndex)->type != 0xb) {
                useActionParam->effectValue_ = useActionParam->effectValue_ * 2;
                useActionParam->effectValueOrg_ = useActionParam->effectValueOrg_ * 2;
                useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ * 2);
                useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ * 2);
            }
        }
    }
}

THUMB bool status::ActionCheckTarget::checkJouk(UseActionParam* useActionParam)
{
    bool jouk;
    bool doragoram;
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL) {
        return false;
    }
    actor->haveStatusInfo_.setActorJouk(false);
    if (target == NULL) {
        return false;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_48 & 0x20) >> 5)) {
        return false;
    }
    if (actor->haveStatusInfo_.isKaishin()) {
        return false;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_TAMEKEI)) {
        if (actor->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_TAMEKEI) == 0x4a) {
            return false;
        }
        if (actor->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_TAMEKEI) == 0x9e) {
            return false;
        }
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    jouk = false;
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MIKAWASHI)) {
        if (DssRand::rand(2) == 0) {
            jouk = true;
        }
    } else if (target->haveStatusInfo_.haveEquipment_.isEquipment(0x75)) {
        if (DssRand::rand(6) == 0) {
            jouk = true;
        }
    } else {
        if (target->characterType_ == MONSTER && target->haveBattleStatus_.isJouk()) {
            jouk = true;
        }
        if (target->characterType_ == PLAYER) {
            doragoram = false;
            if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DORAGORAM)) {
                doragoram = true;
            }
            if (doragoram) {
                jouk = false;
                if (target->haveBattleStatus_.isJouk()) {
                    jouk = true;
                }
            } else if (target->haveStatusInfo_.getAgility(0) >= 500) {
                if (DssRand::rand(6) == 0) {
                    jouk = true;
                }
            } else if (PartyStatusJobUtility::isJobJoukOverLv5(target)) {
                jouk = true;
            } else if (target->haveStatusInfo_.getAgility(0) >= 400 && target->haveStatusInfo_.getAgility(0) < 500) {
                if (DssRand::rand(24) == 0) {
                    jouk = true;
                }
            } else if (PartyStatusJobUtility::isJobJoukUnderLv4(target)) {
                jouk = true;
            } else if (target->haveStatusInfo_.getAgility(0) < 400) {
                if (DssRand::rand(64) == 0) {
                    jouk = true;
                }
            }
        }
    }
    if (jouk) {
        useActionParam->effectValue_ = 0;
        useActionParam->setPlayerEffectValue(0);
        useActionParam->setMonsterEffectValue(0);
        UseActionMessage& message = useActionParam->message_[useActionParam->currentTarget_];
        ActionMessageSetup::setExecMessage(actionIndex, message, false);
        ActionMessageSetup::setResultMessage(message, 0xc3992, 0);
        useActionParam->unknown658_ = 0;
        target->haveStatusInfo_.setTargetJouk(true);
        target->haveStatusInfo_.setTargetJoukForTest(true);
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
        target->haveStatusInfo_.joukCount_++;
        actor->haveStatusInfo_.setActorJouk(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckTarget::checkDestroy(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL) {
        return false;
    }
    if (target == NULL) {
        return false;
    }
    if (useActionParam->flag106_ || useActionParam->flag104_ || useActionParam->flag105_) {
        return false;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_48 & 0x20) >> 5)) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isKaishin()) {
        return false;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (target->characterType_ == PLAYER && PartyStatusJobUtility::isJobDestroy(target)) {
        UseActionMessage& message = useActionParam->message_[useActionParam->currentTarget_];
        ActionMessageSetup::setExecMessage(actionIndex, message, false);
        ActionMessageSetup::setResultMessage(message, 0xc3994, 0);
        useActionParam->unknown658_ = 0;
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
        actor->haveStatusInfo_.setActionDestroy(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckTarget::changeTargetForParry(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int index = useActionParam->currentTarget_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
    if (actor == NULL) {
        return false;
    }
    if (target == NULL) {
        return false;
    }
    if (actor->haveStatusInfo_.isKaishin()) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isTsukon1()) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isTsukon2()) {
        return false;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (!statusChange.isUkenagashi()) {
        return false;
    }
    if ((char)((ActionParam::getRecord(actionIndex)->byte_4C & 4) >> 2)) {
        int result;
        switch (DssRand::rand(5)) {
        case 0:
        case 1:
        case 2:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        default:
            result = 2;
            break;
        }
        UseActionFlag::workParam_[0] = target->haveStatusInfo_.haveStatus_.playerIndex_;
        UseActionFlag::unk_2C_ = target;
        if (result == 0) {
            CharacterStatus* newTarget;
            if (target->characterType_ == PLAYER) {
                newTarget = g_Monster.getMonsterStatusRandomForAliveWithout(target);
            } else {
                newTarget = PartyStatusUtility::getPlayerStatusRandomForAliveWithout(target);
            }
            if (newTarget) {
                target = newTarget;
                actor->haveStatusInfo_.setParrySuccess(true);
                useActionParam->setTargetCharacterStatus(index, newTarget);
                saveTarget(useActionParam, -1);
            } else {
                result = 2;
            }
        }
        if (result == 1) {
            CharacterStatus* newTarget;
            if (target->characterType_ == PLAYER) {
                newTarget = PartyStatusUtility::getPlayerStatusRandomForAliveWithout(target);
            } else {
                newTarget = g_Monster.getMonsterStatusRandomForAliveWithout(target);
            }
            if (newTarget) {
                if (target == newTarget) {
                    actor->haveStatusInfo_.setParrySuccess(false);
                } else {
                    actor->haveStatusInfo_.setParrySuccess(true);
                    useActionParam->setTargetCharacterStatus(index, newTarget);
                    saveTarget(useActionParam, -1);
                }
            } else {
                result = 2;
            }
        }
        if (result == 2) {
            actor->haveStatusInfo_.setParrySuccess(false);
        }
        int current = useActionParam->currentTarget_;
        int mess = statusChange.getResultMessage(ActionParam::ACTIONTYPE_DEFENCE, PLAYER);
        ActionMessageSetup::setSpecialMessage(useActionParam->message_[current], mess, 0, 0, 0);
        actor->haveStatusInfo_.setParryExecute(true);
        useActionParam->targetCharacterStatus_[current]->haveStatusInfo_.clearUseActionEffectValue();
    }
    return true;
}

THUMB bool status::ActionCheckTarget::checkPoison(UseActionParam* useActionParam)
{
    return true;
}

THUMB bool status::ActionCheckTarget::checkMegazaru(UseActionParam* useActionParam)
{
    bool flag;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    int actionIndex = useActionParam->actionIndex_;
    flag = false;
    if (actionIndex == 0x3a) {
        flag = true;
    }
    if (actionIndex == 0x1f1) {
        flag = true;
    }
    if (actionIndex == 0x58) {
        flag = true;
    }
    if (flag) {
        if (actor == target) {
            return false;
        }
        if (useActionParam->targetCount_ == 0) {
            return false;
        }
        if (useActionParam->targetCount_ == 1 && actor == useActionParam->targetCharacterStatus_[0]) {
            return false;
        }
    }
    return true;
}

THUMB void status::ActionCheckTarget::checkTarget(UseActionParam* useActionParam)
{
}

THUMB void status::ActionCheckTarget::checkActionEnd(UseActionParam* useActionParam)
{
    checkReleaseConfusionSleep(useActionParam);
    checkMahokite(useActionParam);
    checkManeMane(useActionParam);
}

THUMB void status::ActionCheckTarget::checkReleaseConfusionSleep(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL || target == NULL || actor->haveStatusInfo_.isMiss() || target->haveStatusInfo_.isSleepTurn() || useActionParam->effectValue_ == 0) {
        return;
    }
    if (UseAction::isReleaseConfusion(actionIndex) && !target->haveStatusInfo_.isDeath()) {
        StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_KONRAN)) {
            bool success = false;
            if (target->characterType_ == PLAYER) {
                success = DssRand::rand(2) == 0 ? true : false;
            }
            if (target->characterType_ == MONSTER) {
                success = DssRand::rand(4) == 0 ? true : false;
            }
            if (success) {
                statusChange.release(ActionParam::ACTIONTYPE_KONRAN);
                target->haveStatusInfo_.setStatusChangeRelease(true);
                target->haveStatusInfo_.setActionDisable(true);
                ActionMessageSetup::setAddMessage(useActionParam->message_[useActionParam->currentTarget_], 0xc3e9c, 0);
            }
        }
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
            bool success = false;
            if (target->characterType_ == PLAYER) {
                success = DssRand::rand(2) == 0 ? true : false;
            }
            if (target->characterType_ == MONSTER) {
                success = DssRand::rand(4) == 0 ? true : false;
            }
            if (success) {
                statusChange.release(ActionParam::ACTIONTYPE_NEMURI);
                target->haveStatusInfo_.setStatusChangeRelease(true);
                target->haveStatusInfo_.setActionDisable(true);
                UseActionMessage& message = useActionParam->message_[useActionParam->currentTarget_];
                if (message.addMessage_[0]) {
                    message.addMessage_[1] = 0xc3e92;
                } else {
                    ActionMessageSetup::setAddMessage(message, 0xc3e92, 0);
                }
            }
        }
    }
}

THUMB void status::ActionCheckTarget::checkMahokite(UseActionParam* useActionParam)
{
}

THUMB void status::ActionCheckTarget::checkManeMane(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == target) {
        return;
    }
    if (target == NULL) {
        return;
    }
    if (!(char)(ActionParam::getRecord(actionIndex)->byte_4D & 7)) {
        return;
    }
    if (actor->haveStatusInfo_.isManemaneExec()) {
        return;
    }
    if (target->haveStatusInfo_.isManeMane() && (char)(ActionParam::getRecord(actionIndex)->byte_4D & 7) == 1) {
        return;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_DEFENCE)
        && statusChange.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) == 0x52) {
        actor->maneManePartner_ = (int)target;
        target->haveStatusInfo_.setManeMane(true);
        target->haveStatusInfo_.maneManeActionIndex_ = actionIndex;
    }
}

THUMB bool status::ActionCheckTarget::checkTargetMahokanta(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL) {
        return false;
    }
    if (target == NULL) {
        return false;
    }
    if (actor == target) {
        return false;
    }
    if (target->haveStatusInfo_.isDeath()) {
        return false;
    }
    if (target->characterType_ == PLAYER && PartyStatus::isInsideCarriageForPlayerIndex(target->haveStatusInfo_.haveStatus_.playerIndex_)) {
        return false;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    if (UseAction::isMahokanta(actionIndex)) {
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHOKANTA)) {
            int index = useActionParam->currentTarget_;
            int mess = statusChange.getResultMessage(ActionParam::ACTIONTYPE_MAHOKANTA, target->characterType_);
            useActionParam->message_[index].addSpclMessage(mess);
            return true;
        }
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHOKANTA_ONCE)) {
            int index = useActionParam->currentTarget_;
            int mess = statusChange.getResultMessage(ActionParam::ACTIONTYPE_MAHOKANTA_ONCE, target->characterType_);
            UseActionMessage& message = useActionParam->message_[index];
            message.addSpclMessage(mess);
            message.addMessage_[0] = statusChange.getReleaseMessage(ActionParam::ACTIONTYPE_MAHOKANTA_ONCE);
            statusChange.release(ActionParam::ACTIONTYPE_MAHOKANTA_ONCE);
            return true;
        }
        if (target->haveStatusInfo_.haveEquipment_.isEquipment(0x78) && DssRand::rand(3) == 0) {
            int index = useActionParam->currentTarget_;
            int mess = statusChange.getResultMessage2(ActionParam::ACTIONTYPE_MAHOKANTA, target->characterType_);
            mess = 0xc39a5;
            useActionParam->message_[index].addSpclMessage(mess);
            return true;
        }
        if (target->haveStatusInfo_.haveEquipment_.isEquipment(0x69) && DssRand::rand(3) == 0) {
            int index = useActionParam->currentTarget_;
            int mess = statusChange.getResultMessage2(ActionParam::ACTIONTYPE_MAHOKANTA, target->characterType_);
            mess = 0xc39a5;
            useActionParam->message_[index].addSpclMessage(mess);
            return true;
        }
    }
    if ((char)((ActionParam::getRecord(actionIndex)->byte_4C & 8) >> 3)) {
        target->haveStatusInfo_.setFollowWindFlag(true);
    }
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_OIKAZE) && (char)((ActionParam::getRecord(actionIndex)->byte_4C & 8) >> 3)) {
        int index = useActionParam->currentTarget_;
        int mess = statusChange.getResultMessage(ActionParam::ACTIONTYPE_OIKAZE, target->characterType_);
        UseActionMessage& message = useActionParam->message_[index];
        message.addSpclMessage(mess);
        message.addMessage_[0] = statusChange.getReleaseMessage(ActionParam::ACTIONTYPE_OIKAZE);
        statusChange.release(ActionParam::ACTIONTYPE_OIKAZE);
        UseActionFlag::workParam_[0] = target->haveStatusInfo_.haveStatus_.playerIndex_;
        UseActionFlag::unk_2C_ = target;
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckTarget::checkTargetKyushoduki(UseActionParam* useActionParam)
{
    if (useActionParam->actionIndex_ != 0x83) {
        return true;
    }
    if (useActionParam->actionDefenceValue_ == 0) {
        useActionParam->message_[0].resultMessage_[0] = 0xc3aed;
        return false;
    }
    return true;
}

THUMB void status::ActionCheckTarget::checkActorImmediateAttack(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target == NULL) {
        return;
    }
    actor->haveStatusInfo_.setImmediateDeathItem(false);
    actor->haveStatusInfo_.setParadhinImmidiateDeath(false);
    if (target->characterType_ == PLAYER) {
        return;
    }
    if (target->haveStatusInfo_.isManusaFailed()) {
        return;
    }
    if (useActionParam->effectValue_ == 0) {
        return;
    }
    if (UseActionFlag::eventBattle_ != 0) {
        return;
    }
    if (actionIndex != 0x46) {
        return;
    }
    if (PartyStatusJobUtility::isJobImmediateDeath(actor)) {
        actor->haveStatusInfo_.setImmediateDeathItem(true);
        actor->haveStatusInfo_.setParadhinImmidiateDeath(true);
    }
}

THUMB bool status::ActionCheckTarget::isCarriageInside(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor == NULL) {
        return false;
    }
    if (target == NULL) {
        return false;
    }
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (UseAction::getUseArea(actionIndex) != UseAction::BattleHorse) {
        return false;
    }
    if (target->characterType_ == PLAYER && PartyStatus::isInsideCarriageForPlayerIndex(actor->haveStatusInfo_.haveStatus_.playerIndex_)) {
        return true;
    }
    return false;
}
