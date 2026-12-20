#pragma ipa file
#include "main/status/BaseActionStatus.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/PlayerData.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/global/Global.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/util/PartUtility.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/btl/Encount.hpp"
#include "main/leveldata/ActionTypeList.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"

using dq6::level::ActionParam;

namespace dss {
    template <typename T> inline T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> inline T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> inline T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

// .bss: the layout comes from this definition order (#pragma ipa file pools them)
int status::BaseActionStatus::actionIndex_;
int status::BaseActionStatus::effectValue_;
int status::BaseActionStatus::playerEffectValue_;
int status::BaseActionStatus::monsterEffectValue_;
int status::BaseActionStatus::effectValueBasic_;
// DQ VI: the static initializer calls the constructor (weak copy at the end of the unit)
template <>
THUMB inline __declspec(noinline) dss::BitFlag<unsigned int>::BitFlag()
{
    flag_ = 0;
}

dss::BitFlag<unsigned int> status::BaseActionStatus::flag_;
int status::BaseActionStatus::work_;
int status::BaseActionStatus::eventBattle_;
int status::BaseActionStatus::execCallKingSlime_;
int status::BaseActionStatus::mahokantaMessFlag_;
int status::BaseActionStatus::confusionMessFlag_;
int status::BaseActionStatus::sleepMessFlag_;
int status::BaseActionStatus::spazzMessFlag_;
int status::BaseActionStatus::baikirutoMessFlag_;
int status::BaseActionStatus::manusaMessFlag_;
int status::BaseActionStatus::mahotoneMessFlag_;
int status::BaseActionStatus::path1MessFlag_;
int status::BaseActionStatus::parameterDisable_;
int status::BaseActionStatus::dragoramMessFlag_;
int status::BaseActionStatus::poisonMessFlag_;
int status::BaseActionStatus::meganteDamage_;

THUMB void status::BaseActionStatus::clear()
{
    work_ = 0;
}

THUMB void status::BaseActionStatus::setEffectValue(int effectValue, int playerEffectValue, int monsterEffectValue, int effectValue2)
{
    effectValue_ = effectValue;
    playerEffectValue_ = playerEffectValue;
    monsterEffectValue_ = monsterEffectValue;
    effectValueBasic_ = effectValue2;
}

THUMB __declspec(noinline) int status::BaseActionStatus::getEffectValue(CharacterStatus* target)
{
    if (target->characterType_ == PLAYER) {
        return playerEffectValue_;
    }
    if (target->characterType_ == MONSTER) {
        return monsterEffectValue_;
    }
    return 0;
}

THUMB bool status::BaseActionStatus::actionTypeDamage(CharacterStatus* actor, CharacterStatus* target)
{
    target->haveStatusInfo_.damagedCount_++;
    if (actionIndex_ == 0x82) {
        actor->haveStatusInfo_.statusChange_.setup(ActionParam::ACTIONTYPE_DEFENCE, 0x82, true);
    }
    if (actionIndex_ == 0x1ad) {
        int value = target->haveStatusInfo_.getHp() - 1;
        playerEffectValue_ = value;
        monsterEffectValue_ = value;
    }
    if (actionIndex_ == 0xe6) {
        actor->haveStatusInfo_.setKillMyself(true);
        if (target->characterType_ == MONSTER) {
            target->haveStatusInfo_.haveStatus_.setExp(0);
            target->haveStatusInfo_.haveStatus_.gold_ = 0;
        }
    }
    if (actionIndex_ == 0x17 || actionIndex_ == 0x1f0) {
        actor->haveStatusInfo_.setKillMyself(true);
        if (DssRand::rand(2) == 0) {
            target->haveStatusInfo_.addHp(-20000);
            target->haveStatusInfo_.setUseActionEffectValue(0, 0);
            meganteDamage_ = 0;
        } else {
            short hp = target->haveStatusInfo_.getHp();
            short damage = hp - (short)(hp * 5 / 100 - 1);
            damage = dss::clamp<int>(damage, 1, 999);
            target->haveStatusInfo_.addHp(-damage);
            target->haveStatusInfo_.setDamage(true);
            target->haveStatusInfo_.setUseActionEffectValue(damage, 0);
            target->haveStatusInfo_.setDamage(false);
            if (!target->haveStatusInfo_.isDeath()) {
                target->haveStatusInfo_.setAnimationDamage(true);
                meganteDamage_ = 1;
            } else {
                meganteDamage_ = 0;
                target->haveStatusInfo_.setUseActionEffectValue(0, 0);
            }
        }
        if (target->characterType_ == MONSTER) {
            target->haveStatusInfo_.setAnimationDamage(true);
        }
        return true;
    }
    int damage = getEffectValue(target);
    int value2 = effectValueBasic_;
    if (damage != 0) {
        if (actionIndex_ == 0x126 && target->haveBattleStatus_.metal_ != 0) {
            target->haveStatusInfo_.addHp(-1);
            target->haveStatusInfo_.setDamage(true);
            target->haveStatusInfo_.setUseActionEffectValue(1, 0);
            target->haveStatusInfo_.setDamage(false);
            target->haveStatusInfo_.setAnimationDamage(true);
            return true;
        }
        target->haveStatusInfo_.addHp(-damage);
        target->haveStatusInfo_.setDamage(true);
        target->haveStatusInfo_.setUseActionEffectValue(damage, value2);
        target->haveStatusInfo_.setDamage(false);
        target->haveStatusInfo_.setAnimationDamage(true);
        return true;
    }
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeRecovery(CharacterStatus* target)
{
    bool ret = false;
    if (target->haveStatusInfo_.getHp() < target->haveStatusInfo_.getHpMax()) {
        int value = getEffectValue(target);
        target->haveStatusInfo_.addHp(value);
        target->haveStatusInfo_.setUseActionEffectValue(value, ret);
        ret = true;
    } else {
        playerEffectValue_ = ret;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeInstantDeath(CharacterStatus* actor, CharacterStatus* target)
{
    if (target->haveStatusInfo_.isManusaFailed()) {
        return false;
    }
    getEffectValue(target);
    target->haveStatusInfo_.addHp(-20000);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    if (target->haveStatusInfo_.isDeath()) {
        target->haveStatusInfo_.setAnimationImmidiateDeath(true);
    }
    return true;
}

THUMB bool status::BaseActionStatus::actionTypeRebirth(CharacterStatus* actor, CharacterStatus* target)
{
    bool ret = false;
    int value = 20000;
    if (actionIndex_ == 0x58 && !actor->haveStatusInfo_.isMegazaruDanceSuccess()) {
        return ret;
    }
    if (actionIndex_ == 0x38 || actionIndex_ == 0xb1 || actionIndex_ == 0x11b) {
        if (DssRand::rand(2) != 0) {
            actor->haveStatusInfo_.setZaoraruFailed(true);
            return false;
        }
        if (target->haveStatusInfo_.isDeath()) {
            if (target->haveStatusInfo_.getHpMax() == 1) {
                value = 1;
            } else {
                value = target->haveStatusInfo_.getHpMax() / 2;
            }
        }
    } else if (actionIndex_ == 0x3a || actionIndex_ == 0x58 || actionIndex_ == 0x1f1) {
        if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.addHp(20000);
            target->haveStatusInfo_.setMegazaruRebirth(false);
            return true;
        }
        target->haveStatusInfo_.setMegazaruRebirth(true);
    }
    if (actionIndex_ == 0x1f6) {
        bool success = false;
        if (DssRand::rand(2) != 0) {
            success = true;
        }
        if (!target->haveStatusInfo_.isDeath()) {
            return false;
        }
        if (!success) {
            return false;
        }
        ret = true;
    }
    if (actionIndex_ == 0x1ab) {
        if (target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setMegazaruRebirth(true);
        } else {
            target->haveStatusInfo_.setMegazaruRebirth(false);
            ret = false;
        }
    }
    if (actionIndex_ == 0x1aa) {
        if (target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setMegazaruRebirth(true);
            flag_.set(1);
        } else {
            target->haveStatusInfo_.setMegazaruRebirth(false);
            flag_.set(2);
            target->haveStatusInfo_.addHp(20000);
            target->haveStatusInfo_.setUseActionEffectValue(20000, 0);
            ret = true;
        }
    }
    if (target->haveStatusInfo_.isDeath()) {
        target->haveStatusInfo_.addHp(value);
        target->haveStatusInfo_.setUseActionEffectValue(value, 0);
        target->haveStatusInfo_.statusChange_.clear();
        target->haveStatusInfo_.setStatusChangeRelease(true);
        ret = true;
        target->haveStatusInfo_.setRebirth(ret);
        if (target->characterType_ == MONSTER) {
            btl::BattleMonsterDraw2::addNoDrawParam_ = *(int*)((char*)target + 0x5b4);
            target->haveStatusInfo_.setAnimationRebirth(ret);
            target->haveStatusInfo_.setRebirthReserved(false);
        }
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddMP(CharacterStatus* actor, CharacterStatus* target)
{
    bool ret = false;
    if (actionIndex_ == 0x20d) {
        int value = getEffectValue(target);
        target->haveStatusInfo_.addMp(value);
        target->haveStatusInfo_.setUseActionEffectValue(value, ret);
        ret = true;
    } else if (target->haveStatusInfo_.getMp() < target->haveStatusInfo_.getMpMax()) {
        int value = getEffectValue(target);
        value = dss::clamp<int>(value, 0, target->haveStatusInfo_.getMpMax() - target->haveStatusInfo_.getMp());
        target->haveStatusInfo_.addMp(value);
        target->haveStatusInfo_.setUseActionEffectValue(value, 0);
        ret = true;
    }
    if (actionIndex_ == 0x1ac) {
        ret = true;
    }
    if (ret && (actionIndex_ == 0x12a || actionIndex_ == 0x150) && DssRand::rand(8) == 0) {
        actor->haveStatusInfo_.setPrayRingBreak(true);
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeSubMP(CharacterStatus* actor, CharacterStatus* target)
{
    bool ret = false;
    int value = getEffectValue(target);
    if (target->haveStatusInfo_.getMp() < value) {
        value = target->haveStatusInfo_.getMp();
    }
    if (value > 0) {
        target->haveStatusInfo_.addMp(-value);
        target->haveStatusInfo_.setUseActionEffectValue(value, 0);
        ret = true;
    }
    if (actionIndex_ == 0x1e || actionIndex_ == 0x5a) {
        actor->haveStatusInfo_.addMp(value);
        actor->haveStatusInfo_.setUseActionEffectValue(value, 0);
    }
    if (actionIndex_ == 0x1a5) {
        ret = true;
    }
    if (actionIndex_ == 0x1ac) {
        ret = true;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeStatusClear(CharacterStatus* target)
{
    bool ret = false;
    if (actionIndex_ == 0x125 || actionIndex_ == 0x157) {
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DOKU)) {
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_DOKU);
            ret = true;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU)) {
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_MOUDOKU);
            ret = true;
        }
        if (!ret) {
            return false;
        }
    }
    if (actionIndex_ == 0x3b || actionIndex_ == 0xb0) {
        if (!target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DOKU) &&
            !target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU)) {
            return false;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DOKU)) {
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_DOKU);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU)) {
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_MOUDOKU);
        }
    }
    if (actionIndex_ == 0x3c) {
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_MAHI);
        } else if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_NEMURI);
        } else {
            return false;
        }
    }
    if (actionIndex_ == 0x129) {
        if (!target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
            return false;
        }
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
            target->haveStatusInfo_.setStatusChangeRelease(true);
            target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_MAHI);
        }
    }
    if (actionIndex_ == 0x69) {
        statusChangeReleaseAll(target, true);
        target->haveStatusInfo_.setAllKaishin(false);
    }
    if (actionIndex_ == 0x136) {
        if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOSYASU)) {
            ((MonsterStatus*)target)->MonsterStatus::setMosyasRelease();
            target->haveStatusInfo_.setStatusChangeRelease(true);
        } else {
            return false;
        }
    }
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return true;
}

