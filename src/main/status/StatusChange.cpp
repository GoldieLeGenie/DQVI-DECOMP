#include "main/status/StatusChange.hpp"
#include "main/status/PlayerData.hpp"
#pragma always_inline off
#pragma inline_max_size(8)

inline int status::StatusChangeOne::getActionIndex()
{
    return actionIndex_;
}

inline void status::StatusChangeOne::setTurn(unsigned char turn)
{
    turn_ = turn;
}

inline void status::StatusChangeOne::setEndRound()
{
    astron_ = 1;
}

inline void status::StatusChangeOne::setCount(int count)
{
    count_ = count;
}

inline int status::StatusChangeOne::getCount()
{
    return count_;
}

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned char dq6::level::ActionParam::getTypeID()
{
    return typeID;
}

using namespace dq6::level;

status::StatusChangeOne status::StatusChange::statusFizzleZone_;
status::StatusChangeOne status::StatusChange::statusCloseDoor_;
status::StatusChangeOne status::StatusChange::statusToherosu_;
status::StatusChangeOne status::StatusChange::statusSinobiasi_;
status::StatusChangeOne status::StatusChange::statusTimeStop_;

inline status::PlayerData& status::PlayerDataAll::getPlayerData(int index)
{
    return playerData_[index];
}

THUMB status::StatusChange::StatusChange()
{
}

THUMB status::StatusChange::~StatusChange()
{
}

THUMB status::StatusChangeOne& status::StatusChange::getStatusChangeOne(int rel)
{
    if (rel == ActionParam::ACTIONTYPE_FIZZLEZONE) {
        return statusFizzleZone_;
    }
    if (rel == ActionParam::ACTIONTYPE_CLOSEDOOR) {
        return statusCloseDoor_;
    }
    if (rel == ActionParam::ACTIONTYPE_TOHEROSU) {
        return statusToherosu_;
    }
    if (rel == ActionParam::ACTIONTYPE_SINOBIASI) {
        return statusSinobiasi_;
    }
    return status_[rel];
}

THUMB void status::StatusChange::restore(int index)
{
    clear();
    PlayerData& playerData = PlayerDataAll::getPlayerData(index);
    if (playerData.isSleep()) {
        setup(ActionParam::ACTIONTYPE_WALK_SLEEP, false);
    }
    if (playerData.isPoison()) {
        setup(ActionParam::ACTIONTYPE_DOKU, false);
    }
    if (playerData.isVenom()) {
        setup(ActionParam::ACTIONTYPE_MOUDOKU, false);
    }
}

THUMB void status::StatusChange::store(int index)
{
    PlayerData& playerData = PlayerDataAll::getPlayerData(index);
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_WALK_SLEEP).isEnable()) {
        playerData.setSleep(true);
    } else {
        playerData.setSleep(false);
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DOKU).isEnable()) {
        playerData.setPoison(true);
    } else {
        playerData.setPoison(false);
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_MOUDOKU).isEnable()) {
        playerData.setVenom(true);
    } else {
        playerData.setVenom(false);
    }
}

THUMB bool status::StatusChange::setup(int actionIndex, bool flag)
{
    setupAction_ = true;
    againAction_ = false;
    againType_ = ActionParam::ACTIONTYPE_NONE;
    ActionParam::ACTIONTYPE type = (ActionParam::ACTIONTYPE)ActionParam::getRecord(actionIndex)->getTypeID();
    if (getStatusChangeOne(type).isEnable()) {
        if (actionIndex == getStatusChangeOne(type).getActionIndex()) {
            againAction_ = true;
        }
        againType_ = type;
    }
    if (!isValidBefore(type, actionIndex)) {
        return false;
    }
    getStatusChangeOne(type).setup(type, actionIndex, flag);
    if (type == ActionParam::ACTIONTYPE_PATH_1) {
        getStatusChangeOne(type).setTurn(1);
        if (actionIndex == 0x18B) {
            getStatusChangeOne(type).setTurn(2);
        }
    }
    if (type == ActionParam::ACTIONTYPE_TAMEKEI) {
        getStatusChangeOne(type).setTurn(2);
    }
    if (type == ActionParam::ACTIONTYPE_ASTORON || type == ActionParam::ACTIONTYPE_ASTORON2) {
        getStatusChangeOne(type).setEndRound();
    }
    checkValidAfter(type);
    return true;
}

