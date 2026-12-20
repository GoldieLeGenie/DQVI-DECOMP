#include "main/profile/Profile.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/sound/Sound.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }

#pragma thumb on

bool profile::Profile::deliverProfile(int no)
{
    if (!isValidData()) {
        return false;
    }
    if (!calcCheckSum()) {
        return false;
    }
    g_Global.initialize();
    status::g_Party.clear();
    Sound::bgmStop(15);
    deliver_PROFILE_SYSTEM();
    deliver_PROFILE_PARTY();
    deliver_PROFILE_ASSETS();
    deliver_PROFILE_PLAYER();
    deliver_PROFILE_LOCATION();
    deliver_PROFILE_DREAM();
    deliver_PROFILE_MONSTER();
    {
        status::PartyStatusData& partystatusdata = status::g_Party.partyStatusData_;
        for (int i = 0; i < 10; i++) {
            if (pASSETS->ALL_MEMBER[i] != 0) {
                partystatusdata.setPlayerStatus(i, pASSETS->ALL_MEMBER[i]);
            }
        }
        for (int i = 0; i < 10; i++) {
            if (pASSETS->ALL_MEMBER[i] != 0) {
                partystatusdata.playerStatusFlag_[i].flag_ = pASSETS->ALL_MEMBER_FLAG[i];
            }
        }
        for (int i = 0; i < 4; i++) {
            partystatusdata.setOutsideOrder(i, pASSETS->OUTSIDE_MEMBER[i]);
        }
        for (int i = 0; i < 7; i++) {
            partystatusdata.setInsideOrder(i, pASSETS->INSIDE_MEMBER[i]);
        }
        for (int i = 0; i < 2; i++) {
            if (pASSETS->BACKSIDE_MEMBER[i] != -1) {
                unsigned short charaIndex = pASSETS->BACKSIDE_MEMBER_CHARINDEX[i];
                status::PlayerStatus& player = partystatusdata.getPlayerStatusForCtrl(pASSETS->BACKSIDE_MEMBER[i]);
                player.getHaveStatusInfo().getHaveStatus().setCharaIndex(charaIndex);
            }
        }
    }
    cmn::PartyTalk::getSingleton().initialize();
    if (pSYSTEM->SAVETYPE == SAVETYPE_NEW) {
        g_Global.startFirstTown();
        return true;
    }
    deliverFinish();
    return true;
}

static inline void deliverDream(status::DreamBase* db, profile::PROFILE_DREAM* pd)
{
    db->isDream_ = pd->IS_DREAM;
    db->uniqueId_ = pd->UNIQUEID;
    db->actor_ = pd->INTRODUCTION[0];
    db->hobby_ = pd->INTRODUCTION[1];
    db->disposition_ = pd->INTRODUCTION[2];
    db->occupation_ = pd->INTRODUCTION[3];
    db->place_ = pd->PLACE;
    dss::memcpy(db->message_, pd->MESSAGE, sizeof(pd->MESSAGE));
    dss::memcpy(db->author_, pd->AUTHOR, sizeof(pd->AUTHOR));
    db->speechStyle_ = pd->SPEAKING;
}

void profile::Profile::deliver_PROFILE_DREAM()
{
    PROFILE_DREAM* pd = pDREAM;
    status::DreamBase* db = status::g_DreamStatus.dream_;
    for (int i = 0; i < status::DreamStatus::DREAM_MAX; i++) {
        if (pd->IS_DREAM) {
            deliverDream(db, pd);
        }
        pd++;
        db++;
    }
    db = &status::g_DreamStatus.playerDream_;
    if (pd->IS_DREAM) {
        deliverDream(db, pd);
    }
}