THUMB int status::BaseActionStatus::actionTypeCallFriend(CharacterStatus* target)
{
    int ret = 0;
    if (actionIndex_ == 0xe7) {
        int index = target->characterIndex_;
        int group = target->characterGroup_;
        initCallMonster();
        ret = callDifferentMonster(group, index);
    }
    if (actionIndex_ == 0xe8) {
        int index = target->characterIndex_;
        int group = target->characterGroup_;
        initCallMonster();
        ret = callDifferentMonster(group, index);
        if (ret) {
            setExecCallFriend(1);
        }
        target->haveStatusInfo_.statusChange_.setup(0x47, true);
    }
    if (actionIndex_ == 0xe9) {
        setCallMonster(true);
        int index = target->characterIndex_;
        int group = target->characterGroup_;
        initCallMonster();
        ret = callDifferentMonster(group, index);
    }
    if (actionIndex_ == 0xea) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x1c);
    }
    if (actionIndex_ == 0xeb) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x2f);
    }
    if (actionIndex_ == 0xec) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x38);
    }
    if (actionIndex_ == 0xed) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x56);
    }
    if (actionIndex_ == 0xee) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x69);
    }
    if (actionIndex_ == 0xef) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x6f);
    }
    if (actionIndex_ == 0xf0) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x70);
    }
    if (actionIndex_ == 0xf1) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x2e);
    }
    if (actionIndex_ == 0xf2) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x9d);
    }
    if (actionIndex_ == 0xf6) {
        initCallMonster();
        ret = callDifferentMonster(-1, 0x47);
    }
    if (actionIndex_ == 0xf3) {
        int index = target->characterIndex_;
        int group = target->characterGroup_;
        setCallMonster(true);
        UseActionFlag::setCallFriend(true, group, index);
        ret = 1;
    }
    if (actionIndex_ == 0xf4) {
        setCallMonster(true);
        UseActionFlag::setCallFriend(true, -1, 0x3c);
        ret = 1;
    }
    if (actionIndex_ == 0x97) {
        if (UseActionFlag::unk_34_) {
            ret = 0;
        } else if (PartyStatusUtility::isExistCallBackMonster()) {
            ret = 0;
        } else {
            int playerIndex;
            ret = 1;
            int level = target->haveStatusInfo_.haveStatus_.level_;
            if (level >= 40) {
                int table[4] = { 0x13, 0x14, 0x15, 0x16 };
                playerIndex = table[DssRand::rand(4)];
            } else if (level >= 35) {
                int table[3] = { 0x13, 0x14, 0x15 };
                playerIndex = table[DssRand::rand(3)];
            } else if (level >= 30) {
                int table[2] = { 0x13, 0x14 };
                playerIndex = table[DssRand::rand(2)];
            } else {
                playerIndex = 0x13;
            }
            if (UseActionFlag::unk_28_) {
                playerIndex = UseActionFlag::unk_28_;
                UseActionFlag::unk_28_ = 0;
            }
            UseActionFlag::unk_34_ = 1;
            g_Party.add(playerIndex);
            g_Party.setBattleModeCarriageOutside();
            g_Party.getCount();
            setExecCallFriend(1);
            setCallMonsterCount(1);
            setCallMonsterStatus(0, &g_Party.getPlayerStatusForPlayerIndex(playerIndex));
            g_Party.getPlayerStatusForPlayerIndex(playerIndex).haveStatusInfo_.rebirth();
            g_Party.getPlayerStatusForPlayerIndex(playerIndex).haveBattleStatus_.setStartStatus();
            g_Party.getPlayerStatusForPlayerIndex(playerIndex).haveMonsterAction_.setActionSelect(HaveMonsterAction::StartRound, false);
            UseActionFlag::workParam_[0] = playerIndex;
        }
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypePartyReorder(CharacterStatus* target)
{
    if (actionIndex_ == 0x189) {
        int index = 0;
        g_Party.setBattleMode();
        int count = g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (target == &g_Party.getPlayerStatus(i)) {
                index = i;
                break;
            }
        }
        int order[4] = { -1, -1, -1, -1 };
        int n = 0;
        for (int i = 0; i < count; i++) {
            if (!g_Party.isInsideCarriage(i) && i != index) {
                order[n] = i;
                n++;
            }
        }
        g_Party.reorder(order[0], order[1], order[2], order[3]);
    }
    return true;
}