THUMB bool status::StatusChange::setup(ActionParam::ACTIONTYPE type, int actionIndex, bool flag)
{
    if (!isValidBefore(type, actionIndex)) {
        return false;
    }
    getStatusChangeOne(type).setup(type, actionIndex, flag);
    if (type == ActionParam::ACTIONTYPE_PATH_1) {
        getStatusChangeOne(type).setTurn(1);
        if (actionIndex == 0x18B) {
            getStatusChangeOne(type).setTurn(2);
        }
    }
    if (type == ActionParam::ACTIONTYPE_TAMEKEI) {
        getStatusChangeOne(type).setTurn(2);
    }
    if (type == ActionParam::ACTIONTYPE_ASTORON || type == ActionParam::ACTIONTYPE_ASTORON2) {
        getStatusChangeOne(type).setEndRound();
    }
    checkValidAfter(type);
    return true;
}

THUMB void status::StatusChange::cleanup(ActionParam::ACTIONTYPE rel)
{
    getStatusChangeOne(rel).cleanup();
}

THUMB void status::StatusChange::setup(ActionParam::ACTIONTYPE re, bool flag)
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_CLOSEDOOR).isEnable()) {
        if (re == ActionParam::ACTIONTYPE_NEMURI) {
            getStatusChangeOne(ActionParam::ACTIONTYPE_CLOSEDOOR).clear();
        }
        if (re == ActionParam::ACTIONTYPE_MAHI) {
            getStatusChangeOne(ActionParam::ACTIONTYPE_CLOSEDOOR).clear();
        }
        if (re == ActionParam::ACTIONTYPE_PATH_1) {
            getStatusChangeOne(ActionParam::ACTIONTYPE_CLOSEDOOR).clear();
        }
        if (re == ActionParam::ACTIONTYPE_KONRAN) {
            getStatusChangeOne(ActionParam::ACTIONTYPE_CLOSEDOOR).clear();
        }
    }
    if (isValidBefore(re, 0)) {
        getStatusChangeOne(re).setup(re, 0, flag);
        checkValidAfter(re);
    }
}

THUMB void status::StatusChange::clear()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        if (i != ActionParam::ACTIONTYPE_SINOBIASI && i != ActionParam::ACTIONTYPE_TOHEROSU &&
            i != ActionParam::ACTIONTYPE_CLOSEDOOR && i != ActionParam::ACTIONTYPE_FIZZLEZONE &&
            i != ActionParam::ACTIONTYPE_ASTORON && i != ActionParam::ACTIONTYPE_ASTORON2) {
            getStatusChangeOne(i).clear();
        }
    }
}

THUMB bool status::StatusChange::isValidBefore(int damageType, int actionIndex)
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_MAHI).isEnable()) {
        if (actionIndex == 0x1A4) {
            return true;
        }
        if (!StatusChangeOne::isValidOnSpazz(damageType)) {
            return false;
        }
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_NEMURI).isEnable() && !StatusChangeOne::isValidOnSleep(damageType)) {
        return false;
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_PATH_1).isEnable() && !StatusChangeOne::isValidOnPath1(damageType) &&
        actionIndex == getStatusChangeOne(damageType).getActionIndex()) {
        return false;
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_MOUDOKU).isEnable() && !StatusChangeOne::isValidOnVenom(damageType)) {
        return false;
    }
    return true;
}

