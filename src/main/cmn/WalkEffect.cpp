#include "main/cmn/WalkEffect.hpp"
#include "main/btl/Encount.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StatusChange.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

inline int status::StatusChangeOne::getCount()
{
    return count_;
}

int cmn::WalkEffect::walkCount_;
int cmn::WalkEffect::effectFlag_;
int cmn::WalkEffect::topStride_;
int cmn::WalkEffect::partyStride_;

void cmn::WalkEffect::setup()
{
    clear();
}

void cmn::WalkEffect::clear()
{
    for (int i = 0; i < EFFECT_COUNT; i++) {
        effect_[i] = dq6::WALK_EFFECT_NONE;
    }
    for (int j = 0; j < MEMBER_EFFECT_COUNT; j++) {
        memberEffect_[j].type = dq6::WALK_EFFECT_NONE;
    }
    effectFlag_ = 0;
    seCounter_ = -1;
    watCounter_ = -1;
    nextWatSe_ = 0;
}

void cmn::WalkEffect::checkWalk(dss::Fix32Vector3& position, dss::Fix32Vector3& prevPosition)
{
    status::g_Party.setDisplayMode();
    count_ = status::g_Party.getCarriageOutCount();
    carriage_ = 0;
    if (status::g_Party.isCarriageEnter() && utl::PartUtility::isTownPart() == 1) {
        carriage_ = 1;
        count_ += 2;
    }
    if (position != prevPosition) {
        checkMapEffect();
        checkEncount();
        status::g_Party.setDisplayMode();
        checkPartyEffect();
    }
    setPartyEffect();
    setSePlay();
}

void cmn::WalkEffect::checkMapEffect()
{
    if (checkBarrier() == true) {
        memberEffect_[0].type = dq6::WALK_EFFECT_BARRIER;
        effectFlag_ = 1;
    } else if (checkPoison() == true) {
        memberEffect_[0].type = dq6::WALK_EFFECT_POISON;
        effectFlag_ = 1;
    } else if (checkYogan() == true) {
        memberEffect_[0].type = dq6::WALK_EFFECT_YOGAN;
        effectFlag_ = 1;
    } else if (checkPuddle() == true) {
        memberEffect_[0].type = dq6::WALK_EFFECT_PUDDLE;
        effectFlag_ = 1;
    } else if (checkHari() == true) {
        memberEffect_[0].type = dq6::WALK_EFFECT_HARI;
        effectFlag_ = 1;
    } else {
        memberEffect_[0].type = dq6::WALK_EFFECT_NONE;
        memberEffect_[0].frame = 0;
    }
}

inline bool cmn::WalkEffect::checkYogan()
{
    return false;
}

inline bool cmn::WalkEffect::checkPuddle()
{
    return false;
}

inline bool cmn::WalkEffect::checkHari()
{
    return false;
}

void cmn::WalkEffect::checkEncount()
{
    if (!status::g_StageAttribute.isEncount()) {
        return;
    }
    status::g_Party.getPlayerStatus(0).walkEnvioronment();
    if (status::StatusChange::statusToherosu_.isRelease()) {
        return;
    }
    if (status::StatusChange::statusSinobiasi_.isRelease()) {
        return;
    }
    if (status::PartyStatusUtility::isEquipGospelRing()) {
        return;
    }
    if (status::StatusChange::statusSinobiasi_.getCount() >= 0x7f) {
        return;
    }
    if (status::StatusChange::statusToherosu_.getCount() >= 0x7f) {
        return;
    }
    if (status::StatusChange::statusToherosu_.isEnable()) {
        if (!status::PartyStatusUtility::isEncountToherosEnable()) {
            btl::Encount::getSingleton()->execWalk();
        }
    } else if (status::StatusChange::statusSinobiasi_.isEnable()) {
        if (status::StatusChange::statusSinobiasi_.count_ % 4 != 0) {
            btl::Encount::getSingleton()->execWalk();
        }
    } else {
        btl::Encount::getSingleton()->execWalk();
    }
}

