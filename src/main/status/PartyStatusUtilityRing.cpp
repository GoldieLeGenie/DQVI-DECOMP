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
    unsigned char actorManagerFields_[0x81C0];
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

// DQ VI: another party member is alive
THUMB bool status::PartyStatusUtility::isMoveMeganteRing(CharacterStatus* self)
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    int aliveCount = 0;
    for (int i = 0; i < count; i++) {
        PlayerStatus& player = g_Party.getPlayerStatus(i);
        if (&player != self && !player.haveStatusInfo_.isDeath()) {
            aliveCount++;
        }
    }
    if (aliveCount != 0) {
        return true;
    }
    return false;
}

// DQ VI: another party member can act
THUMB bool status::PartyStatusUtility::isMoveMegazaruRing(CharacterStatus* self)
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    int aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (!StatusChange::statusCloseDoor_.isEnable() || !g_Party.isInsideCarriage(i)) {
            PlayerStatus& player = g_Party.getPlayerStatus(i);
            if (!player.haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE(0x15)) && &player != self) {
                aliveCount++;
            }
        }
    }
    if (aliveCount != 0) {
        return true;
    }
    return false;
}