THUMB void status::StatusChange::checkValidAfter(int damageType)
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_NEMURI).isEnable() && !StatusChangeOne::isAfterOnSleep(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_NEMURI).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_PATH_1).isEnable() && !StatusChangeOne::isAfterOnPath1(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_PATH_1).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_KONRAN).isEnable() && !StatusChangeOne::isAfterOnConfuze(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_KONRAN).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_TAMEKEI).isEnable() && !StatusChangeOne::isAfterOnPowerSave(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_TAMEKEI).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_SPIRIT_SONG).isEnable() && !StatusChangeOne::isAfterOnSpiritSong(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_SPIRIT_SONG).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable() && !StatusChangeOne::isAfterOnReserved(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).clear();
    }
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DOKU).isEnable() && !StatusChangeOne::isAfterOnPoison(damageType)) {
        getStatusChangeOne(ActionParam::ACTIONTYPE_DOKU).clear();
    }
}

THUMB int status::StatusChange::isEnable(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).isEnable();
}

THUMB void status::StatusChange::setTurn(ActionParam::ACTIONTYPE status, unsigned char turn)
{
    getStatusChangeOne(status).setTurn(turn);
}

THUMB void status::StatusChange::setCount(ActionParam::ACTIONTYPE status, unsigned char count)
{
    getStatusChangeOne(status).setCount(count);
}

THUMB void status::StatusChange::execStartOfTurn()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        getStatusChangeOne(i).execStartOfTurn();
        if (getStatusChangeOne(i).isCancel()) {
            getStatusChangeOne(i).setEnable(false);
            getStatusChangeOne(i).setRelease(true);
        }
    }
}

THUMB void status::StatusChange::execEndOfTurn()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        getStatusChangeOne(i).execEndOfTurn();
        if (getStatusChangeOne(i).isCancel()) {
            getStatusChangeOne(i).setEnable(false);
            getStatusChangeOne(i).setRelease(true);
        }
    }
}

THUMB void status::StatusChange::execEndOfRound()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        getStatusChangeOne(i).execEndOfRound();
        if (getStatusChangeOne(i).isCancel()) {
            getStatusChangeOne(i).setEnable(false);
            getStatusChangeOne(i).setRelease(true);
        }
    }
}

THUMB void status::StatusChange::execEndOfBattle()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        if (i != ActionParam::ACTIONTYPE_DOKU && i != ActionParam::ACTIONTYPE_MOUDOKU &&
            i != ActionParam::ACTIONTYPE_SINOBIASI && i != ActionParam::ACTIONTYPE_TOHEROSU) {
            getStatusChangeOne(i).clear();
        }
    }
    statusFizzleZone_.clear();
    statusCloseDoor_.clear();
}

THUMB void status::StatusChange::execWalk()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        getStatusChangeOne(i).execWalk();
        if (getStatusChangeOne(i).isCancel()) {
            getStatusChangeOne(i).setEnable(false);
            getStatusChangeOne(i).setRelease(true);
        }
    }
}

THUMB void status::StatusChange::execFloorChange()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        getStatusChangeOne(i).execFloorChange();
    }
}

THUMB ActionParam::ACTIONTYPE status::StatusChange::isRelease()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        if (getStatusChangeOne(i).isRelease()) {
            return (ActionParam::ACTIONTYPE)i;
        }
    }
    return ActionParam::ACTIONTYPE_NONE;
}

THUMB bool status::StatusChange::isRelease(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).isRelease() != false;
}

THUMB void status::StatusChange::release(ActionParam::ACTIONTYPE rel)
{
    getStatusChangeOne(rel).clear();
}

THUMB int status::StatusChange::getActionIndex(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getActionIndex();
}

THUMB int status::StatusChange::getExecMessage(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getExecMessage();
}

THUMB int status::StatusChange::getExecMessage2(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getExecMessage2();
}

THUMB int status::StatusChange::getResultMessage(ActionParam::ACTIONTYPE rel, CharacterType type)
{
    if (getStatusChangeOne(rel).isEnable()) {
        if (type == PLAYER) {
            return getStatusChangeOne(rel).getResultPlayerMessage();
        }
        if (type == MONSTER) {
            return getStatusChangeOne(rel).getResultMonsterMessage();
        }
    }
    return 0;
}