bool cmn::WalkEffect::checkWalkStride()
{
    bool ret = false;
    if (memberEffect_[0].frame % getEffectStride((dq6::WalkEffectType)memberEffect_[0].type) == 0) {
        ret = true;
    }
    effect_[0] = memberEffect_[0].type;
    if (memberEffect_[0].type != dq6::WALK_EFFECT_NONE) {
        memberEffect_[0].frame++;
    }
    for (int i = 1; i < count_; i++) {
        memberEffect_[i].frame++;
        memberEffect_[i].type = effect_[i * partyStride_ - 1];
        if ((effect_[i * partyStride_ - 1] != dq6::WALK_EFFECT_NONE && effect_[i * partyStride_] == dq6::WALK_EFFECT_NONE) ||
            (memberEffect_[i].type != dq6::WALK_EFFECT_NONE &&
             memberEffect_[i].frame >= getEffectStride((dq6::WalkEffectType)memberEffect_[i].type))) {
            memberEffect_[i].counter = 0;
            memberEffect_[i].frame = 0;
        }
    }
    int total = partyStride_ * count_;
    for (int j = 0; j < total; j++) {
        effect_[total - j] = effect_[total - j - 1];
    }
    walkCount_++;
    return ret;
}

void cmn::WalkEffect::checkPartyEffect()
{
    if (effectFlag_ == 1 && checkWalkStride() == true && memberEffect_[0].type != dq6::WALK_EFFECT_NONE) {
        memberEffect_[0].counter = 0;
        walkCount_ = 0;
    }
    for (int i = 0; i < count_; i++) {
        int index = i;
        if (carriage_ == 1) {
            if (i == 1 || i == 2) {
                continue;
            }
            if (i > 2) {
                index = i - 2;
            }
        }
        if (status::g_Party.getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerType_ ==
            status::HaveStatus::TYPE_NOBATTLENPC) {
            continue;
        }
        if (status::g_Party.getPlayerStatus(index).walkNormal() == true) {
            setPartyMemberColor(status::g_Party.getPlayerIndex(index), dq6::WALK_EFFECT_POISON);
            memberEffect_[i].counter = 0;
            effectFlag_ = 1;
        }
    }
}

void cmn::WalkEffect::setSePlay()
{
    if (seCounter_ != -1) {
        seCounter_++;
        if (seCounter_ >= 12) {
            seCounter_ = -1;
            if (nextSe_ == 1) {
                switch (nextSeType_) {
                case dq6::WALK_EFFECT_BARRIER:
                    SoundManager::playSe(0x13c, 0);
                    break;
                case dq6::WALK_EFFECT_POISON:
                    SoundManager::playSe(0x13b, 0);
                    break;
                case dq6::WALK_EFFECT_YOGAN:
                    SoundManager::playSe(0x13c, 0);
                    break;
                case dq6::WALK_EFFECT_HARI:
                    SoundManager::playSe(0x13c, 0);
                    break;
                case dq6::WALK_EFFECT_PUDDLE:
                    SoundManager::playSe2(0x7e, 0);
                    break;
                }
                nextSe_ = 0;
                seCounter_ = 0;
            }
        }
    }
    if (watCounter_ != -1) {
        watCounter_++;
        if (watCounter_ >= 12) {
            watCounter_ = -1;
            if (nextWatSe_ == 1) {
                SoundManager::playSe2(0x7e, 0);
                nextWatSe_ = 0;
                watCounter_ = 0;
            }
        }
    }
}

