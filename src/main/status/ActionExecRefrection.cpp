#include "main/status/ActionExecRefrection.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/BaseHaveItem.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB int status::ActionExecRefrection::execActionEffect(UseActionParam* useActionParam)
{
    HaveStatusInfo* haveStatusInfo;
    int result;
    int type;
    int callCount;
    int callIndex;
    int itemCount;
    int itemIndex;
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    type = ActionParam::getRecord(actionIndex)->typeID;
    if (useActionParam->actionDefenceValue_ == 0) {
        actor->haveStatusInfo_.setActionDefenceSuccess(false);
        if (target) {
            target->haveStatusInfo_.setUseActionEffectValue(0, 0);
        }
        return 0;
    }
    actor->haveStatusInfo_.setActionDefenceSuccess(true);
    result = 1;
    BaseActionStatus::actionIndex_ = actionIndex;
    BaseActionStatus::setEffectValue(useActionParam->effectValue_, useActionParam->playerEffectValue_, useActionParam->monsterEffectValue_, useActionParam->effectValueOrg_);
    ActionMessageSetup::instantDeath_ = 0;
    if (actor->haveStatusInfo_.isParadhinImmidiateDeath()) {
        type = 3;
    }
    switch (type) {
    case 0:
        result = BaseActionStatus::actionTypeNone(actor, target);
        break;
    case 1:
        result = BaseActionStatus::actionTypeDamage(actor, target);
        ActionMessageSetup::instantDeath_ = 1;
        if (actionIndex == 0x17) {
            ActionMessageSetup::instantDeath_ = 0;
        }
        if (actionIndex == 0x1f0) {
            ActionMessageSetup::instantDeath_ = 0;
        }
        break;
    case 2:
        result = BaseActionStatus::actionTypeRecovery(target);
        break;
    case 3:
        result = BaseActionStatus::actionTypeInstantDeath(actor, target);
        break;
    case 4:
        result = BaseActionStatus::actionTypeRebirth(actor, target);
        break;
    case 5:
        result = BaseActionStatus::actionTypeAddMP(actor, target);
        break;
    case 6:
        result = BaseActionStatus::actionTypeSubMP(actor, target);
        break;
    case 7:
        result = BaseActionStatus::actionTypeStatusClear(target);
        break;
    case 8:
        if (useActionParam->currentTarget_ == 0) {
            result = BaseActionStatus::actionTypeCallFriend(actor);
        }
        break;
    case 9:
        BaseActionStatus::actionTypePartyReorder(target);
        break;
    case 0xa:
        BaseActionStatus::actionTypeChangeTactics();
        break;
    case 0xb:
        result = BaseActionStatus::actionTypeDisappear(target);
        break;
    case 0xc:
        result = BaseActionStatus::actionTypeAddStrength(target);
        break;
    case 0xd:
        result = BaseActionStatus::actionTypeAddAgility(target);
        break;
    case 0xe:
        result = BaseActionStatus::actionTypeAddProtection(target);
        break;
    case 0xf:
        result = BaseActionStatus::actionTypeAddWisdom(target);
        break;
    case 0x10:
        result = BaseActionStatus::actionTypeAddMaxHp(target);
        break;
    case 0x11:
        result = BaseActionStatus::actionTypeAddMaxMp(target);
        break;
    case 0x12:
        result = BaseActionStatus::actionTypeAddCool(target);
        break;
    case 0x13:
        BaseActionStatus::actionTypeAstoron(target);
        break;
    case 0x14:
        BaseActionStatus::actionTypeAstoronMonster(target);
        break;
    case 0x15:
        BaseActionStatus::actionTypeSpazz(target);
        break;
    case 0x16:
        result = BaseActionStatus::actionTypeSleep(target);
        break;
    case 0x32:
        BaseActionStatus::actionTypeNormalSleep(target);
        break;
    case 0x17:
        BaseActionStatus::actionTypeManusa(target);
        break;
    case 0x18:
        BaseActionStatus::actionTypeMabushiihikari(target);
        break;
    case 0x19:
        result = BaseActionStatus::actionTypeBaikiruto(target);
        break;
    case 0x37:
        result = BaseActionStatus::actionTypeDefenceAdd(target);
        break;
    case 0x38:
        result = BaseActionStatus::actionTypeDefenceSub(target);
        break;
    case 0x1b:
        BaseActionStatus::actionTypeActionDefenceChange(target);
        break;
    case 0x1c:
        BaseActionStatus::actionTypeFubaha(target);
        break;
    case 0x1e:
        BaseActionStatus::actionTypeMahokanta(target);
        break;
    case 0x1f:
        BaseActionStatus::actionTypeMahotan(target);
        break;
    case 0x1d:
        BaseActionStatus::actionTypeOikaze(target);
        break;
    case 0x20:
        result = BaseActionStatus::actionTypeMosyas(actor, target);
        break;
    case 0x21:
        BaseActionStatus::actionTypePowerSave(target);
        break;
    case 0x22:
        result = BaseActionStatus::actionTypeMahoton(target);
        break;
    case 0x23:
        BaseActionStatus::actionTypeDragoram(target);
        break;
    case 0x24:
        BaseActionStatus::actionTypeConfusion(target);
        break;
    case 0x25:
        result = BaseActionStatus::actionTypePath1(actor, target);
        break;
    case 0x26:
        result = BaseActionStatus::actionTypePoison(target);
        break;
    case 0x27:
        result = BaseActionStatus::actionTypePoison(target);
        break;
    case 0x28:
        BaseActionStatus::actionTypeCloseDoor(target);
        break;
    case 0x29:
        BaseActionStatus::actionTypeMahokite(target);
        break;
    case 0x2a:
        BaseActionStatus::actionTypeDefence(actor, target);
        break;
    case 0x2b:
        BaseActionStatus::actionTypeFizzleZone(target);
        break;
    case 0x30:
        result = BaseActionStatus::actionTypeToherosu(target);
        break;
    case 0x31:
        result = BaseActionStatus::actionTypeSinobiasi(target);
        break;
    case 0x34:
        result = BaseActionStatus::actionTypeMsgOnly(actor);
        break;
    case 0x35:
        result = BaseActionStatus::actionTypeMsgSuccess();
        break;
    case 0x36:
        result = BaseActionStatus::actionTypeMsgFailed();
        break;
    case 0x2d:
        BaseActionStatus::actionTypeOdorifuji(target);
        break;
    case 0x2c:
        BaseActionStatus::actionTypeMikawashiKyaku(target);
        break;
    case 0x2e:
        BaseActionStatus::actionTypeSpiritSong(actor);
        break;
    case 0x2f:
        BaseActionStatus::actionTypeShove(target);
        break;
    default:
        result = BaseActionStatus::actionTypeNone(actor, target);
        break;
    }
    if (actionIndex >= 0xe7 && actionIndex <= 0xf6 && actionIndex != 0xf3 && actionIndex != 0xf4 && actionIndex != 0xf5 && result) {
        callCount = useActionParam->targetCount_;
        for (callIndex = 0; callIndex < callCount; callIndex++) {
            useActionParam->setTargetCharacterStatus(callIndex, getCallMonsterStatus(callIndex));
            useActionParam->message_[callIndex].resultMessage_[0] = useActionParam->message_[0].getResultMessage(0);
        }
    }
    if (actionIndex == 0x1f3) {
        itemCount = actor->haveStatusInfo_.haveItem_.getCount();
        for (itemIndex = 0, haveStatusInfo = &actor->haveStatusInfo_; itemIndex < itemCount; itemIndex++) {
            if (useActionParam->preActionIndex_ == 0x1f0 && actor->haveStatusInfo_.haveItem_.isEquipment(itemIndex) && actor->haveStatusInfo_.haveItem_.getItem(itemIndex) == 0xc0) {
                haveStatusInfo->execThrow(itemIndex);
            }
            if (useActionParam->preActionIndex_ == 0x1f1 && actor->haveStatusInfo_.haveItem_.isEquipment(itemIndex) && actor->haveStatusInfo_.haveItem_.getItem(itemIndex) == 0xc1) {
                haveStatusInfo->execThrow(itemIndex);
            }
        }
    }
    if (((ActionParam::getRecord(actionIndex)->byte_4E & 0x38) >> 3) == 3) {
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4B & 0x10) >> 4)) {
            target->haveStatusInfo_.setMagicAttackFlag(true);
        }
        if ((char)(ActionParam::getRecord(actionIndex)->byte_4C & 1)) {
            target->haveStatusInfo_.setDanceAttackFlag(true);
        }
    }
    return result;
}

THUMB int status::ActionExecRefrection::checkActionEffect(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    int result = 1;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    switch (ActionParam::getRecord(actionIndex)->typeID) {
    case 0:
        result = BaseActionStatus::actionTypeNoneUsually(actionIndex);
        break;
    case 0x34:
        result = BaseActionStatus::actionTypeMsgOnly(actor);
        break;
    case 0x35:
        result = BaseActionStatus::actionTypeMsgSuccess();
        break;
    case 0x36:
        result = BaseActionStatus::actionTypeMsgFailed();
        break;
    }
    return result;
}
