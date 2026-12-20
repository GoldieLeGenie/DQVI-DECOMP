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
    unsigned char skipped_[0x81C0];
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

// the .data statics (savePartyNpc_, separateCarriageOutPlayer_, savePartyCarriage*Arary_, separatePlayer_) are
// defined in PartyStatusUtilityParty.cpp (loadPartyArray needs them in its TU)
int status::PartyStatusUtility::actionStartAliveCount_;
int status::PartyStatusUtility::noDamage_;
int status::PartyStatusUtility::separateFlag_;
int status::PartyStatusUtility::noDamageForMonster_;

THUMB bool status::PartyStatusUtility::isExecMinadein()
{
    int playerCount = 0;
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && isMinadeinEnable(&g_Party.getPlayerStatus(i))) {
            playerCount++;
        }
    }
    if (playerCount == 4) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusUtility::isMinadeinEnable(PlayerStatus* player)
{
    if (player->haveStatusInfo_.isDeath()) {
        return false;
    }
    int useMp = player->haveStatusInfo_.getJobUseMp(10);
    if (player->haveStatusInfo_.getMp() < useMp) {
        return false;
    }
    StatusChange& statusChange = player->haveStatusInfo_.statusChange_;
    if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x15))) {
        return false;
    }
    if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x16))) {
        return false;
    }
    if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x22))) {
        return false;
    }
    if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x24))) {
        return false;
    }
    if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x25))) {
        return false;
    }
    return true;
}

THUMB int status::PartyStatusUtility::getMaxLevel()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int level;
    int levelMax = 0;
    for (int i = 0; i < count; i++) {
        level = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_;
        if (level > levelMax) {
            levelMax = level;
        }
    }
    return levelMax;
}

THUMB int status::PartyStatusUtility::getPlayerMaxLevel()
{
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_ == 1) {
            return g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_;
        }
    }
    return 0;
}

THUMB bool status::PartyStatusUtility::isPartyActionEnable()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    int enableCount = 0;
    for (int i = 0; i < count; i++) {
        if (!g_Party.isInsideCarriage(i) && g_Party.getPlayerStatus(i).isActionEnableWithoutDragoram()) {
            enableCount++;
        }
    }
    if (enableCount != 0) {
        return true;
    }
    return false;
}

// DQ VI
THUMB bool status::PartyStatusUtility::isPartyExist(int playerIndex)
{
    g_Party.setBattleModeCarriageOutside();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (playerIndex == g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            return true;
        }
    }
    return false;
}

// DQ VI: the hero is 5 levels above the encount tile level
THUMB bool status::PartyStatusUtility::isEncountToherosEnable()
{
    if (!g_StageAttribute.isEncount()) {
        return false;
    }
    PlayerStatus* hero = NULL;
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_ == 1) {
            hero = &g_Party.getPlayerStatus(i);
            break;
        }
    }
    if (hero == NULL) {
        return false;
    }
    if (hero->haveStatusInfo_.haveStatus_.level_ >= btl::Encount::getSingleton()->getNowTileLevel() + 5) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusUtility::isDemolition()
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    int aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if ((!StatusChange::statusCloseDoor_.isEnable() || !g_Party.isInsideCarriage(i)) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && !g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x15))
            && g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isPlayer()) {
            aliveCount++;
        }
    }
    if (aliveCount == 0) {
        return true;
    }
    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if ((!StatusChange::statusCloseDoor_.isEnable() || !g_Party.isInsideCarriage(i)) && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isPlayer()) {
            aliveCount++;
        }
    }
    if (aliveCount == 0) {
        return true;
    }
    return false;
}

THUMB void status::PartyStatusUtility::recoveryBattleEnd()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isBattleNpc()) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.setHp(1);
        }
    }
}

// DQ VI: the hero comes back after the party was wiped out
THUMB void status::PartyStatusUtility::recoveryDemolition()
{
    g_StageAttribute.setCarriageEnable(true);
    g_StageAttribute.setCarriageEnter(true);
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_ == 1) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.recovery();
            return;
        }
    }
}

THUMB int status::PartyStatusUtility::getLevelupPlayer()
{
    if (HaveStatusInfo::apathy_) {
        return -1;
    }
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isLevelup()) {
            return i;
        }
    }
    return -1;
}

THUMB void status::PartyStatusUtility::kaifukuyuka()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (isAlive(g_Party.getPlayerStatus(i))) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.recovery();
        }
    }
}

// DQ VI
THUMB void status::PartyStatusUtility::setActionStartAlive()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    actionStartAliveCount_ = 0;
    for (int i = 0; i < count; i++) {
        PlayerStatus& player = g_Party.getPlayerStatus(i);
        if (!player.haveStatusInfo_.isDeath()) {
            player.haveStatusInfo_.setConditionAliveAction(true);
            actionStartAliveCount_++;
        } else {
            player.haveStatusInfo_.setConditionAliveAction(false);
        }
    }
}

// DQ VI
THUMB int status::PartyStatusUtility::getActionStartAliveCount()
{
    return actionStartAliveCount_;
}

THUMB void status::PartyStatusUtility::startBattle()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        g_Party.getPlayerStatus(i).haveMonsterAction_.startBattle();
    }
}

THUMB void status::PartyStatusUtility::execOfRoundInCarriage()
{
    if (((BattleActorManagerView*)btl::BattleActorManager::getSingleton())->battle_ != 0) {
        return;
    }
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.isOutsideCarriage(i)) {
            g_Party.getPlayerStatus(i).execOfRound();
            int release = g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isRelease();
            g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.cleanup((dq6::level::ActionParam::ACTIONTYPE)release);
        }
    }
}

THUMB int status::PartyStatusUtility::giveItem(int itemIndex)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.isSpace()) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.add(itemIndex);
            return i;
        }
    }
    g_Party.haveItemSack_.add(itemIndex);
    return -1;
}

// DQ VI: to that player first
THUMB int status::PartyStatusUtility::giveItemToPlayer(int itemIndex, int playerIndex)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (playerIndex == g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_ && !g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.isSpace()) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.add(itemIndex);
            return i;
        }
    }
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.isSpace()) {
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.add(itemIndex);
            return i;
        }
    }
    g_Party.haveItemSack_.add(itemIndex);
    return -1;
}

THUMB int status::PartyStatusUtility::getLeaderIndex()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.isOutsideCarriage(i)) {
            return i;
        }
    }
    return -1;
}

// DQ VI
THUMB int status::PartyStatusUtility::isHaveItem(int itemIndex)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i).haveStatusInfo_.haveItem_.isItem(itemIndex)) {
            return true;
        }
    }
    if (g_Party.haveItemSack_.isItem(itemIndex) != false) {
        return true;
    }
    return false;
}

// DQ VI: the items that player does not wear go to the sack
THUMB void status::PartyStatusUtility::giveNotEquipItemToSack(int playerIndex)
{
    g_Party.setPlayerMode();
    PlayerStatus& player = g_Party.getPlayerStatusForPlayerIndex(playerIndex);
    HaveItem& haveItem = player.haveStatusInfo_.haveItem_;
    int equip = 0;
    int count = haveItem.getCount();
    for (int i = 0; i < count; i++) {
        if (haveItem.isEquipment(i) == true) {
            equip++;
        }
    }
    while (equip < haveItem.getCount()) {
        g_Party.haveItemSack_.add(haveItem.getItem(equip));
        haveItem.del(equip);
    }
}