void cmn::WalkEffect::setPartyEffect()
{
    int type = dq6::WALK_EFFECT_NONE;
    if (effectFlag_ == 1) {
        for (int i = 0; i < count_; i++) {
            if (memberEffect_[i].type != dq6::WALK_EFFECT_NONE && memberEffect_[i].counter == 0) {
                if (memberEffect_[i].type == dq6::WALK_EFFECT_PUDDLE) {
                    type = memberEffect_[i].type;
                    setPuddleEffect(i);
                }
                int index = i;
                if (carriage_ == 1) {
                    if (i == 1 || i == 2) {
                        continue;
                    }
                    if (i > 2) {
                        index = i - 2;
                    }
                }
                if (!status::g_Party.getPlayerStatus(index).haveStatusInfo_.isDeath() == true &&
                    status::g_Party.getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerType_ !=
                        status::HaveStatus::TYPE_NOBATTLENPC) {
                    status::PlayerStatus& player = status::g_Party.getPlayerStatus(index);
                    if (player.walkDamage(getStageDamage((dq6::WalkEffectType)memberEffect_[i].type)) == true) {
                        type = memberEffect_[i].type;
                        int playerIndex = status::g_Party.getPlayerIndex(index);
                        setPartyMemberColor(playerIndex, (dq6::WalkEffectType)memberEffect_[i].type);
                    }
                }
            }
        }
    }
    for (int i = 0; i < count_; i++) {
        if (memberEffect_[i].counter >= 4) {
            int index = i;
            if (carriage_ == 1) {
                if (i == 1 || i == 2) {
                    continue;
                }
                if (i > 2) {
                    index = i - 2;
                }
            }
            if (status::g_Party.getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerType_ ==
                status::HaveStatus::TYPE_NOBATTLENPC) {
                continue;
            }
            setPartyMemberColor(status::g_Party.getPlayerIndex(index), dq6::WALK_EFFECT_NONE);
        }
        memberEffect_[i].counter++;
    }
    if (effectFlag_ == 1 && effect_[0] == dq6::WALK_EFFECT_NONE && type == dq6::WALK_EFFECT_NONE &&
        walkCount_ > partyStride_ * (count_ - 1)) {
        effectFlag_ = 0;
        for (int i = 0; i < count_; i++) {
            int index = i;
            if (carriage_ == 1) {
                if (i == 1 || i == 2) {
                    continue;
                }
                if (i > 2) {
                    index = i - 2;
                }
            }
            if (status::g_Party.getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerType_ ==
                status::HaveStatus::TYPE_NOBATTLENPC) {
                continue;
            }
            setPartyMemberColor(status::g_Party.getPlayerIndex(index), dq6::WALK_EFFECT_NONE);
        }
        for (int j = 0; j < EFFECT_COUNT; j++) {
            effect_[j] = dq6::WALK_EFFECT_NONE;
        }
        walkCount_ = 0;
    }
}

bool cmn::WalkEffect::isPlaySe()
{
    if (seCounter_ == -1) {
        seCounter_ = 0;
        return true;
    }
    return false;
}

void cmn::WalkEffect::setNextSe(int type)
{
    if (type == dq6::WALK_EFFECT_NONE) {
        return;
    }
    if (seCounter_ > 0) {
        nextSe_ = 1;
        nextSeType_ = type;
    }
}

inline void cmn::WalkEffect::setPuddleEffect(int index)
{
}

void cmn::WalkEffect::resetMemberColor()
{
    unsigned int mode = status::g_Party.getAccessMode();
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        setPartyMemberColor(status::g_Party.getPlayerIndex(i), dq6::WALK_EFFECT_NONE);
    }
    status::g_Party.setAccessMode(mode);
}

int cmn::WalkEffect::getEffectStride(dq6::WalkEffectType type)
{
    switch (type) {
    case dq6::WALK_EFFECT_BARRIER:
    case dq6::WALK_EFFECT_POISON:
    case dq6::WALK_EFFECT_YOGAN:
    case dq6::WALK_EFFECT_HARI:
        return topStride_;
    case dq6::WALK_EFFECT_PUDDLE:
        return 8;
    case dq6::WALK_EFFECT_NONE:
        return 0;
    }
    return topStride_;
}

StageDamage cmn::WalkEffect::getStageDamage(dq6::WalkEffectType type)
{
    switch (type) {
    case dq6::WALK_EFFECT_BARRIER:
        return Barrier;
    case dq6::WALK_EFFECT_POISON:
        return Poison;
    case dq6::WALK_EFFECT_YOGAN:
        return Yogan;
    case dq6::WALK_EFFECT_HARI:
        return Puddle;
    }
    return StageDamageNone;
}

cmn::MEMBER_EFFECT cmn::WalkEffect::memberEffect_[MEMBER_EFFECT_COUNT];
char cmn::WalkEffect::effect_[EFFECT_COUNT];
