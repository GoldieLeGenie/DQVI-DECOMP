#pragma ipa file
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/SplitMessage.hpp"
#include "main/global/Global.hpp"
#include "main/util/PartUtility.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline dq6::level::SplitMessage* dq6::level::SplitMessage::getRecord(int index)
{
    return (SplitMessage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::SplitMessage::getArraySize()
{
    return binary_.getRecordCount();
}

dq6::level::SplitMessage* status::ActionMessageSplit::splitMessage_;
int status::ActionMessageSplit::actionIndex_;
int status::ActionMessageSplit::splitFlag_;
status::UseActionParam* status::ActionMessageSplit::useActionParam_;
int status::ActionMessageSplit::chgActionIndex_;
int status::ActionMessageSplit::srcExecMess_;
int status::ActionMessageSplit::desExecMess_;
int status::ActionMessageSplit::srcResultMess_;
int status::ActionMessageSplit::desResultMess_;

inline void status::ActionMessageSplit::getSplitRecord(int index)
{
    splitMessage_ = dq6::level::SplitMessage::getRecord(index);
}

THUMB __declspec(noinline) bool status::ActionMessageSplit::isSplitMessage(int mess)
{
    if ((unsigned int)mess < 0xaae60) {
        return false;
    }
    if ((unsigned int)mess > 0xc34ff) {
        return false;
    }
    return true;
}

THUMB int status::ActionMessageSplit::setSplitMessage(CharacterStatus* actor, CharacterStatus* target, UseActionMessage& useActionMessage, int actionIndex)
{
    useActionMessage.getExecMessage(0);
    actionIndex_ = actionIndex;
    splitFlag_ = false;
    useActionMessage.beforeMessage_[0] = setSplitMessage(actor, target, useActionMessage.beforeMessage_[0]);
    useActionMessage.execMessage_[0] = setSplitMessage(actor, target, useActionMessage.getExecMessage(0));
    useActionMessage.execMessage_[1] = setSplitMessage(actor, target, useActionMessage.getExecMessage(1));
    useActionMessage.spclMessage_[0] = setSplitMessage(actor, target, useActionMessage.spclMessage_[0]);
    useActionMessage.resultMessage_[0] = setSplitMessage(actor, target, useActionMessage.getResultMessage(0));
    useActionMessage.addMessage_[0] = setSplitMessage(actor, target, useActionMessage.addMessage_[0]);
    return splitFlag_;
}

THUMB int status::ActionMessageSplit::setSplitMessageForFinish(CharacterStatus* actor, CharacterStatus* target, int actionIndex)
{
    actionIndex_ = actionIndex;
    UseActionMessage& useActionMessage = useActionParam_->message_[0];
    useActionMessage.finishMessage_[0] = setSplitMessage(actor, target, useActionMessage.finishMessage_[0]);
    return splitFlag_;
}

THUMB int status::ActionMessageSplit::getSplitMessage(CharacterStatus* actor, CharacterStatus* target, int actionIndex, int mess)
{
    actionIndex_ = actionIndex;
    return setSplitMessage(actor, target, mess);
}

THUMB __declspec(noinline) int status::ActionMessageSplit::setSplitMessage(CharacterStatus* actor, CharacterStatus* target, int mess)
{
    int ret;
    int splitIndex = -1;
    ret = getEventMessage(mess);
    if (ret != 0) {
        return ret;
    }
    if (!isSplitMessage(mess)) {
        return mess;
    }
    if (mess == 0 && (actionIndex_ != 0x167 || actionIndex_ != 0x16f)) {
        return 0;
    }
    unsigned int arrayMax = dq6::level::SplitMessage::getArraySize();
    for (unsigned int i = 0; i < arrayMax; i++) {
        getSplitRecord(i);
        if (mess == splitMessage_->branch) {
            splitIndex = i;
            break;
        }
    }
    if (splitIndex == -1) {
        return mess;
    }
    ret = getMessageTargetDieImmediately(target, splitIndex);
    if (ret == 0) {
        ret = getMessageTargetPcNearDeathDamage(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetMonsterNearDeathDamage(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetMpNoZero(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetMpZero(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessagePlayerOne(target, splitIndex, mess);
    }
    if (ret == 0) {
        ret = getMessagePlayerMany(target, splitIndex, mess);
    }
    if (ret == 0) {
        ret = getMessageMonster1GSingular(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageMonster1GPlural(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageMonsterD(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetOne(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetMany(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetNoPosonOrVenom(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetPosonOrVenom(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetNoManusa(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetManusa(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetAlive(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetDead(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetSleep(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetSpazz(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetOnceBreak(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetNoSleepSlazzOnceBreak(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetNoMosyasu(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetMosyasu(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageActorBarballa(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageActorNotBarballa(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageWinRightHand(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageWinLeftHand(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageDrawHand(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageHeads(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageReverse(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSuccessUkenagashi(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageFailedUkenagashi(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSuccessManemane(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageFailedManemane(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseBag(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseNoBag(useActionParam_, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoSpace(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageRuraOff(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoUse(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseHazamaField(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNotCarriageEnable(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseInBuilding(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageRideOn(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageAbleToFry(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageRiremitoOff(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageItemInBox(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageMonsterInBox(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageGoldInBox(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageZeroInBox(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageItemInPot(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageMonsterInPot(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageGoldInPot(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageZeroInPot(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoTarget(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNorthEast(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSouthEast(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNorthWest(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSouthWest(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageFindItem(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageFindGold(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNotFind(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageActorMale(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageActorNotMale(actor, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSpecial(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageTargetSleepSlazzPath(target, splitIndex);
    }
    if (ret == 0) {
        ret = getMessageDisableGround(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageEnableGroundFailed(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseS07d(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoUseS07d(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseNoInField(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseInFieldWithoutEncount(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoEnergyOn(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoEnergyOff(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageSpiritSong(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageNoSpiritSong(splitIndex);
    }
    if (ret == 0) {
        ret = getMessageUseInField(splitIndex);
    }
    return ret;
}

THUMB __declspec(noinline) void status::ActionMessageSplit::setEventMessage(int actionIndex, int srcExecMess, int desExecMess, int srcResultMess, int desResultMess)
{
    chgActionIndex_ = actionIndex;
    srcExecMess_ = srcExecMess;
    desExecMess_ = desExecMess;
    srcResultMess_ = srcResultMess;
    desResultMess_ = desResultMess;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getEventMessage(int mess)
{
    if (chgActionIndex_ == actionIndex_) {
        if (srcExecMess_ == mess) {
            return desExecMess_;
        }
        if (srcResultMess_ == mess) {
            return desResultMess_;
        }
    }
    return 0;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetDieImmediately(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetDieImmediately == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isDeath()) {
        ret = splitMessage_->targetDieImmediately;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetPcNearDeathDamage(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetPcNearDeathDamage == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isDeath()) {
        ret = splitMessage_->targetPcNearDeathDamage;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetMonsterNearDeathDamage(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    return 0;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetMpNoZero(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetMpNoZero == 0) {
        return 0;
    }
    int ret = 0;
    if (!target->haveStatusInfo_.isConditionMP0()) {
        ret = splitMessage_->targetMpNoZero;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetMpZero(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetMpZero == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionMP0()) {
        ret = splitMessage_->targetMpZero;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessagePlayerOne(CharacterStatus* target, int splitIndex, int mess)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->playerOne == 0) {
        return 0;
    }
    int ret = 0;
    if (target->characterType_ == PLAYER) {
        if (mess == 0xaae64 || mess == 0xaae88) {
            if (PartyStatusUtility::getAliveCountOutsideCarriage() == 1) {
                ret = splitMessage_->playerOne;
                splitFlag_ = 1;
            }
        } else if (PartyStatusUtility::getActionStartAliveCount() == 1) {
            ret = splitMessage_->playerOne;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessagePlayerMany(CharacterStatus* target, int splitIndex, int mess)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->playerMany == 0) {
        return 0;
    }
    int ret = 0;
    if (target->characterType_ == PLAYER) {
        if (mess == 0xaae64 || mess == 0xaae88) {
            if (PartyStatusUtility::getAliveCountOutsideCarriage() >= 2) {
                ret = splitMessage_->playerMany;
                splitFlag_ = 1;
            }
        } else if (PartyStatusUtility::getActionStartAliveCount() >= 2) {
            ret = splitMessage_->playerMany;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageMonster1GSingular(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->monster1GSingular == 0) {
        return 0;
    }
    int ret = 0;
    if ((ActionParam::getRecord(actionIndex_)->byte_4F & 7) == 2 && g_Monster.getMonsterCountInGroupAlive(target->characterGroup_) == 1) {
        ret = splitMessage_->monster1GSingular;
        splitFlag_ = 1;
        return ret;
    }
    if (g_Monster.getMonsterCallType() == 0) {
        ret = splitMessage_->monster1GSingular;
        splitFlag_ = 1;
    }
    if (actionIndex_ == 0x19f) {
        ret = 0;
        if (UseActionFlag::workParam_[1] == 0) {
            ret = splitMessage_->monster1GSingular;
            splitFlag_ = 1;
        }
    }
    if (actionIndex_ == 0x1a1) {
        ret = 0;
        if (UseActionFlag::workParam_[1] == 0) {
            ret = splitMessage_->monster1GSingular;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageMonster1GPlural(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->monster1GPlural == 0) {
        return 0;
    }
    int ret = 0;
    if ((ActionParam::getRecord(actionIndex_)->byte_4F & 7) == 2 && g_Monster.getMonsterCountInGroupAlive(target->characterGroup_) > 1) {
        ret = splitMessage_->monster1GPlural;
        splitFlag_ = 1;
        return ret;
    }
    if (target->characterType_ == MONSTER) {
        if (g_Monster.getMonsterCallType() == 1) {
            ret = splitMessage_->monster1GPlural;
            splitFlag_ = 1;
        }
        if (actionIndex_ == 0x19f) {
            ret = 0;
            if (UseActionFlag::workParam_[1] == 1) {
                ret = splitMessage_->monster1GPlural;
                splitFlag_ = 1;
            }
        }
        if (actionIndex_ == 0x1a1) {
            ret = 0;
            if (UseActionFlag::workParam_[1] == 1) {
                ret = splitMessage_->monster1GPlural;
                splitFlag_ = 1;
            }
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageMonsterD(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->monsterD == 0) {
        return 0;
    }
    int ret = 0;
    if (target->characterType_ == MONSTER) {
        if (g_Monster.getMonsterCallType() == 2) {
            ret = splitMessage_->monsterD;
            splitFlag_ = 1;
        }
        if (actionIndex_ == 0x19f) {
            ret = 0;
            if (UseActionFlag::workParam_[1] == 2) {
                ret = splitMessage_->monsterD;
                splitFlag_ = 1;
            }
        }
        if (actionIndex_ == 0x1a1) {
            ret = 0;
            if (UseActionFlag::workParam_[1] == 2) {
                ret = splitMessage_->monsterD;
                splitFlag_ = 1;
            }
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetOne(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->targetOne;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if (useActionParam->targetCount_ == 1) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetMany(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->targetMany;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if ((int)useActionParam->targetCount_ >= 2) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetNoPosonOrVenom(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetNoPosonOrVenom == 0) {
        return 0;
    }
    int ret = 0;
    if (!target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU) && !target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DOKU)) {
        ret = splitMessage_->targetNoPosonOrVenom;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetPosonOrVenom(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetPosonOrVenom == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU) || target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DOKU)) {
        ret = splitMessage_->targetPosonOrVenom;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetNoManusa(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetNoManusa == 0) {
        return 0;
    }
    int ret = 0;
    if (!target->haveStatusInfo_.isConditionManusa()) {
        ret = splitMessage_->targetNoManusa;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetManusa(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetManusa == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionManusa()) {
        ret = splitMessage_->targetManusa;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetAlive(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetAlive == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionAlive()) {
        ret = splitMessage_->targetAlive;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetDead(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetDead == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionDeath()) {
        ret = splitMessage_->targetDead;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetSleep(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetSleep == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionSleep()) {
        ret = splitMessage_->targetSleep;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetSpazz(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetSpazz == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.isConditionSpazz()) {
        ret = splitMessage_->targetSpazz;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetOnceBreak(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetOnceBreak == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_PATH_1)) {
        ret = splitMessage_->targetOnceBreak;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetNoSleepSlazzOnceBreak(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetNoSleepSlazzOnceBreak == 0) {
        return 0;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    int ret = 0;
    if (!statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI) && !statusChange.isEnable(ActionParam::ACTIONTYPE_MAHI) && !statusChange.isEnable(ActionParam::ACTIONTYPE_PATH_1)) {
        ret = splitMessage_->targetNoSleepSlazzOnceBreak;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetNoMosyasu(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetNoMosyasu == 0) {
        return 0;
    }
    int ret = 0;
    if (!target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOSYASU)) {
        ret = splitMessage_->targetNoMosyasu;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetMosyasu(CharacterStatus* target, int splitIndex)
{
    if (target == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->targetMosyasu == 0) {
        return 0;
    }
    int ret = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOSYASU)) {
        ret = splitMessage_->targetMosyasu;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageActorBarballa(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->actorBarballa;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if (actor->haveStatusInfo_.haveStatus_.playerIndex_ == 5) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageActorNotBarballa(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->actorNotBarballa;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if (actor->haveStatusInfo_.haveStatus_.playerIndex_ != 5) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageWinRightHand(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->winRightHand == 0) {
        return 0;
    }
    int ret = 0;
    if (DssRand::rand(3) == 0) {
        ret = splitMessage_->winRightHand;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageWinLeftHand(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->winLeftHand == 0) {
        return 0;
    }
    int ret = 0;
    if (DssRand::rand(3) == 0) {
        ret = splitMessage_->winLeftHand;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageDrawHand(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->drawHand;
    if (mess == 0) {
        return 0;
    }
    splitFlag_ = 1;
    return mess;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageHeads(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->heads == 0) {
        return 0;
    }
    int ret = 0;
    if (DssRand::rand(2) == 0) {
        ret = splitMessage_->heads;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageReverse(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->reverse;
    if (mess == 0) {
        return 0;
    }
    splitFlag_ = 1;
    return mess;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSuccessUkenagashi(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->successUkenagashi == 0) {
        return 0;
    }
    int ret = 0;
    if (actor->haveStatusInfo_.isParryExecute() && actor->haveStatusInfo_.isParrySuccess()) {
        ret = splitMessage_->successUkenagashi;
    }
    splitFlag_ = 1;
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageFailedUkenagashi(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    if (splitMessage_->failedUkenagashi == 0) {
        return 0;
    }
    int ret = 0;
    if (actor->haveStatusInfo_.isParryExecute() && !actor->haveStatusInfo_.isParrySuccess()) {
        ret = splitMessage_->failedUkenagashi;
    }
    splitFlag_ = 1;
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSuccessManemane(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    return 0;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageFailedManemane(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    return 0;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseBag(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->useBag;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if (useActionParam->useBaseHaveItem_ != NULL) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseNoBag(UseActionParam* useActionParam, int splitIndex)
{
    if (useActionParam == NULL) {
        return 0;
    }
    getSplitRecord(splitIndex);
    int mess = splitMessage_->useNoBag;
    if (mess == 0) {
        return 0;
    }
    int ret = 0;
    if (useActionParam->useBaseHaveItem_ == NULL) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoSpace(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->noSpace != 0) {
        if (utl::PartUtility::isFieldPart()) {
            int fieldType = g_Global.getFieldType();
            if (cmn::g_cmnPartyInfo.rideOnType_ != 0) {
                ret = splitMessage_->noSpace;
                splitFlag_ = 1;
            } else if (fieldType == 2 || fieldType == 3) {
                ret = splitMessage_->noSpace;
                splitFlag_ = 1;
            } else if (!((fld::FieldActionCarpet*)((char*)&fld::FieldPlayerManager::getSingleton() + 0x1a4))->isGetOn()) {
                ret = splitMessage_->noSpace;
                splitFlag_ = 1;
            }
        } else if (isTownMapTypeField() == 1) {
            ret = splitMessage_->noSpace;
            splitFlag_ = 1;
        } else if (g_Global.nextMapNameId == 0x549) {
            ret = splitMessage_->noSpace;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoUse(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->noUse != 0) {
        if ((actionIndex_ == 0xb3 || actionIndex_ == 0x14d || actionIndex_ == 0x159) && !g_StageAttribute.isRula()) {
            ret = splitMessage_->noUse;
            splitFlag_ = 1;
        }
        if (actionIndex_ == 0xb4) {
            if (!utl::PartUtility::isTownPart()) {
                ret = splitMessage_->noUse;
                splitFlag_ = 1;
            }
            if (!g_StageAttribute.isRiremito()) {
                ret = splitMessage_->noUse;
                splitFlag_ = 1;
            }
        }
        if (actionIndex_ == 0x16f) {
            ret = splitMessage_->noUse;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseHazamaField(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->useHazamaField != 0 && utl::PartUtility::isFieldPart() && g_Global.getFieldType() == 3) {
        ret = splitMessage_->useHazamaField;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNotCarriageEnable(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->notCarriageEnable != 0) {
        if (!g_Party.isCarriageEnter()) {
            ret = splitMessage_->notCarriageEnable;
            splitFlag_ = 1;
        }
        if (isTownMapTypeField() == 1) {
            ret = splitMessage_->notCarriageEnable;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseInBuilding(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->useInBuilding != 0) {
        if (!utl::PartUtility::isFieldPart()) {
            ret = splitMessage_->useInBuilding;
            splitFlag_ = 1;
        } else if (g_Global.nextMapNameId == 0x549) {
            ret = splitMessage_->noSpace;
            splitFlag_ = 1;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageAbleToFry(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    int mess = splitMessage_->ableToFry;
    if (mess != 0) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageRuraOff(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->ruraOff != 0 && g_StageAttribute.isRulaDisable()) {
        ret = splitMessage_->ruraOff;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageRiremitoOff(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->riremitoOff != 0 && g_StageAttribute.isRiremitoDisable()) {
        ret = splitMessage_->riremitoOff;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageItemInBox(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->itemInBox != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x37 && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 3) {
            ret = splitMessage_->itemInBox;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageMonsterInBox(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->monsterInBox != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x37 && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 5) {
            ret = splitMessage_->monsterInBox;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageGoldInBox(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->goldInBox != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x37 && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 4) {
            ret = splitMessage_->goldInBox;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageZeroInBox(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->zeroInBox != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x37 && (twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 1 || twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 2)) {
            ret = splitMessage_->zeroInBox;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageItemInPot(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->itemInPot != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x2a && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 3) {
            ret = splitMessage_->itemInPot;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageMonsterInPot(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->monsterInPot != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x2a && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 5) {
            ret = splitMessage_->monsterInPot;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageGoldInPot(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->goldInPot != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        if (twn::TownFurnitureManager::getSingleton()->getCofferType(uid) == 0x2a && twn::TownFurnitureManager::getSingleton()->checkCoffer(uid) == 4) {
            ret = splitMessage_->goldInPot;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageZeroInPot(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->zeroInPot != 0 && utl::PartUtility::isTownPart() == 1) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        twn::TownFurnitureManager* furniture = twn::TownFurnitureManager::getSingleton();
        if (furniture->getCofferType(uid) == 0x2a && (furniture->checkCoffer(uid) == 1 || furniture->checkCoffer(uid) == 2)) {
            ret = splitMessage_->zeroInPot;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoTarget(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    int mess = splitMessage_->noTarget;
    if (mess != 0) {
        ret = mess;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNorthEast(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->northEast != 0 && utl::PartUtility::isFieldPart()) {
        int x = 0;
        int y = 0;
        fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        if (x <= 0 && y >= 0) {
            ret = splitMessage_->northEast;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSouthEast(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->northEast != 0 && utl::PartUtility::isFieldPart()) {
        int x = 0;
        int y = 0;
        fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        if (x <= 0 && y < 0) {
            ret = splitMessage_->southEast;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNorthWest(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->northWest != 0 && utl::PartUtility::isFieldPart()) {
        int x = 0;
        int y = 0;
        fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        if (x > 0 && y >= 0) {
            ret = splitMessage_->northWest;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSouthWest(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->southWest != 0 && utl::PartUtility::isFieldPart()) {
        int x = 0;
        int y = 0;
        fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        if (x > 0 && y < 0) {
            ret = splitMessage_->southWest;
            splitFlag_ = 0;
        }
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageFindItem(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    int mess = splitMessage_->findItem;
    if (mess != 0 && g_StageTemporary.anahoriItem_ != 0) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageFindGold(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    int mess = splitMessage_->findGold;
    if (mess != 0 && g_StageTemporary.anahoriGold_ != 0) {
        ret = mess;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNotFind(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    int mess = splitMessage_->notFind;
    if (mess != 0) {
        ret = mess;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageActorMale(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->actorMale == 0) {
        return ret;
    }
    if (actor->haveStatusInfo_.haveStatus_.getSex() == 0) {
        ret = splitMessage_->actorMale;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageActorNotMale(CharacterStatus* actor, int splitIndex)
{
    if (actor == NULL) {
        return 0;
    }
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->actorMale == 0) {
        return ret;
    }
    if (actor->haveStatusInfo_.haveStatus_.getSex() != 0) {
        ret = splitMessage_->actorNotMale;
        splitFlag_ = 0;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSpecial(int splitIndex)
{
    getSplitRecord(splitIndex);
    int mess = splitMessage_->special;
    splitFlag_ = 1;
    return mess;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageTargetSleepSlazzPath(CharacterStatus* target, int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    bool flag = false;
    if (target == NULL) {
        return ret;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
        flag = true;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
        flag = true;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_PATH_1)) {
        flag = true;
    }
    if (flag) {
        ret = splitMessage_->targetSleepSlazzPath;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageDisableGround(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (g_StageAttribute.isDisableGround()) {
        ret = splitMessage_->disableGround;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageEnableGroundFailed(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (g_StageAttribute.isEnableGroundFailed()) {
        ret = splitMessage_->enableGroundFailed;
        splitFlag_ = 1;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoUseS07d(int splitIndex)
{
    getSplitRecord(splitIndex);
    if (splitMessage_->noUseS07d == 0) {
        return 0;
    }
    splitFlag_ = 1;
    return splitMessage_->noUseS07d;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseS07d(int splitIndex)
{
    int ret = 0;
    if (g_Global.nextMapNameId == 0x41d) {
        getSplitRecord(splitIndex);
        if (splitMessage_->useS07d == 0) {
            return 0;
        }
        splitFlag_ = 1;
        ret = splitMessage_->useS07d;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageRideOn(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->rideOn == 0) {
        return ret;
    }
    if (cmn::g_cmnPartyInfo.rideOnType_ != 0) {
        splitFlag_ = 1;
        ret = splitMessage_->rideOn;
    }
    if (utl::PartUtility::isTownPart() == 1) {
        splitFlag_ = 1;
        ret = splitMessage_->rideOn;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseNoInField(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->useNoInField == 0) {
        return ret;
    }
    if (!utl::PartUtility::isFieldPart()) {
        splitFlag_ = 1;
        ret = splitMessage_->useNoInField;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseInFieldWithoutEncount(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->useInFieldWithoutEncount == 0) {
        return ret;
    }
    if (g_BattleResult.getMonsterEncountCount() == 0) {
        splitFlag_ = 1;
        ret = splitMessage_->useInFieldWithoutEncount;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoEnergyOn(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->noEnergyOn == 0) {
        return ret;
    }
    if (HaveStatusInfo::apathy_) {
        splitFlag_ = 1;
        ret = splitMessage_->noEnergyOff;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoEnergyOff(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->noEnergyOff == 0) {
        return ret;
    }
    if (!HaveStatusInfo::apathy_) {
        splitFlag_ = 1;
        ret = splitMessage_->noEnergyOff;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageSpiritSong(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->spiritSong == 0) {
        return ret;
    }
    if (actionIndex_ == 0x50 || actionIndex_ == 0x1f6) {
        splitFlag_ = 1;
        ret = splitMessage_->spiritSong;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageNoSpiritSong(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->noSpiritSong == 0) {
        return ret;
    }
    if (actionIndex_ != 0x50 && actionIndex_ != 0x1f6) {
        splitFlag_ = 1;
        ret = splitMessage_->noSpiritSong;
    }
    return ret;
}

THUMB __declspec(noinline) int status::ActionMessageSplit::getMessageUseInField(int splitIndex)
{
    int ret = 0;
    getSplitRecord(splitIndex);
    if (splitMessage_->useInField == 0) {
        return ret;
    }
    if (utl::PartUtility::isFieldPart()) {
        splitFlag_ = 1;
        ret = splitMessage_->useInField;
    }
    return ret;
}

THUMB __declspec(noinline) bool status::ActionMessageSplit::isTownMapTypeField()
{
    int id = g_Global.nextMapNameId;
    if (id == 0x53d || id == 0x540 || id == 0x543 || id == 0x546) {
        return true;
    }
    return false;
}