THUMB int status::StatusChange::getResultMessage2(ActionParam::ACTIONTYPE rel, CharacterType type)
{
    if (type == PLAYER) {
        return getStatusChangeOne(rel).getResultPlayerMessage();
    }
    if (type == MONSTER) {
        return getStatusChangeOne(rel).getResultMonsterMessage();
    }
    return 0;
}

THUMB int status::StatusChange::getAgainEnableMessage(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getAgainEnableMessage();
}

THUMB int status::StatusChange::getAgainDisableMessage(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getAgainDisableMessage();
}

THUMB int status::StatusChange::getReleaseMessage()
{
    for (int i = 0; i < ActionParam::ACTIONTYPE_MAX; i++) {
        if (getStatusChangeOne(i).isRelease()) {
            getStatusChangeOne(i).setRelease(false);
            return getStatusChangeOne(i).getReleaseMessage();
        }
    }
    return 0;
}

THUMB int status::StatusChange::getReleaseMessage(ActionParam::ACTIONTYPE rel)
{
    return getStatusChangeOne(rel).getReleaseMessage();
}

THUMB bool status::StatusChange::isDefenceEnable()
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable()) {
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x47) {
            return true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x48) {
            return true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4C) {
            return true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4E) {
            return true;
        }
    }
    return false;
}

THUMB bool status::StatusChange::isStrengthDefenceEnable()
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable() && getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4C) {
        return true;
    }
    return false;
}

THUMB bool status::StatusChange::isStrawAll()
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable() && getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4E) {
        return true;
    }
    return false;
}

THUMB bool status::StatusChange::isUkenagashi()
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable() && getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x53) {
        return true;
    }
    return false;
}

THUMB bool status::StatusChange::isSutemi()
{
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isEnable() && getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x82) {
        return true;
    }
    return false;
}

THUMB bool status::StatusChange::isDefenceRelease()
{
    bool flag = false;
    if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).isRelease()) {
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x47) {
            flag = true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x48) {
            flag = true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4C) {
            flag = true;
        }
        if (getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).getActionIndex() == 0x4E) {
            flag = true;
        }
        if (flag) {
            getStatusChangeOne(ActionParam::ACTIONTYPE_DEFENCE).cleanup();
        }
    }
    return flag;
}

THUMB void status::StatusChange::setupCloseDoor()
{
    if (!statusCloseDoor_.isEnable()) {
        statusCloseDoor_.setup(ActionParam::ACTIONTYPE_CLOSEDOOR, true, true);
    }
    statusCloseDoor_.count_++;
}

THUMB void status::StatusChange::cleanupCloseDoor()
{
    unsigned char count = statusCloseDoor_.count_;
    if (count != 0) {
        statusCloseDoor_.count_ = count - 1;
        if (count == 1) {
            statusCloseDoor_.cleanup();
        }
    }
}

THUMB void status::StatusChange::setToherosInfo(unsigned short info)
{
    if (info) {
        statusToherosu_.setup(ActionParam::ACTIONTYPE_TOHEROSU, info >> 7, true);
        statusToherosu_.setCount(info & 0x7f);
    }
}

THUMB unsigned short status::StatusChange::getToherosInfo()
{
    if (statusToherosu_.isEnable()) {
        int count = statusToherosu_.getCount();
        return (statusToherosu_.getActionIndex() << 7) + count;
    }
    return 0;
}

THUMB void status::StatusChange::setSinobiasiInfo(unsigned short info)
{
    if (info) {
        statusSinobiasi_.setup(ActionParam::ACTIONTYPE_SINOBIASI, info >> 7, true);
        statusSinobiasi_.setCount(info & 0x7f);
    }
}

THUMB unsigned short status::StatusChange::getSinobiasiInfo()
{
    if (statusSinobiasi_.isEnable()) {
        return (statusSinobiasi_.getActionIndex() << 7) + statusSinobiasi_.getCount();
    }
    return 0;
}

THUMB void status::StatusChange::StaticClear()
{
    statusCloseDoor_.clear();
}

THUMB void status::StatusChange::printAll()
{
}
