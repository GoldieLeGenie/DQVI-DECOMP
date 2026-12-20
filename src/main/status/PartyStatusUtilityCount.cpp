#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/PlayerData.hpp"
#include "main/btl/Encount.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/dss/RandomGenerator.hpp"

namespace btl {
    struct BattleActorManager {
        static BattleActorManager* getSingleton();      // ov010
    };
}

// the part of the battle actor manager read here (DQ VI layout)
struct BattleActorManagerView {
    unsigned char taskAndActors_[0x81C0];
    int battle_;                                // 0x81C0
};

inline int status::BaseStatus::getApathyHp() const
{
    if (HaveStatusInfo::apathy_) {
        if (hp_ == 0) {
            return 0;
        }
        return 1;
    }
    return hp_;
}

inline short status::BaseStatus::getApathyHpMax() const
{
    if (HaveStatusInfo::apathy_) {
        return 1;
    }
    return hpMax_;
}

inline short status::BaseStatus::getApathyMpMax() const
{
    if (HaveStatusInfo::apathy_) {
        return 0;
    }
    return mpMax_;
}

static inline bool isAlive(status::PlayerStatus& player)
{
    return !player.haveStatusInfo_.isDeath();
}

THUMB int status::PartyStatusUtility::getAliveCountOutsideCarriage()
{
    int playerCount = 0;
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            playerCount++;
        }
    }
    return playerCount;
}

THUMB int status::PartyStatusUtility::getDeadCountOutsideCarriage()
{
    int playerCount = 0;
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            playerCount++;
        }
    }
    return playerCount;
}

THUMB int status::PartyStatusUtility::getAliveCountOutsideCarriagePlayerOnly()
{
    int playerCount = 0;
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            playerCount++;
        }
    }
    return playerCount;
}

THUMB int status::PartyStatusUtility::getAliveWithoutSpazzCountOutsideCarriagePlayerOnly()
{
    int playerCount = 0;
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x15))) {
            playerCount++;
        }
    }
    return playerCount;
}

// DQ VI
THUMB status::PlayerStatus* status::PartyStatusUtility::getPlayerStatusRandomForAlive()
{
    int aliveCount = 0;
    g_Party.setBattleModeCarriageOutside();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            aliveCount++;
        }
    }
    if (aliveCount == 0) {
        return NULL;
    }
    int target = DssRand::rand(aliveCount);
    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            if (target == aliveCount) {
                return &g_Party.getPlayerStatus(i);
            }
            aliveCount++;
        }
    }
    return NULL;
}

// DQ VI
THUMB status::PlayerStatus* status::PartyStatusUtility::getPlayerStatusRandomForAliveWithout(CharacterStatus* without)
{
    int aliveCount = 0;
    g_Party.setBattleModeCarriageOutside();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if ((without == NULL || without != &g_Party.getPlayerStatus(i)) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            aliveCount++;
        }
    }
    if (aliveCount == 0) {
        return NULL;
    }
    int target = DssRand::rand(aliveCount);
    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if ((without == NULL || without != &g_Party.getPlayerStatus(i)) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            if (target == aliveCount) {
                return &g_Party.getPlayerStatus(i);
            }
            aliveCount++;
        }
    }
    return NULL;
}

THUMB void status::PartyStatusUtility::forceReorderBattle()
{
    if (g_StageAttribute.isCarriageEnter()) {
        int member[4];
        for (int i = 0; i < 4; i++) {
            member[i] = -1;
        }
        int playerCount = 0;
        g_Party.setMemberShiftMode();
        int count = g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && !g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isBattleNpc()
                && !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x15))) {
                member[playerCount] = i;
                playerCount++;
                if (playerCount >= 4) {
                    break;
                }
            }
        }
        g_Party.setMemberShiftMode();
        count = g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isBattleNpc()) {
                member[playerCount] = i;
                playerCount++;
                if (playerCount >= 4) {
                    break;
                }
            }
        }
        g_Party.reorder(member[0], member[1], member[2], member[3]);
    }
}