THUMB void status::BaseActionStatus::actionTypeChangeTactics()
{
    if (actionIndex_ == 0xe5) {
        g_Party.setBattleMode();
        int count = g_Party.getCount();
        work_ = UseActionFlag::workParam_[0];
        for (int i = 0; i < count; i++) {
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_ != 1) {
                int command = work_;
                g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.command_ = command;
            }
        }
    }
}

THUMB bool status::BaseActionStatus::actionTypeDisappear(CharacterStatus* target)
{
    if (target->characterType_ == PLAYER) {
        if (actionIndex_ == 0x19f) {
            return true;
        }
        int playerIndex = target->haveStatusInfo_.haveStatus_.playerIndex_;
        if (playerIndex != 1 && playerIndex != 5) {
            int index = 0;
            g_Party.setBattleModeCarriageOutside();
            int count = g_Party.getCount();
            for (int i = 0; i < count; i++) {
                if (target == &g_Party.getPlayerStatus(i)) {
                    index = i;
                    break;
                }
            }
            if (g_Party.getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerType_ == 6) {
                PartyStatusUtility::delCallBackMonster();
            } else {
                PartyStatusUtility::giveNotEquipItemToSack(playerIndex);
                g_Party.del(index);
                PlayerDataAll::setRuidaFlag(playerIndex, true);
            }
        } else {
            return false;
        }
    } else {
        target->haveStatusInfo_.addHp(-20000);
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    }
    target->haveStatusInfo_.setAnimationDisappear(true);
    return true;
}

