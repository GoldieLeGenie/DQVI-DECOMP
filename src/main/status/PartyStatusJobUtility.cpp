#pragma ipa file
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "main/btl/Encount.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/dss/RandomGenerator.hpp"

#pragma always_inline off

using dq6::level::MonsterData;

inline MonsterData* MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace status { namespace asobi { int getDebugActionIndex(); } }

// this definition order gives the ROM .bss order (stealMonsterIndex_, firstAttack_, stealItemIndex_, gloatCharacterStatus_,
// stealPlayerIndex_, eventBattle_)
int status::PartyStatusJobUtility::stealPlayerIndex_;
status::PlayerStatus* status::PartyStatusJobUtility::gloatCharacterStatus_;
int status::PartyStatusJobUtility::stealItemIndex_;
int status::PartyStatusJobUtility::firstAttack_;
int status::PartyStatusJobUtility::stealMonsterIndex_;
int status::PartyStatusJobUtility::eventBattle_;

THUMB int status::PartyStatusJobUtility::getJobLevelupPlayer()
{
    if (HaveStatusInfo::apathy_) {
        return -1;
    }
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.isLevelup()) {
            return i;
        }
    }
    return -1;
}

THUMB int status::PartyStatusJobUtility::getFirstJobChangePlayer()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isRemembering()) {
            return i;
        }
    }
    return -1;
}

THUMB int status::PartyStatusJobUtility::getMostJobLevel(DQ6_PLAYER_JOB job)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int level = -1;
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI) &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
            job == g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ &&
            level < g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
            level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
        }
    }
    return level;
}

THUMB status::PlayerStatus* status::PartyStatusJobUtility::getMostJobLevelCharacterStatus(DQ6_PLAYER_JOB job)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int level = -1;
    PlayerStatus* player = 0;
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI) &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
            job == g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ &&
            level < g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
            level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
            player = &g_Party.getPlayerStatus(i);
        }
    }
    return player;
}

THUMB status::PlayerStatus& status::PartyStatusJobUtility::getMostJobLevelPlayerStatus(DQ6_PLAYER_JOB job, int jobLevel)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int level = -1;
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (job == g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ &&
            jobLevel == g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE) &&
            level < g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_) {
            level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_;
            index = i;
        }
    }
    return g_Party.getPlayerStatus(index);
}