THUMB void status::PartyStatusUtility::recoveryDisableDemolition()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        int hp = g_Party.getPlayerStatus(i).haveStatusInfo_.getHpMax();
        g_Party.getPlayerStatus(i).haveStatusInfo_.setHp(hp);
    }
}

// DQ VI
THUMB void status::PartyStatusUtility::execFloorChange()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        g_Party.getPlayerStatus(i).execFloorChange();
    }
}

// DQ VI
THUMB bool status::PartyStatusUtility::isExistCallBackMonster()
{
    g_Party.setBattleModeCarriageOutside();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ == HaveStatus::TYPE_CALLBACKMONSTER) {
            return true;
        }
    }
    return false;
}

// DQ VI
THUMB void status::PartyStatusUtility::delCallBackMonster()
{
    g_Party.setBattleModeCarriageInOutWithNpc();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ == HaveStatus::TYPE_CALLBACKMONSTER) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.setHp(0);
            g_Party.getPlayerStatus(i).execDeath();
            g_Party.getPlayerStatus(i).execDeathAfterAction();
            g_Party.getPlayerStatus(i).haveStatusInfo_.revival();
            g_Party.del(i);
            return;
        }
    }
}

// DQ VI
THUMB void status::PartyStatusUtility::delDeadCallBackMonster()
{
    g_Party.setBattleModeCarriageInOutWithNpc();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ == HaveStatus::TYPE_CALLBACKMONSTER
            && g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.setHp(0);
            g_Party.getPlayerStatus(i).execDeath();
            g_Party.getPlayerStatus(i).execDeathAfterAction();
            g_Party.getPlayerStatus(i).haveStatusInfo_.revival();
            g_Party.del(i);
            return;
        }
    }
}

// DQ VI
THUMB status::PlayerStatus* status::PartyStatusUtility::getStrawAll()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isStrawAll()) {
            return &g_Party.getPlayerStatus(i);
        }
    }
    return NULL;
}

// DQ VI
THUMB bool status::PartyStatusUtility::isEquipGospelRing()
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveEquipment_.isEquipment(0x100)) {
            return true;
        }
    }
    return false;
}

// DQ VI: a player (in the party or not) has that job at that level
THUMB bool status::PartyStatusUtility::isExistJobLevel(DQ6_PLAYER_JOB job, int level)
{
    g_Party.setPlayerMode();
    int count = g_Party.getPlayerCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.getJobLevel(job) >= level) {
            return true;
        }
    }
    for (int i = 0; i < 30; i++) {
        if (PlayerDataAll::isRuidaFlag(i) && PlayerDataAll::playerData_[i].haveJob_.getJobLevel(job) >= level) {
            return true;
        }
    }
    return false;
}

// DQ VI
THUMB bool status::PartyStatusUtility::isExistPlayer(int playerIndex)
{
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (playerIndex == g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            return true;
        }
    }
    return PlayerDataAll::isRuidaFlag(playerIndex);
}

// DQ VI: the players' base stats go to 0 (hp 1, mp 0) or back
THUMB void status::PartyStatusUtility::setApathy(int flag)
{
    HaveStatusInfo::apathy_ = flag;
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        PlayerStatus& player = g_Party.getPlayerStatus(i);
        if (player.haveStatusInfo_.haveStatus_.isPlayer() || player.haveStatusInfo_.haveStatus_.isBattleNpc()) {
            if (!player.haveStatusInfo_.isDeath()) {
                player.haveStatusInfo_.setHp(player.haveStatusInfo_.getHpMax());
            }
            player.haveStatusInfo_.setMp(player.haveStatusInfo_.getMpMax());
        }
    }
    for (int i = 0; i < 30; i++) {
        PlayerData& data = PlayerDataAll::playerData_[i];
        if (data.baseStatus_.getApathyHp()) {
            data.baseStatus_.setHp(data.baseStatus_.getApathyHpMax());
        }
        data.baseStatus_.setMp(data.baseStatus_.getApathyMpMax());
    }
}

// DQ VI
THUMB int status::PartyStatusUtility::isApathy()
{
    return HaveStatusInfo::apathy_;
}
