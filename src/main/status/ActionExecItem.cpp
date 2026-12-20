#include "main/status/ActionExecItem.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/ItemData.hpp"

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index)
{
    return (ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB bool status::ActionExecItem::checkItemForceE(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (useActionParam->targetCharacterStatus_[useActionParam->currentTarget_] == NULL) {
        return true;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_4A & 4) >> 2)) {
        return true;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x3b)) {
        useActionParam->actionDefenceValue_ = 1000;
        if (!actor->haveStatusInfo_.isImmediateDeathItem()) {
            useActionParam->setPlayerEffectValue(1);
            useActionParam->setMonsterEffectValue(1);
            useActionParam->effectValue_ = 1;
        }
    }
    return true;
}

THUMB int status::ActionExecItem::getActionIndexAddAction(int actionIndex, CharacterStatus* actor)
{
    bool flag = false;
    int itemIndex = 0;
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x13)) {
        itemIndex = 0x13;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x17)) {
        itemIndex = 0x17;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x47)) {
        itemIndex = 0x47;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x2d)) {
        itemIndex = 0x2d;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x2e)) {
        itemIndex = 0x2e;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x40)) {
        itemIndex = 0x40;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x41)) {
        itemIndex = 0x41;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x42)) {
        itemIndex = 0x42;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            flag = true;
        }
    }
    if (!flag) {
        return 0;
    }
    return dq6::level::ItemData::getRecord(itemIndex)->addAction;
}

THUMB bool status::ActionExecItem::isYamabikoHatEnable(int actionIndex, CharacterStatus* actor)
{
    if (!actor->haveStatusInfo_.haveEquipment_.isEquipment(0xb4)) {
        return false;
    }
    if (ActionParam::getRecord(actionIndex)->type != 1) {
        return false;
    }
    if (actionIndex == 0x3d) {
        return false;
    }
    if (actionIndex == 0x17) {
        return false;
    }
    if (actionIndex == 0x3a) {
        return false;
    }
    if (actionIndex == 0x2b) {
        return false;
    }
    if (actionIndex == 0x2a) {
        return false;
    }
    if (actionIndex == 0x29) {
        return false;
    }
    if (actionIndex == 0x12) {
        return false;
    }
    return true;
}