THUMB bool status::PartyStatusJobUtility::isJobKaishin(PlayerStatus* player)
{
    bool ret = false;
    if (player->haveStatusInfo_.haveJob_.job_ == JOB_MARTIAL_ARTIST) {
        switch (player->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
        case 3:
            if (DssRand::rand(64) == 0) {
                ret = true;
            }
            break;
        case 4:
            if (DssRand::rand(48) == 0) {
                ret = true;
            }
            break;
        case 5:
            if (DssRand::rand(32) == 0) {
                ret = true;
            }
            break;
        case 6:
            if (DssRand::rand(24) == 0) {
                ret = true;
            }
            break;
        case 7:
            if (DssRand::rand(16) == 0) {
                ret = true;
            }
            break;
        case 8:
            if (DssRand::rand(8) == 0) {
                ret = true;
            }
            break;
        }
    }
    if (debugEnableFlag[JOB_MARTIAL_ARTIST]) {
        ret = true;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isJobEscape()
{
    int level = getMostJobLevel(JOB_RANGER);
    if (level == -1) {
        return false;
    }
    bool ret = false;
    switch (level) {
    case 3:
        if (DssRand::rand(8) < 2) {
            ret = true;
        }
        break;
    case 4:
        if (DssRand::rand(8) < 2) {
            ret = true;
        }
        break;
    case 5:
        if (DssRand::rand(8) < 4) {
            ret = true;
        }
        break;
    case 6:
        if (DssRand::rand(8) < 4) {
            ret = true;
        }
        break;
    case 7:
        if (DssRand::rand(8) < 4) {
            ret = true;
        }
        break;
    case 8:
        if (DssRand::rand(8) < 7) {
            ret = true;
        }
        break;
    }
    if (debugEnableFlag[JOB_RANGER]) {
        ret = true;
    }
    return ret;
}

THUMB int status::PartyStatusJobUtility::getJobGold(int index, int gold)
{
    int ret = 0;
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    int i = 0;
    int quarter = gold / 4;
    for (; i < count; i++) {
        if (index == i && g_Party.isOutsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI) &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ == JOB_MERCHANT) {
            int level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
            if (level != -1) {
                if (level == 8) {
                    ret = quarter;
                } else {
                    ret = gold / (16 - level);
                }
            }
        }
    }
    return ret;
}

THUMB int status::PartyStatusJobUtility::getJobFirstAttack()
{
    int level = 0;
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI) &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ == JOB_DRAGON &&
            level < g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
            level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
        }
    }
    int ret = 0;
    switch (level) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 2;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 2;
        break;
    case 4:
        ret = 3;
        break;
    case 5:
        ret = 3;
        break;
    case 6:
        ret = 3;
        break;
    case 7:
        ret = 3;
        break;
    case 8:
        ret = 4;
        break;
    }
    if (debugEnableFlag[JOB_DRAGON]) {
        ret = 8;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isJobSleep()
{
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (eventBattle_) {
        return false;
    }
    int level = getMostJobLevel(JOB_MONSTER_MASTER);
    if (level == -1) {
        return false;
    }
    bool ret = false;
    switch (level) {
    case 2:
    case 3:
        if (DssRand::rand(64) == 0) {
            ret = true;
        }
        break;
    case 4:
    case 5:
        if (DssRand::rand(32) == 0) {
            ret = true;
        }
        break;
    case 6:
    case 7:
        if (DssRand::rand(16) == 0) {
            ret = true;
        }
        break;
    case 8:
        if (DssRand::rand(4) == 0) {
            ret = true;
        }
        break;
    }
    if (debugEnableFlag[JOB_MONSTER_MASTER]) {
        ret = true;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isMonsterLeaveForJobMamonoMaster()
{
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (getMostJobLevel(JOB_MONSTER_MASTER) != 8) {
        return false;
    }
    if (debugEnableFlag[JOB_MONSTER_MASTER]) {
        return true;
    }
    if (eventBattle_) {
        return false;
    }
    int level = btl::Encount::getSingleton()->encountData_.tileLevel_;
    if (getMostJobLevelPlayerStatus(JOB_MONSTER_MASTER, 8).haveStatusInfo_.haveStatus_.level_ <= level + 4) {
        return false;
    }
    if (level >= 50) {
        return false;
    }
    if (DssRand::rand(4) == 0) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusJobUtility::isJobGloat()
{
    if (HaveAction::isTownMode()) {
        return false;
    }
    int level = getMostJobLevel(JOB_LUMINARY);
    if (level == -1) {
        return false;
    }
    gloatCharacterStatus_ = getMostJobLevelCharacterStatus(JOB_LUMINARY);
    if (eventBattle_) {
        return false;
    }
    bool ret = false;
    switch (level) {
    case 3:
    case 4:
        if (DssRand::rand(64) == 0) {
            ret = true;
        }
        break;
    case 5:
    case 6:
        if (DssRand::rand(48) == 0) {
            ret = true;
        }
        break;
    case 7:
        if (DssRand::rand(32) == 0) {
            ret = true;
        }
        break;
    case 8:
        if (DssRand::rand(16) == 0) {
            ret = true;
        }
        break;
    }
    if (debugEnableFlag[JOB_LUMINARY]) {
        ret = true;
    }
    return ret;
}

THUMB status::CharacterStatus* status::PartyStatusJobUtility::getJobGloatCharacterStatus()
{
    return gloatCharacterStatus_;
}

THUMB bool status::PartyStatusJobUtility::isJobImmediateDeath(CharacterStatus* characterStatus)
{
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (eventBattle_) {
        return false;
    }
    if (characterStatus->haveStatusInfo_.haveJob_.job_ != JOB_PALADIN) {
        return false;
    }
    int level = characterStatus->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
    bool ret = false;
    switch (level) {
    case 2:
        if (DssRand::rand(64) == 0) {
            ret = true;
        }
        break;
    case 3:
        if (DssRand::rand(48) == 0) {
            ret = true;
        }
        break;
    case 4:
        if (DssRand::rand(32) == 0) {
            ret = true;
        }
        break;
    case 5:
        if (DssRand::rand(32) == 0) {
            ret = true;
        }
        break;
    case 6:
        if (DssRand::rand(16) == 0) {
            ret = true;
        }
        break;
    case 7:
        if (DssRand::rand(16) == 0) {
            ret = true;
        }
        break;
    case 8:
        if (DssRand::rand(8) == 0) {
            ret = true;
        }
        break;
    }
    if (debugEnableFlag[JOB_PALADIN]) {
        ret = true;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isJobDestroy(CharacterStatus* characterStatus)
{
    bool ret = false;
    if (characterStatus->haveStatusInfo_.haveJob_.job_ == JOB_GLADIATOR) {
        characterStatus->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
        switch (characterStatus->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
        case 2:
            if (DssRand::rand(64) == 0) {
                ret = true;
            }
            break;
        case 3:
            if (DssRand::rand(48) == 0) {
                ret = true;
            }
            break;
        case 4:
            if (DssRand::rand(32) == 0) {
                ret = true;
            }
            break;
        case 5:
            if (DssRand::rand(16) == 0) {
                ret = true;
            }
            break;
        case 6:
            if (DssRand::rand(16) == 0) {
                ret = true;
            }
            break;
        case 7:
            if (DssRand::rand(16) == 0) {
                ret = true;
            }
            break;
        case 8:
            if (DssRand::rand(8) == 0) {
                ret = true;
            }
            break;
        }
    }
    if (debugEnableFlag[JOB_GLADIATOR]) {
        ret = true;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isJobJoukUnderLv4(CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.haveJob_.job_ == JOB_DANCER) {
        switch (characterStatus->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
        case 3:
            DssRand::rand(64);
            break;
        case 4:
            DssRand::rand(48);
            break;
        }
    }
    if (debugEnableFlag[JOB_DANCER]) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusJobUtility::isJobJoukOverLv5(CharacterStatus* characterStatus)
{
    bool ret = false;
    if (characterStatus->haveStatusInfo_.haveJob_.job_ == JOB_DANCER) {
        switch (characterStatus->haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE)) {
        case 5:
            if (DssRand::rand(32) == 0) {
                ret = true;
            }
            break;
        case 6:
            if (DssRand::rand(24) == 0) {
                ret = true;
            }
            break;
        case 7:
            if (DssRand::rand(16) == 0) {
                ret = true;
            }
            break;
        case 8:
            if (DssRand::rand(8) == 0) {
                ret = true;
            }
            break;
        }
    }
    if (debugEnableFlag[JOB_DANCER]) {
        ret = true;
    }
    return ret;
}

THUMB bool status::PartyStatusJobUtility::isJobAsobi(CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.haveJob_.job_ != JOB_GADABOUT) {
        return false;
    }
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        return false;
    }
    if (g_SlimeArenaData.arenaBattle_) {
        return false;
    }
    if (DssRand::rand(6) == 0) {
        return true;
    }
    if (status::asobi::getDebugActionIndex()) {
        return true;
    }
    if (debugEnableFlag[JOB_GADABOUT]) {
        return true;
    }
    return false;
}

THUMB void status::PartyStatusJobUtility::setJobSteal()
{
    stealItemIndex_ = 0;
    stealPlayerIndex_ = 0;
    stealMonsterIndex_ = 0;
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI) &&
            !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.job_ == JOB_THIEF) {
            int monster[4] = { 0, 0, 0, 0 };
            for (int j = 0; j < 4; j++) {
                monster[j] = 0;
            }
            int monsterCount = 0;
            for (int group = 0; group < 4; group++) {
                btl::Encount* encount = btl::Encount::getSingleton();
                if (encount->monsterCount_[group]) {
                    monster[monsterCount] = btl::Encount::getSingleton()->monsterIndex_[group];
                    monsterCount++;
                }
            }
            int monsterIndex = monster[DssRand::rand(monsterCount)];
            stealItemIndex_ = MonsterStatus::getStealItem(monsterIndex, g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE));
            stealPlayerIndex_ = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
            if (debugEnableFlag[JOB_THIEF]) {
                stealItemIndex_ = MonsterData::getRecord(monsterIndex)->item;
                stealPlayerIndex_ = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
            }
            if (stealItemIndex_) {
                stealMonsterIndex_ = monsterIndex;
                return;
            }
        }
    }
}

THUMB bool status::PartyStatusJobUtility::isJobSteal()
{
    if (stealItemIndex_) {
        return true;
    }
    return false;
}

THUMB int status::PartyStatusJobUtility::getJobStealItemIndex()
{
    return stealItemIndex_;
}

THUMB int status::PartyStatusJobUtility::getJobStealPlayerIndex()
{
    return stealPlayerIndex_;
}

THUMB int status::PartyStatusJobUtility::getJobStealMonsterIndex()
{
    return stealMonsterIndex_;
}

// not in the ROM (dead stripped): firstAttack_ must be used in this file to be placed with the other statics
int pjuUnusedFirstAttack()
{
    return status::PartyStatusJobUtility::firstAttack_;
}
