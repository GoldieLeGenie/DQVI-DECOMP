#include "main/status/PlayerStatus.hpp"
#include "main/status/StageAttribute.hpp"

inline int status::StageAttribute::isToramana()
{
    return toramana_;
}

#pragma thumb on
inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline int status::HaveStatus::getCommand() const
{
    return command_;
}

inline int status::HaveStatusInfo::getCommandType() const
{
    return haveStatus_.getCommand();
}

THUMB status::PlayerStatus::PlayerStatus()
{
    clearWalkDamage(true);
}

THUMB status::PlayerStatus::~PlayerStatus()
{
}

THUMB void status::PlayerStatus::setup(int index)
{
    CharacterStatus::setup(PLAYER, 0, index);
    characterType_ = PLAYER;
}

THUMB void status::PlayerStatus::cleanup()
{
    haveStatusInfo_.cleanup();
}

THUMB void status::PlayerStatus::levelup(int level)
{
    if (haveStatusInfo_.haveStatus_.isPlayer()) {
        haveStatusInfo_.levelup(level);
    }
}


#pragma always_inline off

THUMB void status::PlayerStatus::setBestCondition()
{
    haveStatusInfo_.revival();
}

THUMB bool status::PlayerStatus::isEnableRecoveryRoundEnd()
{
    if (haveStatusInfo_.haveEquipment_.isEquipment(0x67)) {
        return true;
    }
    if (haveStatusInfo_.haveJob_.job_ == JOB_HERO && haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE) >= 4) {
        return true;
    }
    return false;
}

THUMB void status::PlayerStatus::recoveryRoundEnd()
{
    short hp = 0;
    if (haveStatusInfo_.haveEquipment_.isEquipment(0x67)) {
        hp = 30;
    }
    if (haveStatusInfo_.haveJob_.job_ == JOB_HERO) {
        switch (haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
        case 4:
            hp += 30;
            break;
        case 5:
            hp += 40;
            break;
        case 6:
            hp += 50;
            break;
        case 7:
            hp += 60;
            break;
        case 8:
            hp += 80;
            break;
        }
    }
    haveStatusInfo_.addHp(hp);
}

THUMB bool status::PlayerStatus::walkDamage(StageDamage damage)
{
    bool ret = false;
    if (haveStatusInfo_.isDeath()) {
        return ret;
    }
    switch (damage) {
    case Barrier:
        if (!StageAttribute::isToramana()) {
            setWalkDamage(1);
            ret = true;
        }
        break;
    case Poison:
        if (!StageAttribute::isToramana()) {
            setWalkDamage(1);
            ret = true;
        }
        break;
    case Yogan:
        if (!StageAttribute::isToramana()) {
            setWalkDamage(1);
            ret = true;
        }
        break;
    case Puddle:
        if (!StageAttribute::isToramana()) {
            setWalkDamage(1);
            ret = true;
        }
        break;
    case StageDamageNone:
        break;
    }
    return ret;
}

THUMB bool status::PlayerStatus::walkNormal()
{
    bool ret = false;
    walkCount_++;
    if (walkCount_ < WALK_COUNT) {
        return ret;
    }
    walkCount_ = 0;
    if (haveStatusInfo_.isDeath()) {
        return ret;
    }
    if (g_StageAttribute.isEncount()) {
        if (setWalkEffectPoison()) {
            ret = true;
        }
        if (setWalkEffectVenom()) {
            ret = true;
        }
    }
    setWalkEffectSleep();
    setWalkEffectLuckHat();
    setWalkEffectOrgoMail();
    return ret;
}

THUMB void status::PlayerStatus::walkEnvioronment()
{
    if (walkCount_ == 0 && g_StageAttribute.isEncount()) {
        haveStatusInfo_.statusChange_.execWalk();
    }
}

THUMB bool status::PlayerStatus::setWalkEffectPoison()
{
    bool ret = false;
    if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU)) {
        if (walkCountPoison_ % 8 == 7) {
            setWalkDamage(1);
            ret = true;
        }
        walkCountPoison_++;
    }
    return ret;
}

THUMB bool status::PlayerStatus::setWalkEffectVenom()
{
    bool ret = false;
    if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
        if (walkCountVenom_ % 8 == 7) {
            int damage = haveStatusInfo_.haveStatus_.getHpMax() / 16;
            if (damage == 0) {
                damage = 1;
            }
            setWalkDamage(damage);
            ret = true;
        }
        walkCountVenom_++;
    }
    return ret;
}

THUMB void status::PlayerStatus::setWalkEffectSleep()
{
    if (HaveStatusInfo::apathy_ == 0) {
        if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_WALK_SLEEP)) {
            haveStatusInfo_.addHp(1);
            haveStatusInfo_.addMp(1);
            walkCountSleep_++;
        } else {
            walkCountSleep_ = 0;
        }
    }
}

THUMB void status::PlayerStatus::setWalkEffectLuckHat()
{
    if (haveStatusInfo_.haveEquipment_.isEquipment(0xaf)) {
        if (walkCountLuckHat_ % 8 == 7) {
            haveStatusInfo_.addMp(1);
        }
        walkCountLuckHat_++;
    } else {
        walkCountLuckHat_ = 0;
    }
}

THUMB void status::PlayerStatus::setWalkEffectOrgoMail()
{
    if (HaveStatusInfo::apathy_ == 0) {
        if (haveStatusInfo_.haveEquipment_.isEquipment(0x66) || haveStatusInfo_.haveEquipment_.isEquipment(0x8a)) {
            if (walkCountOrgoMail_ % 8 == 7) {
                haveStatusInfo_.addHp(1);
            }
            walkCountOrgoMail_++;
        } else {
            walkCountOrgoMail_ = 0;
        }
    }
}

THUMB void status::PlayerStatus::clearWalkDamage(bool flag)
{
    walkCount_ = 0;
    walkCountBarrier_ = 0;
    if (flag) {
        walkCountPoison_ = 0;
        walkCountVenom_ = 0;
        walkCountSleep_ = 0;
        walkCountLuckHat_ = 0;
        walkCountOrgoMail_ = 0;
    }
}

THUMB void status::PlayerStatus::setWalkDamage(int dmg)
{
    int hp = haveStatusInfo_.getHp();
    if (hp - dmg >= 1) {
        haveStatusInfo_.addHp(-dmg);
    } else {
        haveStatusInfo_.addHp(-(hp - 1));
    }
}

THUMB void status::PlayerStatus::execStartOfRound()
{
    if (haveStatusInfo_.getCommandType() != COMMAND_MEIREISASERO) {
        setSelectCommand(AISelect, 0);
    }
}

THUMB void status::PlayerStatus::execOfRound()
{
    haveStatusInfo_.statusChange_.execStartOfTurn();
    haveStatusInfo_.statusChange_.execEndOfTurn();
    if (haveStatusInfo_.statusChange_.isRelease(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        changeMonsterReverse();
    }
    if (haveStatusInfo_.statusChange_.isRelease()) {
        haveStatusInfo_.statusChange_.getReleaseMessage();
    }
    haveStatusInfo_.statusChange_.execEndOfRound();
}

THUMB void status::PlayerStatus::execFloorChange()
{
    clearWalkDamage(false);
    haveStatusInfo_.statusChange_.execFloorChange();
}

THUMB void status::PlayerStatus::print()
{
}

THUMB void status::PlayerStatus::printAction()
{
}
