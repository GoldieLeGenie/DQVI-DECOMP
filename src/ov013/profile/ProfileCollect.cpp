#include "main/profile/Profile.hpp"
#include "main/global/Global.hpp"
#include "main/status/DreamStatus.hpp"

#pragma thumb on

static inline void clearBytes(unsigned char* p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

static inline void clearProtectArea(profile::Profile* profile)
{
    clearBytes(profile->pPARTY->GLOBALFLAG);
    clearBytes(profile->pPARTY->AREAFLAG);
}

bool profile::Profile::collectProfile(int no, int type)
{
    ProfileUtility::setChunk(&profiledata_.systemChunk, "arte", sizeof(PROFILE_SYSTEM), 1);
    ProfileUtility::setChunk(&profiledata_.assetsChunk, "asst", sizeof(PROFILE_ASSETS), 1);
    ProfileUtility::setChunk(&profiledata_.playerChunk, "plyr", sizeof(PROFILE_PLAYER), 30);
    ProfileUtility::setChunk(&profiledata_.locationChunk, "loca", sizeof(PROFILE_LOCATION), 1);
    ProfileUtility::setChunk(&profiledata_.partyChunk, "paty", sizeof(PROFILE_PARTY), 1);
    ProfileUtility::setChunk(&profiledata_.monsterChunk, "mnst", sizeof(PROFILE_MONSTER), 197);
    ProfileUtility::setChunk(&profiledata_.dreamChunk, "envy", sizeof(PROFILE_DREAM), 25);
    collect_PROFILE_SYSTEM(no, type);
    collect_PROFILE_PARTY();
    collect_PROFILE_ASSETS();
    if (!g_Global.isProtectOK1()) {
        clearProtectArea(this);
    }
    collect_PROFILE_PLAYER();
    collect_PROFILE_LOCATION();
    collect_PROFILE_DREAM();
    collect_PROFILE_MONSTER();
    if (!g_Global.isProtectOK2()) {
        clearProtectArea(this);
    }
    if (type == SAVETYPE_NEW) {
        pLOCATION->RESTART[0] = 0;
    }
    calcCheckSum();
    if (!g_Global.isProtectOK2()) {
        clearProtectArea(this);
        pSYSTEM->PROTECT_ERROR_MARK[0] = 1;
        pSYSTEM->PROTECT_ERROR_MARK[1] = 2;
        pSYSTEM->PROTECT_ERROR_MARK[2] = 3;
        pSYSTEM->PROTECT_ERROR_MARK[3] = 4;
    }
    return true;
}

static inline void collectDream(profile::PROFILE_DREAM* pd, status::DreamBase* db)
{
    pd->IS_DREAM = db->isDream_;
    pd->UNIQUEID = db->uniqueId_;
    pd->INTRODUCTION[0] = db->actor_;
    pd->INTRODUCTION[1] = db->hobby_;
    pd->INTRODUCTION[2] = db->disposition_;
    pd->INTRODUCTION[3] = db->occupation_;
    pd->PLACE = db->place_;
    dss::memcpy(pd->MESSAGE, db->message_, sizeof(pd->MESSAGE));
    dss::memcpy(pd->AUTHOR, db->author_, sizeof(pd->AUTHOR));
    pd->SPEAKING = db->speechStyle_;
}

void profile::Profile::collect_PROFILE_DREAM()
{
    PROFILE_DREAM* pd = pDREAM;
    status::DreamBase* db = status::g_DreamStatus.dream_;
    for (int i = 0; i < status::DreamStatus::DREAM_MAX; i++) {
        dss::memset(pd, 0, sizeof(PROFILE_DREAM));
        if (db->isDream_) {
            collectDream(pd, db);
        }
        pd++;
        db++;
    }
    db = &status::g_DreamStatus.playerDream_;
    dss::memset(pd, 0, sizeof(PROFILE_DREAM));
    if (db->isDream_) {
        collectDream(pd, db);
    }
}
