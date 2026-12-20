// PartyStatusUtility: savePartyArray / loadPartyArray (0x02063bdc-0x02063d58, between PartyStatusUtilityCount.cpp and
// PartyStatusUtilityRing.cpp). reflectBattleExp (0x02063430) is still a gap: build/wip/PartyStatusUtility_merged.cpp.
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
    unsigned char actorManagerHead_[0x81C0];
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


int status::PartyStatusUtility::savePartyNpc_ = -1;
int status::PartyStatusUtility::separateCarriageOutPlayer_[5] = { -1, -1, -1, -1, -1 };
int status::PartyStatusUtility::savePartyCarriageOutArary_[5] = { -1, -1, -1, -1, -1 };
int status::PartyStatusUtility::savePartyCarriageInArary_[9] = { -1, -1, -1, -1, -1, -1, -1, -1, -1 };
int status::PartyStatusUtility::separatePlayer_[10] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

// DQ VI: keeps the party order (outside the carriage, inside, the npc)
THUMB void status::PartyStatusUtility::savePartyArray()
{
    int out;
    int in;
    for (int i = 0; i < 5; i++) {
        savePartyCarriageOutArary_[i] = -1;
    }
    for (int i = 0; i < 9; i++) {
        savePartyCarriageInArary_[i] = -1;
    }
    savePartyNpc_ = -1;
    g_Party.setBattleMode();
    int outCount = g_Party.getCarriageOutCount();
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    out = 0;
    in = 0;
    for (int i = 0; i < count; i++) {
        HaveStatusInfo& info = g_Party.getPlayerStatus(i).haveStatusInfo_;
        int index = info.haveStatus_.playerIndex_;
        if (info.haveStatus_.isBattleNpc() == true || info.haveStatus_.playerType_ == HaveStatus::TYPE_NOBATTLENPC) {
            savePartyNpc_ = index;
        } else if (i < outCount) {
            savePartyCarriageOutArary_[out] = index;
            out++;
        } else {
            savePartyCarriageInArary_[in] = index;
            in++;
        }
    }
}

// DQ VI
THUMB void status::PartyStatusUtility::loadPartyArray()
{
    if (savePartyCarriageOutArary_[0] == -1) {
        return;
    }
    int order[5] = { -1 };
    for (int i = 0; i < 5; i++) {
        order[i] = -1;
    }
    g_Party.clear();
    for (int i = 0; i < 5; i++) {
        if (savePartyCarriageOutArary_[i] == -1) {
            break;
        }
        g_Party.add(savePartyCarriageOutArary_[i]);
        savePartyCarriageOutArary_[i] = -1;
        order[i] = i;
    }
    for (int i = 0; i < 9; i++) {
        if (savePartyCarriageInArary_[i] == -1) {
            break;
        }
        g_Party.add(savePartyCarriageInArary_[i]);
        savePartyCarriageInArary_[i] = -1;
    }
    if (savePartyNpc_ != -1) {
        g_Party.add(savePartyNpc_);
        savePartyNpc_ = -1;
    }
    g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton().resetParty();
}