inline __declspec(noinline) bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    if (flag != false) {
        return true;
    }
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeAddStrength(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getStrengthOrg();
    if (value != 500) {
        if (value + playerEffectValue_ > 500) {
            playerEffectValue_ = 500 - value;
        }
        target->haveStatusInfo_.haveStatus_.addStrength(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
        UseActionFlag::workParam_[0] = 0xf52fc;
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddAgility(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getAgilityOrg();
    if (value != 500) {
        if (value + playerEffectValue_ > 500) {
            playerEffectValue_ = 500 - value;
        }
        target->haveStatusInfo_.haveStatus_.addAgility(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
        UseActionFlag::workParam_[0] = 0xf52fd;
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddProtection(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getProtectionOrg();
    if (value != 500) {
        if (value + playerEffectValue_ > 500) {
            playerEffectValue_ = 500 - value;
        }
        target->haveStatusInfo_.haveStatus_.addProtection(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
        UseActionFlag::workParam_[0] = 0xf52fe;
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddWisdom(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getWisdomOrg();
    if (value != 500) {
        if (value + playerEffectValue_ > 500) {
            playerEffectValue_ = 500 - value;
        }
        target->haveStatusInfo_.haveStatus_.addWisdom(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
        UseActionFlag::workParam_[0] = 0xf52ff;
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddCool(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getCoolOrg();
    if (value != 500) {
        if (value + playerEffectValue_ > 500) {
            playerEffectValue_ = 500 - value;
        }
        target->haveStatusInfo_.haveStatus_.addCool(playerEffectValue_);
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
        UseActionFlag::workParam_[0] = 0xf52bb;
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddMaxHp(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getHpMaxOrg();
    if (value != 999) {
        if (value + playerEffectValue_ > 999) {
            playerEffectValue_ = 999 - value;
        }
        target->haveStatusInfo_.haveStatus_.addHpMaxOrg(playerEffectValue_);
        target->haveStatusInfo_.setHpMax(target->haveStatusInfo_.getBaseHpMax((DQ6_PLAYER_JOB)0));
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypeAddMaxMp(CharacterStatus* target)
{
    parameterDisable_ = 0;
    bool ret = true;
    if (!target->haveStatusInfo_.haveStatus_.isPlayer()) {
        return false;
    }
    if (HaveStatusInfo::apathy_) {
        return false;
    }
    int value = target->haveStatusInfo_.getMpMaxOrg();
    if (value != 999 && value != 0) {
        if (value + playerEffectValue_ > 999) {
            playerEffectValue_ = 999 - value;
        }
        target->haveStatusInfo_.haveStatus_.addMpMaxOrg(playerEffectValue_);
        target->haveStatusInfo_.setMpMax(target->haveStatusInfo_.getBaseMpMax((DQ6_PLAYER_JOB)0));
        target->haveStatusInfo_.setUseActionEffectValue(playerEffectValue_, 0);
    } else {
        ret = false;
        parameterDisable_ = 1;
    }
    return ret;
}

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index)
{
    return monsters_[index];
}

THUMB void status::BaseActionStatus::actionTypeAstoron(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.statusChange_.setTurn(ActionParam::ACTIONTYPE_ASTORON, 1);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeAstoronMonster(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.statusChange_.setTurn(ActionParam::ACTIONTYPE_ASTORON2, 1);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    btl::BattleMonsterDraw2::getSingleton().getMonster(target->haveStatusInfo_.drawCtrlId_).setPaletteAstoron(1);
}

THUMB bool status::BaseActionStatus::actionTypeSpazz(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isDefenceEnable()) {
        target->haveStatusInfo_.statusChange_.release(ActionParam::ACTIONTYPE_DEFENCE);
        if (target->characterType_ == MONSTER) {
            int ctrlId = target->haveStatusInfo_.drawCtrlId_;
            if (ctrlId != -1) {
                btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlId).startDefenceEndAnimation();
            }
        }
    }
    if (target->haveStatusInfo_.isCloseDoor()) {
        target->haveStatusInfo_.setCloseDoor(false);
        StatusChange::cleanupCloseDoor();
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return true;
}

THUMB bool status::BaseActionStatus::actionTypeSleep(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isDefenceEnable()) {
        target->haveStatusInfo_.statusChange_.release(ActionParam::ACTIONTYPE_DEFENCE);
        if (target->characterType_ == MONSTER) {
            int ctrlId = target->haveStatusInfo_.drawCtrlId_;
            if (ctrlId != -1) {
                btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlId).startDefenceEndAnimation();
            }
        }
    }
    if (target->haveStatusInfo_.isCloseDoor()) {
        target->haveStatusInfo_.setCloseDoor(false);
        StatusChange::cleanupCloseDoor();
    }
    if (!target->haveStatusInfo_.statusChange_.setup(actionIndex_, true)) {
        return false;
    }
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return true;
}

THUMB bool status::BaseActionStatus::actionTypeNormalSleep(CharacterStatus* target)
{
    return target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
}

THUMB void status::BaseActionStatus::actionTypeManusa(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeMabushiihikari(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB bool status::BaseActionStatus::actionTypeBaikiruto(CharacterStatus* target)
{
    target->haveStatusInfo_.setAllKaishin(false);
    if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x19)) {
        return false;
    }
    target->haveStatusInfo_.setAttackChange();
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    return true;
}

THUMB bool status::BaseActionStatus::actionTypeDefenceAdd(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x38)) {
        target->haveStatusInfo_.statusChange_.release((ActionParam::ACTIONTYPE)0x38);
    }
    short value = target->haveStatusInfo_.setDefenceAdd(actionIndex_);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (value) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        if (value < 0) {
            value = -value;
        }
        target->haveStatusInfo_.setUseActionEffectValue(value, 0);
        return true;
    }
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeDefenceSub(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x37)) {
        target->haveStatusInfo_.statusChange_.release((ActionParam::ACTIONTYPE)0x37);
    }
    short value = target->haveStatusInfo_.setDefenceSub(actionIndex_);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (value) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        if (value < 0) {
            value = -value;
        }
        target->haveStatusInfo_.setUseActionEffectValue(value, 0);
        return true;
    }
    return false;
}

THUMB void status::BaseActionStatus::actionTypeActionDefenceChange(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.cleanup((ActionParam::ACTIONTYPE)0x1b);
    if (actionIndex_ == 0x3f) {
        ActionDefence* defence = &target->haveStatusInfo_.actionDefence_;
        defence->changeUp_ = 1;
        defence->changeDown_ = 0;
    } else {
        ActionDefence* defence = &target->haveStatusInfo_.actionDefence_;
        defence->changeDown_ = 1;
        defence->changeUp_ = 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
}

THUMB void status::BaseActionStatus::actionTypeFubaha(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeMahokanta(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x1e)) {
        mahokantaMessFlag_ = 1;
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage((ActionParam::ACTIONTYPE)0x1e);
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeMahotan(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x1f)) {
        work_ = target->haveStatusInfo_.statusChange_.getAgainEnableMessage((ActionParam::ACTIONTYPE)0x1f);
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeOikaze(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB bool status::BaseActionStatus::actionTypeMosyas(CharacterStatus* actor, CharacterStatus* target)
{
    if (target->haveStatusInfo_.isMosyasTarget()) {
        return false;
    }
    if (actor->characterType_ == MONSTER) {
        ((MonsterStatus*)actor)->execMosyas(target);
    }
    return true;
}

THUMB void status::BaseActionStatus::actionTypePowerSave(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setAllKaishin(false);
}

THUMB bool status::BaseActionStatus::actionTypeMahoton(CharacterStatus* target)
{
    if (!target->haveStatusInfo_.getMpMax()) {
        return false;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return true;
}

THUMB void status::BaseActionStatus::actionTypeDragoram(CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_KONRAN)) {
        target->haveStatusInfo_.statusChange_.release(ActionParam::ACTIONTYPE_KONRAN);
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DEFENCE) &&
        target->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) == 0x52) {
        target->haveStatusInfo_.statusChange_.release(ActionParam::ACTIONTYPE_DEFENCE);
        target->haveStatusInfo_.setManeMane(false);
        target->haveStatusInfo_.maneManeActionIndex_ = 0;
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DORAGORAM)) {
        dragoramMessFlag_ = 1;
        return;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    if (actionIndex_ == 0x2a) {
        target->changeMonsterFromPlayer(0xf9);
        target->haveMonsterAction_.setActionSelect(HaveMonsterAction::StartTurn, false);
    }
    if (actionIndex_ == 0x9a) {
        target->changeMonsterFromPlayer(0xfa);
        target->haveMonsterAction_.setActionSelect(HaveMonsterAction::StartTurn, false);
    }
    if (actionIndex_ == 0x1a7) {
        target->changeMonsterFromPlayer(0xf9);
        target->haveMonsterAction_.setActionSelect(HaveMonsterAction::StartTurn, false);
    }
}

THUMB void status::BaseActionStatus::actionTypeConfusion(CharacterStatus* target)
{
    if (target->haveStatusInfo_.isCloseDoor()) {
        target->haveStatusInfo_.setCloseDoor(false);
        StatusChange::cleanupCloseDoor();
    }
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_DEFENCE) &&
        target->haveStatusInfo_.statusChange_.getActionIndex(ActionParam::ACTIONTYPE_DEFENCE) == 0x52) {
        target->maneManePartner_ = 0;
        target->haveStatusInfo_.statusChange_.cleanup(ActionParam::ACTIONTYPE_DEFENCE);
        target->haveStatusInfo_.setManeMane(false);
        target->haveStatusInfo_.maneManeActionIndex_ = 0;
    }
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB bool status::BaseActionStatus::actionTypePath1(CharacterStatus* actor, CharacterStatus* target)
{
    if (target->haveStatusInfo_.statusChange_.isDefenceEnable()) {
        target->haveStatusInfo_.statusChange_.release(ActionParam::ACTIONTYPE_DEFENCE);
        if (target->characterType_ == MONSTER) {
            int ctrlId = target->haveStatusInfo_.drawCtrlId_;
            if (ctrlId != -1) {
                btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlId).startDefenceEndAnimation();
            }
        }
    }
    if (target->haveStatusInfo_.isCloseDoor()) {
        target->haveStatusInfo_.setCloseDoor(false);
        StatusChange::cleanupCloseDoor();
    }
    if (actionIndex_ == 0x65) {
        if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x37)) {
            target->haveStatusInfo_.clearDefenceAdd2();
            target->haveStatusInfo_.statusChange_.release((ActionParam::ACTIONTYPE)0x37);
        }
        if (target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x38)) {
            target->haveStatusInfo_.clearDefenceAdd2();
            target->haveStatusInfo_.statusChange_.release((ActionParam::ACTIONTYPE)0x38);
        }
    }
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    bool ret = target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (ret && actionIndex_ == 0x1b6) {
        target->haveStatusInfo_.path1CasterIndex_ = actor->haveStatusInfo_.haveStatus_.playerIndex_;
    }
    return ret;
}

THUMB bool status::BaseActionStatus::actionTypePoison(CharacterStatus* target)
{
    poisonMessFlag_ = 0;
    if (target->haveStatusInfo_.statusChange_.isEnable(ActionParam::ACTIONTYPE_MOUDOKU)) {
        poisonMessFlag_ = 1;
        work_ = 0xc3c5f;
    }
    bool ret = target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    return ret;
}

THUMB void status::BaseActionStatus::actionTypeCloseDoor(CharacterStatus* target)
{
    if (!target->haveStatusInfo_.isCloseDoor()) {
        StatusChange::setupCloseDoor();
        target->haveStatusInfo_.setCloseDoor(true);
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    }
}

THUMB void status::BaseActionStatus::actionTypeMahokite(CharacterStatus* target)
{
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB void status::BaseActionStatus::actionTypeDefence(CharacterStatus* actor, CharacterStatus* target)
{
    actor->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    if (actionIndex_ == 0x4d) {
        actor->haveStatusInfo_.setStrawOneActor(true);
        target->haveStatusInfo_.setStrawOneTarget(true);
        if (actor->characterType_ == PLAYER) {
            actor->strawTargetIndex_ = target->haveStatusInfo_.haveStatus_.playerIndex_;
        }
        if (actor->characterType_ == MONSTER) {
            actor->strawTargetIndex_ = target->haveStatusInfo_.haveStatus_.playerIndex_;
        }
    }
}

THUMB void status::BaseActionStatus::actionTypeFizzleZone(CharacterStatus* target)
{
    if (actionIndex_ == 0x60) {
        statusChangeReleaseAll(target, false);
    }
    target->haveStatusInfo_.statusChange_.setup(ActionParam::ACTIONTYPE_FIZZLEZONE, false);
    target->haveStatusInfo_.setUseActionEffectValue(0, 0);
}

THUMB bool status::BaseActionStatus::actionTypeToherosu(CharacterStatus* target)
{
    if (isExecToherosu()) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        return true;
    }
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeSinobiasi(CharacterStatus* target)
{
    if (isExecToherosu()) {
        target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
        return true;
    }
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeMsgOnly(CharacterStatus* target)
{
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeMsgSuccess()
{
    return true;
}

THUMB bool status::BaseActionStatus::actionTypeMsgFailed()
{
    return false;
}

THUMB bool status::BaseActionStatus::actionTypeOdorifuji(CharacterStatus* target)
{
    return target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
}

static inline void changeMonster(status::CharacterStatus* target, int monsterIndex)
{
    target->newBaseChangeMonsterWithHpMp(monsterIndex);
    int ctrlId = target->haveStatusInfo_.drawCtrlId_;
    if (ctrlId != -1) {
        btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlId).monsterIndex_ = monsterIndex;
    }
}

THUMB __declspec(noinline) void status::BaseActionStatus::actionTypeParameterChange(CharacterStatus* target)
{
    if (!target) {
        return;
    }
    switch (actionIndex_) {
        case 0xf7:
            changeMonster(target, 0xef);
            break;
        case 0xf8:
            changeMonster(target, 0xf1);
            break;
        case 0xf9:
            changeMonster(target, 0xf3);
            break;
        case 0xfa:
            changeMonster(target, 0xf7);
            break;
        case 0xfb:
            changeMonster(target, 0xf8);
            break;
        case 0xfc:
            break;
        case 0xfd:
            changeMonster(target, 0xee);
            break;
        case 0xfe:
            changeMonster(target, 0xf0);
            break;
        case 0xff:
            changeMonster(target, 0xf2);
            break;
        case 0x100:
            changeMonster(target, 0xf6);
            break;
    }
}

THUMB bool status::BaseActionStatus::actionTypeMikawashiKyaku(CharacterStatus* target)
{
    return target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
}

THUMB void status::BaseActionStatus::actionTypeSpiritSong(CharacterStatus* target)
{
    target->haveStatusInfo_.setSpiritSong(true);
    target->haveStatusInfo_.statusChange_.setup(actionIndex_, true);
    UseActionFlag::unk_4C_ = target->haveStatusInfo_.haveStatus_.playerIndex_;
}

THUMB void status::BaseActionStatus::actionTypeShove(CharacterStatus* target)
{
    if (target->characterType_ == PLAYER) {
        g_Party.setBattleModeCarriageOutside();
        int count = g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (target == &g_Party.getPlayerStatus(i)) {
                UseActionFlag::shovePlayerIndex_.set(g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_);
                target->haveStatusInfo_.setShoved(true);
                if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ == 6) {
                    PartyStatusUtility::delCallBackMonster();
                } else {
                    g_Party.del(i);
                }
                break;
            }
        }
    }
    if (target->characterType_ == MONSTER) {
        target->haveStatusInfo_.addHp(-20000);
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
    }
}

inline dq6::level::ActionTypeList* dq6::level::ActionTypeList::getRecord(int index)
{
    return (ActionTypeList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB __declspec(noinline) void status::BaseActionStatus::statusChangeReleaseAll(CharacterStatus* target, bool flag)
{
    for (int i = 0; i < 0x39; i++) {
        if ((char)((dq6::level::ActionTypeList::getRecord(i)->byte_2 & 0x40) >> 6)) {
            statusChangeReleaseOne(target, (ActionParam::ACTIONTYPE)i, flag);
            target->haveStatusInfo_.statusChange_.release((ActionParam::ACTIONTYPE)i);
        }
    }
}

THUMB __declspec(noinline) void status::BaseActionStatus::statusChangeReleaseOne(CharacterStatus* target, ActionParam::ACTIONTYPE type, bool flag)
{
    if (flag && target->haveStatusInfo_.statusChange_.isEnable(type) &&
        (char)((dq6::level::ActionTypeList::getRecord(type)->byte_2 & 0x80) >> 7)) {
        target->haveStatusInfo_.setStatusChangeRelease(true);
    }
    if (type == ActionParam::ACTIONTYPE_MOSYASU && target->haveStatusInfo_.statusChange_.isEnable(type)) {
        ((MonsterStatus*)target)->MonsterStatus::setMosyasRelease();
    }
    if (type == ActionParam::ACTIONTYPE_DORAGORAM && target->haveStatusInfo_.statusChange_.isEnable(type)) {
        target->changeMonsterReverse();
    }
    if (type == ActionParam::ACTIONTYPE_ASTORON2 && target->haveStatusInfo_.statusChange_.isEnable(type)) {
        btl::BattleMonsterDraw2::getSingleton().getMonster(target->haveStatusInfo_.drawCtrlId_).setPaletteAstoron(0);
    }
    if (type == 0x1b) {
        target->haveStatusInfo_.actionDefence_.changeDown_ = 0;
        target->haveStatusInfo_.actionDefence_.changeUp_ = 0;
    }
    if (type == 0x37) {
        target->haveStatusInfo_.clearDefenceAdd2();
    }
    if (type == 0x38) {
        target->haveStatusInfo_.clearDefenceAdd2();
    }
}

THUMB int status::BaseActionStatus::actionTypeNone(CharacterStatus* actor, CharacterStatus* target)
{
    int ret = 1;
    actionTypeParameterChange(target);
    if (actionIndex_ == 0x12c) {
        UseActionFlag::unk_40_ = ret;
    }
    if (actionIndex_ == 0x1a9) {
        UseActionFlag::unk_40_ = 1;
    }
    if (actionIndex_ == 0x19f && target->characterType_ == MONSTER) {
        target->haveStatusInfo_.addHp(-20000);
        target->haveStatusInfo_.setUseActionEffectValue(0, 0);
        target->haveStatusInfo_.setAnimationDisappear(true);
    }
    if (actionIndex_ == 0x1a1) {
        if (target->characterType_ == MONSTER) {
            target->haveStatusInfo_.addHp(-20000);
            target->haveStatusInfo_.setUseActionEffectValue(0, 0);
            target->haveStatusInfo_.setAnimationDamage(true);
        }
        if (target->characterType_ == PLAYER) {
            target->haveStatusInfo_.addHp(-20000);
            target->haveStatusInfo_.setUseActionEffectValue(0, 0);
        }
    }
    if (actionIndex_ == 0x1a3) {
        target->haveStatusInfo_.setAllKaishin(true);
    }
    if (actionIndex_ == 0xb3 || actionIndex_ == 0x14d || actionIndex_ == 0x159) {
        ret = isExecRula();
    }
    if (actionIndex_ == 0xb4) {
        ret = isExecRiremito();
    }
    if (actionIndex_ == 0xb5) {
        ret = isExecImpas();
    }
    if (actionIndex_ == 0xb6) {
        ret = 1;
        StageAttribute::toramana_ = ret;
    }
    if (actionIndex_ == 0xb8) {
        ret = isExecFloomi();
        if (g_Global.areaNo_ == 200) {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xb9) {
        ret = isExecRemilama();
    }
    if (actionIndex_ == 0xba) {
        ret = 0;
        if (utl::PartUtility::isFieldPart()) {
            int x = ret;
            int y = ret;
            ret = fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        }
    }
    if (actionIndex_ == 0xbc) {
        if (!utl::PartUtility::isTownPart()) {
            ret = 0;
        } else if (!twn::TownFurnitureManager::getSingleton()->searchItem()) {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xbd) {
        ret = 0;
        if (g_Story.chapter_ != 6 && g_StageAttribute.isOogoe() == true) {
            bool full;
            if (utl::PartUtility::isTownPart() == true && g_VramTransferManager.texVramFree_ < 0xc000) {
                full = true;
            } else {
                full = false;
            }
            if (!full) {
                ret = 1;
                g_MenuStatusWork.contestAndOogoeShop_[1] = DssRand::rand(6) + 1;
            }
        }
    }
    if (actionIndex_ == 0xbf) {
        ret = isExecKuchibue();
        if (ret) {
            btl::Encount::getSingleton()->forceEncount();
        }
    }
    if (actionIndex_ == 0xc0) {
        if (cmn::g_cmnPartyInfo.rideOnType_) {
            ret = 0;
        } else {
            g_StageTemporary.anahoriItem_ = 0;
            g_StageTemporary.anahoriGold_ = 0;
            ret = 1;
            switch (DssRand::rand(4)) {
                case 0: {
                    int item = MonsterStatus::getDropItem(btl::Encount::getSingleton()->getAnahoriMonster());
                    if (item) {
                        bool given = false;
                        int count = g_Party.getCount();
                        for (int i = 0; i < count; i++) {
                            HaveItem* haveItem = &g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_;
                            if (haveItem->getCount() != 12) {
                                haveItem->add(item);
                                given = true;
                                break;
                            }
                        }
                        if (!given) {
                            g_Party.haveItemSack_.add(item);
                        }
                        g_StageTemporary.anahoriItem_ = item;
                    }
                    break;
                }
                case 1:
                    if (g_StageAttribute.unknown94_ < 7) {
                        int gold;
                        if (DssRand::rand(0x80) == 0) {
                            gold = (int)g_Party.gold_ * 50 / 100;
                        } else {
                            gold = DssRand::rand(2) + 1;
                        }
                        g_Party.addGold(gold);
                        g_StageTemporary.anahoriGold_ = gold;
                        g_StageAttribute.unknown94_ += gold;
                    }
                    break;
            }
        }
    }
    if (actionIndex_ == 0x172) {
        ret = isExecMarmaidHarp();
    }
    if (actionIndex_ == 0x176) {
        ret = 0;
        if (utl::PartUtility::isFieldPart() && !cmn::g_cmnPartyInfo.rideOnType_ && g_Global.getFieldType() != 3) {
            ret = 1;
        }
    }
    if (actionIndex_ == 0x154 || actionIndex_ == 0x170 || actionIndex_ == 0x17a) {
        ret = 0;
    }
    if (actionIndex_ == 0xe1 || actionIndex_ == 0xe2 || actionIndex_ == 0x199) {
        if (actor->haveStatusInfo_.noDamage_) {
            ret = 0;
        } else if (actor->characterType_ == MONSTER) {
            actor->haveStatusInfo_.haveStatus_.setExp(0);
            actor->haveStatusInfo_.haveStatus_.gold_ = 0;
            actor->haveStatusInfo_.addHp(-20000);
            actor->haveStatusInfo_.setEscapeFlag(true);
        }
    }
    if (actionIndex_ == 0x145) {
        ret = 0;
    }
    if (actionIndex_ == 0xcb) {
        int count = g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (&g_Monster.getMonsterStatus(i) != actor) {
                g_Monster.getMonsterStatus(i).haveStatusInfo_.setHp(0);
            }
        }
    }
    if (actionIndex_ == 0x1d0 && DssRand::rand(2) == 0) {
        ret = 0;
    }
    if (actionIndex_ == 0x1d1 && DssRand::rand(4) == 0) {
        ret = 0;
    }
    if (actionIndex_ == 0x145) {
        ret = 0;
    }
    return ret;
}

THUMB int status::BaseActionStatus::actionTypeNoneUsually(int actionIndex)
{
    int ret = 1;
    actionIndex_ = actionIndex;
    if (actionIndex_ == 0xb3 || actionIndex_ == 0x14d || actionIndex_ == 0x159) {
        ret = isExecRula();
    }
    if (actionIndex_ == 0xb4) {
        ret = isExecRiremito();
    }
    if (actionIndex_ == 0xb5) {
        ret = isExecImpas();
    }
    if (actionIndex_ == 0xb6) {
        ret = 1;
        StageAttribute::toramana_ = ret;
    }
    if (actionIndex_ == 0xb8) {
        ret = isExecFloomi();
    }
    if (actionIndex_ == 0xb9) {
        ret = 1;
    }
    if (actionIndex_ == 0xba) {
        if (utl::PartUtility::isFieldPart()) {
            int x = 0;
            int y = 0;
            ret = fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
        } else {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xbc) {
        if (!utl::PartUtility::isTownPart()) {
            ret = 0;
        } else if (!twn::TownFurnitureManager::getSingleton()->searchItem()) {
            ret = 0;
        }
    }
    if (actionIndex_ == 0xbb) {
        ret = 1;
    }
    return ret;
}
