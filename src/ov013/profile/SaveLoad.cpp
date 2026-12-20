#include "main/profile/SaveLoad.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/SleepControl.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/card.h"
#include <nitro/os/cpustat.h>

#define BACKUP_LOCK_ID 0x1234
#define BANK_SIZE 0x3c00
#define BANK_OFFSET(bank) ((bank) * BANK_SIZE + 0x400)
#define BACKUP_MAGIC 0x2f365144
#define BACKUP_TAG 0x45545241
#define BANKINFO_TAG 0x65766173

inline int status::StageInfo::getProfileBank() { return profileBank_; }
inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index) { return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

#pragma thumb on

int profile::SaveLoad::catalogRecent_;
int profile::SaveLoad::lastSleep_;
profile::Profile* profile::SaveLoad::asyncBuff_;
int profile::SaveLoad::asyncTicks_;
int profile::SaveLoad::asyncBank_;
int profile::SaveLoad::asyncResult_;
profile::CatalogView profile::SaveLoad::catalogView_[4];

int profile::SaveLoad::checkbank(int bank)
{
    unsigned char buff[0x200];
    PROFILE_RECORD* pr = (PROFILE_RECORD*)buff;
    if (!memoryload(BANK_OFFSET(bank), pr, 0x200)) {
        return -4;
    }
    if (ProfileUtility::isValidProfile(pr) == true) {
        return 1;
    }
    return -1;
}

profile::CatalogView* profile::SaveLoad::getCatalogView()
{
    int i;
    int town;
    unsigned int seek;
    unsigned char* buff;
    CatalogView* view = catalogView_;
    i = 0;
    seek = BANK_OFFSET(0);
    for (; i < 4; i++) {
        buff = (unsigned char*)allocAppHeap(&g_MainHeap, BANK_SIZE, 0x20);
        if (buff == NULL) {
            return NULL;
        }
        if (!memoryload(seek, buff, BANK_SIZE)) {
            if (buff != NULL) {
                freeAppHeap(&g_MainHeap, buff);
            }
            return NULL;
        }
        PROFILE_RECORD* pr = (PROFILE_RECORD*)buff;
        PROFILE_SYSTEM* system = pr->system;
        PROFILE_PARTY* party = pr->party;
        PROFILE_PLAYER* player = pr->player;
        if (ProfileUtility::isValidProfile(pr) == true) {
            view->useFlag_ = 1;
            view->id_ = system->BOOKNO;
            switch (system->SAVETYPE) {
            case SAVETYPE_CHURCH:
                town = getPlaceNameNo(party->STORY_CHAPTER_NO, (char*)pr->location[0].RESTART);
                break;
            case SAVETYPE_NEW:
                town = 0x2d;
                break;
            case SAVETYPE_INTERVAL:
                town = 3;
                break;
            default:
                town = 0;
                break;
            }
            dss::strcpy_s(view->name_, sizeof(player->NAME), (char*)player->NAME);
            view->savetype_ = system->SAVETYPE;
            view->chapter_ = party->STORY_CHAPTER_NO;
            view->level_ = player->LEVEL;
            view->town_ = town + 0xf55c8;
            view->time_ = party->PLAY_TIME;
            view->clear_ = system->CLEAR;
        } else {
            view->useFlag_ = 0;
        }
        freeAppHeap(&g_MainHeap, buff);
        seek += BANK_SIZE;
        view++;
    }
    catalogRecent_ = getSaveBank();
    return catalogView_;
}

int profile::SaveLoad::getCatalogRecent()
{
    return catalogRecent_;
}

bool profile::SaveLoad::loadbank(int bank)
{
    if (!isCardOK()) {
        return false;
    }
    Profile* padr = (Profile*)allocAppHeap(&g_MainHeap, sizeof(Profile), 0x20);
    if (padr == NULL) {
        return false;
    }
    padr->setup();
    memoryload(BANK_OFFSET(bank), &padr->profiledata_, BANK_SIZE);
    bool result = padr->deliverProfile(bank);
    freeAppHeap(&g_MainHeap, padr);
    return result;
}

int profile::SaveLoad::savebank(int bank, SAVETYPE type)
{
    savebankAsync(bank, type);
    while (savebankAsyncWait() != true) {
        OS_Delay(10);
    }
    return savebankAsyncResult();
}

void profile::SaveLoad::savebankAsync(int bank, SAVETYPE type)
{
    asyncTicks_ = getTick();
    asyncResult_ = 1;
    asyncBuff_ = NULL;
    asyncBank_ = bank;
    if (!isCardOK()) {
        asyncResult_ = 0;
        return;
    }
    asyncBuff_ = (Profile*)allocAppHeap(&g_MainHeap, sizeof(Profile), 0x20);
    if (asyncBuff_ == NULL) {
        asyncResult_ = 0;
        return;
    }
    asyncBuff_->setup();
    asyncBuff_->collectProfile(bank, type);
    memorysaveAsync(BANK_OFFSET(bank), &asyncBuff_->profiledata_, BANK_SIZE);
}

int profile::SaveLoad::savebankAsyncWait()
{
    if (asyncResult_ == 0) {
        return true;
    }
    return memorysaveAsyncWait();
}

int profile::SaveLoad::savebankAsyncResult()
{
    if (asyncBuff_ != NULL) {
        freeAppHeap(&g_MainHeap, asyncBuff_);
        asyncBuff_ = NULL;
    }
    if (asyncResult_ == 0) {
        return false;
    }
    asyncResult_ = memorysaveAsyncResult();
    if (asyncBank_ < 3) {
        setSaveBank(asyncBank_);
    } else {
        setSaveBank(status::g_StageInfo.getProfileBank());
    }
    return asyncResult_;
}

bool profile::SaveLoad::killbank(int bank)
{
    unsigned char* addr = (unsigned char*)allocAppHeap(&g_MainHeap, BANK_SIZE, 0x20);
    dss::memset(addr, 0xe5, BANK_SIZE);
    bool result = memorysave(BANK_OFFSET(bank), addr, 0x200);
    freeAppHeap(&g_MainHeap, addr);
    return result;
}

int profile::SaveLoad::verifybank(int bank)
{
    int result;
    if (!isCardOK()) {
        return -2;
    }
    Profile* padr = (Profile*)allocAppHeap(&g_MainHeap, sizeof(Profile), 0x20);
    if (padr == NULL) {
        return -2;
    }
    unsigned char* data = (unsigned char*)&padr->profiledata_;
    memoryload(BANK_OFFSET(bank), data, BANK_SIZE);
    if (padr->isValidData()) {
        if (padr->calcCheckSum() == true) {
            result = 1;
        } else {
            result = -1;
        }
    } else if (data[0] == 0xe5) {
        result = 1;
    } else {
        result = -1;
    }
    freeAppHeap(&g_MainHeap, padr);
    return result;
}

bool profile::SaveLoad::memorysave(unsigned int seek, void* buff, unsigned int size)
{
    int sleep = isSleepEnabled();
    setSleepEnabled(0);
    CARD_LockBackup(BACKUP_LOCK_ID);
    CARD_IdentifyBackup(CARD_BACKUP_TYPE_EEPROM_512KBITS);
    CARD_ReadWriteBackupAsync((u32)buff, (void*)seek, size, NULL, NULL, 0, 8, 10, 2);
    int result = CARD_GetResultCode();
    CARD_UnlockBackup(BACKUP_LOCK_ID);
    setSleepEnabled(sleep);
    if (result == 0) {
        return true;
    }
    return false;
}

void profile::SaveLoad::memorysaveAsync(unsigned int seek, void* buff, unsigned int size)
{
    lastSleep_ = isSleepEnabled();
    setSleepEnabled(0);
    CARD_LockBackup(BACKUP_LOCK_ID);
    CARD_IdentifyBackup(CARD_BACKUP_TYPE_EEPROM_512KBITS);
    CARD_ReadWriteBackupAsync((u32)buff, (void*)seek, size, NULL, NULL, 1, 8, 10, 2);
}

int profile::SaveLoad::memorysaveAsyncWait()
{
    if (CARD_TryWaitBackupAsync()) {
        asyncTicks_ = getTick() - asyncTicks_;
        return true;
    }
    return false;
}

bool profile::SaveLoad::memorysaveAsyncResult()
{
    int result = CARD_GetResultCode();
    CARD_UnlockBackup(BACKUP_LOCK_ID);
    setSleepEnabled(lastSleep_);
    if (result == 0) {
        return true;
    }
    return false;
}

bool profile::SaveLoad::memoryload(unsigned int seek, void* buff, unsigned int size)
{
    CARD_LockBackup(BACKUP_LOCK_ID);
    CARD_IdentifyBackup(CARD_BACKUP_TYPE_EEPROM_512KBITS);
    CARD_ReadWriteBackupAsync(seek, buff, size, NULL, NULL, 0, 6, 1, 0);
    int result = CARD_GetResultCode();
    CARD_UnlockBackup(BACKUP_LOCK_ID);
    if (result == 0) {
        return true;
    }
    return false;
}

void profile::SaveLoad::setCatalogMacro(CatalogView* view)
{
    char text[0x80];
    char time[0x80];
    int chapter;
    unsigned int playTime;
    int town;
    int level;
    char* name;
    name = view->name_;
    chapter = view->chapter_;
    playTime = view->time_;
    town = view->town_;
    level = view->level_;
    TextAPI::setMACRO0(0x42, 0xf0000000, view->id_ + 1);
    TextAPI::setMACRO0(9, 0xd0000000, 0);
    TextAPI::setMACRO0(0x5f, 0x10000000, town & 0x0fffffff);
    TextAPI::setMACRO0(0x5d, 0xf0000000, chapter);
    TextAPI::setMACRO0(0x18, 0xd0000000, 1);
    TextAPI::setMACRO0(0x5e, 0xf0000000, level);
    dss::sprintf_s(text, sizeof(text), "%4d:%02d", playTime / (60 * 60 * 60), playTime % (60 * 60 * 60) / (60 * 60));
    if (status::g_Game.language_ == Japanese) {
        translateText(g_widthTable[0], g_widthTable[1], time, sizeof(time), text);
        TextAPI::setUserString(1, time);
    } else {
        TextAPI::setUserString(1, text);
    }
    TextAPI::setUserString(0, name);
}

int profile::SaveLoad::getPlaceNameNo(int chap, char* name)
{
    int place = 1;
    int mapId = dq6::level::g_LevelDataUtility.getMapNameIdByName(name);
    dq6::level::MapChurch::setup();
    int count = dq6::level::MapChurch::binary_.record_;
    for (int i = 0; i < count; i++) {
        if (mapId == dq6::level::MapChurch::getRecord(i)->floor) {
            place = dq6::level::MapChurch::getRecord(i)->placeName;
            break;
        }
    }
    dq6::level::MapChurch::cleanup();
    return place;
}

bool profile::SaveLoad::isCardOK()
{
    unsigned char buff[0x200];
    return memoryload(0, buff, sizeof(buff));
}

int profile::SaveLoad::checkBackup()
{
    int result = 1;
    int i;
    unsigned char buff[0x200];
    if (!memoryload(0, buff, sizeof(buff))) {
        return -4;
    }
    unsigned int* header = (unsigned int*)buff;
    if (header[0] != BACKUP_MAGIC || header[1] != BACKUP_TAG) {
        if (!setSaveBank(0)) {
            return -7;
        }
        for (i = 0; i < 4; i++) {
            if (!killbank(i)) {
                return -7;
            }
        }
        dss::memset(buff, 0, sizeof(buff));
        header[0] = BACKUP_MAGIC;
        header[1] = BACKUP_TAG;
        if (!memorysave(0, buff, sizeof(buff))) {
            return -7;
        }
    } else {
        for (i = 0; i < 4; i++) {
            switch (verifybank(i)) {
            case -1:
                if (!killbank(i)) {
                    return -6;
                }
                if (result != -2) {
                    result = (i != 3) ? -2 : -3;
                }
                break;
            case -2:
                return -4;
            case 1:
                break;
            }
        }
    }
    return result;
}

bool profile::SaveLoad::setSaveBank(int bank)
{
    unsigned char buff[0x200];
    dss::memset(buff, 0, sizeof(buff));
    BANKINFO* pC = (BANKINFO*)buff;
    pC->MAGIC = BACKUP_MAGIC;
    pC->TAG = BANKINFO_TAG;
    pC->BANK = bank;
    pC->CHECKSUM = bank + (pC->MAGIC + pC->TAG);
    return memorysave(0x200, buff, sizeof(buff));
}

int profile::SaveLoad::getSaveBank()
{
    unsigned char buff[0x200];
    if (!memoryload(0x200, buff, sizeof(buff))) {
        return -1;
    }
    BANKINFO* pC = (BANKINFO*)buff;
    unsigned int sum = pC->BANK + (pC->MAGIC + pC->TAG);
    if (pC->MAGIC != BACKUP_MAGIC || pC->TAG != BANKINFO_TAG || sum != pC->CHECKSUM) {
        pC->BANK = 0;
    }
    return pC->BANK;
}
