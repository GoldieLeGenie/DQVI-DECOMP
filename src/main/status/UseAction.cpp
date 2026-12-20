#pragma ipa file
#include "main/status/UseAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/dss/RandomGenerator.hpp"

inline unsigned long dq6::level::ActionParam::getMenuMes()
{
    return menuMes;
}

inline unsigned short dq6::level::ActionParam::getMonsterMin()
{
    return MonsterMin;
}

inline unsigned short dq6::level::ActionParam::getMonsterMax()
{
    return MonsterMax;
}

inline unsigned short dq6::level::ActionParam::getPlayerMin()
{
    return PlayerMin;
}

inline unsigned short dq6::level::ActionParam::getPlayerMax()
{
    return PlayerMax;
}

inline unsigned char dq6::level::ActionParam::getType()
{
    return type;
}

inline unsigned char dq6::level::ActionParam::getMagictype2()
{
    return magictype2;
}

inline unsigned char dq6::level::ActionParam::getUseMP()
{
    return useMP;
}

inline char dq6::level::ActionParam::getFubaha()
{
    return (byte_48 & 0x4) >> 2;
}

inline char dq6::level::ActionParam::getManusa()
{
    return (byte_48 & 0x8) >> 3;
}

inline char dq6::level::ActionParam::getTikaratame()
{
    return (byte_48 & 0x40) >> 6;
}

inline char dq6::level::ActionParam::getBaikiru()
{
    return (byte_48 & 0x80) >> 7;
}

inline char dq6::level::ActionParam::getKaisin()
{
    return byte_49 & 0x1;
}

inline char dq6::level::ActionParam::getSyuutyuu()
{
    return (byte_49 & 0x2) >> 1;
}

inline char dq6::level::ActionParam::getAstron()
{
    return (byte_49 & 0x4) >> 2;
}

inline char dq6::level::ActionParam::getMahokanta()
{
    return (byte_49 & 0x8) >> 3;
}

inline char dq6::level::ActionParam::getKaijo()
{
    return (byte_49 & 0x20) >> 5;
}

inline char dq6::level::ActionParam::getTokusyu()
{
    return (byte_49 & 0x40) >> 6;
}

inline char dq6::level::ActionParam::getMissA()
{
    return (byte_49 & 0x80) >> 7;
}

inline char dq6::level::ActionParam::getMuchi()
{
    return byte_4A & 0x1;
}

inline char dq6::level::ActionParam::getDMC()
{
    return (byte_4A & 0x2) >> 1;
}

inline char dq6::level::ActionParam::getSaseru()
{
    return (byte_4A & 0x8) >> 3;
}

inline char dq6::level::ActionParam::getFukusuu()
{
    return (byte_4A & 0x10) >> 4;
}

inline int dq6::level::ActionParam::getSeisi()
{
    return (byte_4B & 0x2) >> 1;
}

inline char dq6::level::ActionParam::getMahotoon()
{
    return (byte_4B & 0x10) >> 4;
}

inline char dq6::level::ActionParam::getBattleID()
{
    return (byte_4B & 0x20) >> 5;
}

inline char dq6::level::ActionParam::getNormalID()
{
    return (byte_4B & 0x80) >> 7;
}

inline int dq6::level::ActionParam::getDefencetype()
{
    return byte_4E & 0x7;
}

inline int dq6::level::ActionParam::getDirect()
{
    return (byte_4E & 0x38) >> 3;
}

inline int dq6::level::ActionParam::getRange()
{
    return byte_4F & 0x7;
}

inline char dq6::level::ActionParam::getAI()
{
    return (byte_4F & 0x38) >> 3;
}

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

dq6::level::ActionParam* actionParam2_;
int status::UseAction::effectValueMax_;

static inline void getRecord(int index)
{
    actionParam2_ = dq6::level::ActionParam::getRecord(index);
}

THUMB void status::UseAction::initialize()
{
}

// DQ VI: reads the type byte
THUMB dq6::level::ActionParam::DEFENCE status::UseAction::getActionDefenceKind(int actionIndex)
{
    getRecord(actionIndex);
    return (dq6::level::ActionParam::DEFENCE)actionParam2_->getType();
}

THUMB dq6::level::ActionParam::DEFENCE status::UseAction::getActionDefenceKind2(int actionIndex)
{
    getRecord(actionIndex);
    return (dq6::level::ActionParam::DEFENCE)actionParam2_->getMagictype2();
}

THUMB dq6::level::ActionParam::DEFENCETYPE status::UseAction::getActionDefenceType(int actionIndex)
{
    getRecord(actionIndex);
    return (dq6::level::ActionParam::DEFENCETYPE)actionParam2_->getDefencetype();
}

THUMB bool status::UseAction::isUsuallyUse(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getNormalID() == 1) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isBattleUse(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getBattleID() == 1) {
        return true;
    }
    return false;
}

THUMB int status::UseAction::getUseMp(int actionIndex)
{
    getRecord(actionIndex);
    return actionParam2_->getUseMP();
}

THUMB int status::UseAction::getMenuMessage(int actionIndex)
{
    getRecord(actionIndex);
    return actionParam2_->getMenuMes();
}

THUMB int status::UseAction::getWordDBIndex(int actionIndex)
{
    getRecord(actionIndex);
    return actionIndex;
}

THUMB status::UseAction::UseType status::UseAction::getUseType(int actionIndex)
{
    getRecord(actionIndex);
    switch (actionParam2_->getDirect()) {
    case dq6::level::ActionParam::DIRECT_NONE:
        return None;
    case dq6::level::ActionParam::DIRECT_ME:
        return Myself;
    case dq6::level::ActionParam::DIRECT_FRIEND:
        return Friend;
    case dq6::level::ActionParam::DIRECT_ENEMY:
        return Enemy;
    case dq6::level::ActionParam::DIRECT_BOTH:
        return Both;
    }
    return None;
}

THUMB status::UseAction::UseArea status::UseAction::getUseArea(int actionIndex)
{
    getRecord(actionIndex);
    switch (actionParam2_->getRange()) {
    case 0:
        return Zero;
    case 1:
        return One;
    case 2:
        return Group;
    case 3:
        return All;
    case 4:
        return Horse;
    case 5:
        return UsuallyHorse;
    case 6:
        return BattleHorse;
    }
    return One;
}

THUMB int status::UseAction::getEffectValueToPlayer(int actionIndex)
{
    getRecord(actionIndex);
    int min = actionParam2_->getPlayerMin();
    int max = actionParam2_->getPlayerMax();
    if (effectValueMax_) {
        return max;
    }
    return min + DssRand::rand(max - min + 1);
}

THUMB int status::UseAction::getEffectValueToMonster(int actionIndex)
{
    getRecord(actionIndex);
    int min = actionParam2_->getMonsterMin();
    int max = actionParam2_->getMonsterMax();
    if (effectValueMax_) {
        return max;
    }
    return min + DssRand::rand(max - min + 1);
}

THUMB int status::UseAction::getEffectValueForAvarage(int actionIndex)
{
    getRecord(actionIndex);
    int min = actionParam2_->getPlayerMin();
    int max = actionParam2_->getPlayerMax();
    return (min + max) / 2;
}

THUMB int status::UseAction::getEffectValueToPlayerMin(int actionIndex)
{
    getRecord(actionIndex);
    return actionParam2_->getPlayerMin();
}

THUMB bool status::UseAction::isFubaha(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getFubaha()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isManusa(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getManusa()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isPowerSave(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getTikaratame()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isBaikiruto(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getBaikiru()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isKaishin(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getKaisin()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isCrossFire(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getSyuutyuu()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isAstoron(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getAstron()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isMahokanta(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getMahokanta()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isReleaseConfusion(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getKaijo()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isErrorA(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getMissA()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isErrorB(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getMuchi()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isDamageC(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getDMC()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isForceE(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getSaseru()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isMultiF(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getFukusuu()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isMahoton(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getMahotoon()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isTargetDeadOrAlive(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getSeisi()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isSpecialSelectTarget(int actionIndex)
{
    getRecord(actionIndex);
    if (actionParam2_->getTokusyu()) {
        return true;
    }
    return false;
}

THUMB bool status::UseAction::isUse(int actionIndex, status::HaveStatusInfo& actorStatusInfo)
{
    if (getUseMp(actionIndex) == 0xFF) {
        if (actorStatusInfo.getMp() > 0) {
            return true;
        }
        return false;
    }
    if (actorStatusInfo.getJobUseMp(getUseMp(actionIndex)) <= actorStatusInfo.getMp()) {
        return true;
    }
    return false;
}

THUMB status::UseAction::AIType status::UseAction::getAIType(int actionIndex)
{
    getRecord(actionIndex);
    switch (actionParam2_->getAI()) {
    case 2:
        return Attack;
    case 3:
        return Defence;
    case 4:
        return Assist;
    case 1:
        return Recovery;
    case 0:
        return Invalid;
    }
    return Attack;
}

THUMB status::UseAction::ActionType status::UseAction::getActionType(int actionIndex)
{
    getRecord(actionIndex);
    switch (actionParam2_->getType()) {
    case dq6::level::ActionParam::KIND_BATTLE_MAGIC:
    case dq6::level::ActionParam::KIND_NORMAL_MAGIC:
        return ActionTypeMagic;
    case dq6::level::ActionParam::KIND_BATTLE_SKILL:
    case dq6::level::ActionParam::KIND_NORMAL_SKILL:
        return ActionTypeSkill;
    }
    return ActionTypeNone;
}
