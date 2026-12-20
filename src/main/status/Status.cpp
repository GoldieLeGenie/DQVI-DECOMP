#include "main/status/Status.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/leveldata/EventList.hpp"
#include "main/leveldata/EventFlag.hpp"
#include "main/leveldata/EventJob.hpp"
#include "main/leveldata/FukuroWeapon.hpp"
#include "main/leveldata/FukuroArmor.hpp"
#include "main/leveldata/FukuroItem.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/ContestData.hpp"
#include "main/status/SlimeCurlingData.hpp"




inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline dq6::level::EventList* dq6::level::EventList::getRecord(int index)
{
    return (EventList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::EventList::getArraySize()
{
    return binary_.getRecordCount();
}

inline char dq6::level::EventList::getCharacter()
{
    return (byte_A2 & 0xF0) >> 4;
}

inline char dq6::level::EventList::getChapter()
{
    return byte_A2 & 0xF;
}

inline dq6::level::EventFlag* dq6::level::EventFlag::getRecord(int index)
{
    return (EventFlag*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::EventJob* dq6::level::EventJob::getRecord(int index)
{
    return (EventJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::FukuroWeapon* dq6::level::FukuroWeapon::getRecord(int index)
{
    return (FukuroWeapon*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::FukuroArmor* dq6::level::FukuroArmor::getRecord(int index)
{
    return (FukuroArmor*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::FukuroItem* dq6::level::FukuroItem::getRecord(int index)
{
    return (FukuroItem*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index)
{
    return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::HaveAction& status::HaveStatusInfo::getHaveAction()
{
    return haveAction_;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline void status::BasePartyStatus::setCarriage(int flag)
{
    carriage_ = flag;
}

int status::flagShopIndex = -1;

// not inlined by setFlagShopExec (the status code is optimized for size, which inlines them otherwise)
THUMB __declspec(noinline) void status::Status::initialize()
{
    HaveStatusInfo::initialize();
    PlayerDataAll::initialize(false);
    g_Party.initialize();
    g_Party.clear();
    UseAction::initialize();
    UseActionFlag::clearExecActionCount();
    UseItem::initialize();
    g_Shop.initialize();
    g_StageAttribute.initialize();
    g_StageInfo.initialize();
    g_StageTemporary.initialize();
    g_Story.initialize();
    g_Vehicle.initialize();
    g_BattleResult.initialize();
    g_SlimeArenaData.initialize();
    g_SlimeCurlingData.initialize();
    g_DreamStatus.initialize();
    g_Option.initialize();
    g_ContestData.initialize();
    g_AreaFlag.initialize();
    g_LocalFlag.initialize();
    g_GlobalFlag.initialize();
    g_Game.initialize();
    g_MenuStatusWork.initialize();
}

THUMB void status::Status::initializeCharacter()
{
    setEventParty(0x1c);
    g_Story.chapter_ = 0;
}

THUMB __declspec(noinline) void status::Status::setEventParty(unsigned int index)
{
    dq6::level::EventList* pEvent = 0;
    int recordNum = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    dq6::level::EventList::setup();
    for (int i = 0; i < dq6::level::EventList::getArraySize(); i++) {
        if (index == dq6::level::EventList::getRecord(i)->index) {
            pEvent = dq6::level::EventList::getRecord(i);
            recordNum = i;
            break;
        }
    }

    g_Party.initialize();
    g_Party.clear();
    g_Party.setCarriage(false);
    if (index >= 0x15) {
        g_Party.setCarriage(true);
    }
    g_Party.setGold(pEvent->gold);
    g_Party.haveItemSack_.clear();

    int i = 0;
    do {
        g_Party.add(pEvent->getCharacter());
        i++;
        pEvent = dq6::level::EventList::getRecord(i + recordNum);
    } while (pEvent->index == 0);

    g_Party.setAllPlayerMode();
    g_Story.chapter_ = dq6::level::EventList::getRecord(recordNum)->getChapter() + 1;

    i = 0;
    do {
        dq6::level::EventList* pRecord = dq6::level::EventList::getRecord(i + recordNum);
        int playerID = pRecord->getCharacter();
        PlayerStatus& eventPlayer = g_Party.getPlayerStatus(i);
        HaveStatusInfo& info = eventPlayer.getHaveStatusInfo();
        eventPlayer.setup(playerID);
        eventPlayer.levelup(pRecord->level);
        info.clearAllItem();
        info.setItemEquipment(pRecord->weapon);
        info.setItemEquipment(pRecord->armor);
        info.setItemEquipment(pRecord->shield);
        info.setItemEquipment(pRecord->helmet);
        info.setItemEquipment(pRecord->accessory);
        setEventJob(playerID, pRecord->eventJob, pRecord->job);
        info.haveStatus_.command_ = 5;
        i++;
    } while (dq6::level::EventList::getRecord(i + recordNum)->index == 0);

    dq6::level::FukuroWeapon::setup();
    dq6::level::FukuroArmor::setup();
    dq6::level::FukuroItem::setup();
    setSackWeapon(index);
    setSackArmor(index);
    setSackItem(index);
    dq6::level::FukuroWeapon::cleanup();
    dq6::level::FukuroArmor::cleanup();
    dq6::level::FukuroItem::cleanup();

    dq6::level::EventFlag::setup();
    unsigned char npc = dq6::level::EventFlag::getRecord(index)->NPC;
    if (npc) {
        g_Party.add(npc);
    }
    dq6::level::EventFlag::cleanup();

    setEventFlag(index);
    dq6::level::EventList::cleanup();

    if (index == 0x38) {
        dss::Fix32Vector3 pos;
        pos.vx = (fx32)0x9B9000;
        pos.vy = (fx32)0x5E9000;
        pos.vz = (fx32)0x17A66;
        g_Vehicle.vehicle_[2].position_ = pos;
        g_Vehicle.vehicle_[2].area_ = 4;
    }
    if (g_AreaFlag.check(0xE6) == true) {
        g_Party.getPlayerStatusForPlayerIndex(2).getHaveStatusInfo().getHaveAction().add(0x94, 0, true);
    }
    if (g_AreaFlag.check(0x208) == true) {
        g_Party.getPlayerStatusForPlayerIndex(5).getHaveStatusInfo().getHaveAction().add(0x7E, 0, true);
    }
    if (g_AreaFlag.check(0x231) == true) {
        g_Party.getPlayerStatusForPlayerIndex(1).getHaveStatusInfo().getHaveAction().add(0x10, 0, true);
    }
    if (g_AreaFlag.check(5) == true) {
        g_Story.setDamaVisited(1);
    }

    int fieldChange = 0;
    if (g_Story.isFieldChange(4) == true) {
        fieldChange = 4;
    } else if (g_Story.isFieldChange(3) == true) {
        fieldChange = 3;
    } else if (g_Story.isFieldChange(2) == true) {
        fieldChange = 2;
    } else if (g_Story.isFieldChange(1) == true) {
        fieldChange = 1;
    }
    g_StageInfo.setFieldChange(fieldChange);

    if (g_AreaFlag.check(0x2BC) == true && g_AreaFlag.check(0x2C7) == false) {
        PartyStatusUtility::setApathy(true);
    } else {
        PartyStatusUtility::setApathy(false);
    }
    if (index == 0xAF) {
        PartyStatusUtility::savePartyArray();
    }
}

THUMB void status::Status::setSackWeapon(int index)
{
    dq6::level::FukuroWeapon* pRecord = dq6::level::FukuroWeapon::getRecord(index);
    HaveItemSack& sack = g_Party.haveItemSack_;
    if (pRecord->itemID1) {
        sack.add(pRecord->itemID1);
        if (pRecord->itemID2) {
            sack.add(pRecord->itemID2);
        }
    }
}

THUMB void status::Status::setSackArmor(int index)
{
    dq6::level::FukuroArmor* pRecord = dq6::level::FukuroArmor::getRecord(index);
    HaveItemSack& sack = g_Party.haveItemSack_;
    if (pRecord->itemID1) {
        sack.add(pRecord->itemID1);
        if (pRecord->itemID2) {
            sack.add(pRecord->itemID2);
        }
    }
}

THUMB void status::Status::setSackItem(int index)
{
    dq6::level::FukuroItem* pRecord = dq6::level::FukuroItem::getRecord(index);
    HaveItemSack& sack = g_Party.haveItemSack_;
    if (!pRecord->itemID[0]) {
        return;
    }
    sack.add(pRecord->itemID[0]);
    if (!pRecord->itemID[1]) {
        return;
    }
    sack.add(pRecord->itemID[1]);
    if (!pRecord->itemID[2]) {
        return;
    }
    sack.add(pRecord->itemID[2]);
    if (!pRecord->itemID[3]) {
        return;
    }
    sack.add(pRecord->itemID[3]);
    if (!pRecord->itemID[4]) {
        return;
    }
    sack.add(pRecord->itemID[4]);
    if (!pRecord->itemID[5]) {
        return;
    }
    sack.add(pRecord->itemID[5]);
    if (!pRecord->itemID[6]) {
        return;
    }
    sack.add(pRecord->itemID[6]);
    if (!pRecord->itemID[7]) {
        return;
    }
    sack.add(pRecord->itemID[7]);
    if (!pRecord->itemID[8]) {
        return;
    }
    sack.add(pRecord->itemID[8]);
    if (!pRecord->itemID[9]) {
        return;
    }
    sack.add(pRecord->itemID[9]);
    if (!pRecord->itemID[10]) {
        return;
    }
    sack.add(pRecord->itemID[10]);
    if (!pRecord->itemID[11]) {
        return;
    }
    sack.add(pRecord->itemID[11]);
    if (!pRecord->itemID[12]) {
        return;
    }
    sack.add(pRecord->itemID[12]);
    if (!pRecord->itemID[13]) {
        return;
    }
    sack.add(pRecord->itemID[13]);
    if (!pRecord->itemID[14]) {
        return;
    }
    sack.add(pRecord->itemID[14]);
    if (!pRecord->itemID[15]) {
        return;
    }
    sack.add(pRecord->itemID[15]);
}

#define TOWN_FLAG(byte, bit, flag) \
    if ((char)((pFlag->byte & (1 << (bit))) >> (bit))) { \
        g_AreaFlag.set(flag); \
    }

THUMB void status::Status::setEventFlag(unsigned int index)
{
    dq6::level::EventFlag::setup();
    dq6::level::MapChurch::setup();
    g_AreaFlag.clear();
    for (int i = 0; i <= index; i++) {
        dq6::level::EventFlag* pFlag = dq6::level::EventFlag::getRecord(i);
        if (pFlag->flag[0]) {
            g_AreaFlag.set(pFlag->flag[0]);
        }
        if (pFlag->flag[1]) {
            g_AreaFlag.set(pFlag->flag[1]);
        }
        if (pFlag->flag[2]) {
            g_AreaFlag.set(pFlag->flag[2]);
        }
        if (pFlag->flag[3]) {
            g_AreaFlag.set(pFlag->flag[3]);
        }
        if (pFlag->flag[4]) {
            g_AreaFlag.set(pFlag->flag[4]);
        }
        if (pFlag->flag[5]) {
            g_AreaFlag.set(pFlag->flag[5]);
        }
        if (pFlag->flag[6]) {
            g_AreaFlag.set(pFlag->flag[6]);
        }
        if (pFlag->flag[7]) {
            g_AreaFlag.set(pFlag->flag[7]);
        }
        if (pFlag->flag[8]) {
            g_AreaFlag.set(pFlag->flag[8]);
        }
        if (pFlag->flag[9]) {
            g_AreaFlag.set(pFlag->flag[9]);
        }
        if (pFlag->flag[10]) {
            g_AreaFlag.set(pFlag->flag[10]);
        }
        if (pFlag->flag[11]) {
            g_AreaFlag.set(pFlag->flag[11]);
        }
        if (pFlag->flag[12]) {
            g_AreaFlag.set(pFlag->flag[12]);
        }
        if (pFlag->flag[13]) {
            g_AreaFlag.set(pFlag->flag[13]);
        }
        if (pFlag->flag[14]) {
            g_AreaFlag.set(pFlag->flag[14]);
        }
        if (pFlag->flag[15]) {
            g_AreaFlag.set(pFlag->flag[15]);
        }
        if (pFlag->flag17) {
            g_AreaFlag.set(pFlag->flag17);
        }
    }

    dq6::level::EventFlag* pFlag = dq6::level::EventFlag::getRecord(index);
    if (pFlag->waitFlag[0]) {
        g_AreaFlag.set(pFlag->waitFlag[0]);
    }
    if (pFlag->waitFlag[1]) {
        g_AreaFlag.set(pFlag->waitFlag[1]);
    }
    if (pFlag->waitFlag[2]) {
        g_AreaFlag.set(pFlag->waitFlag[2]);
    }
    if (pFlag->waitFlag[3]) {
        g_AreaFlag.set(pFlag->waitFlag[3]);
    }
    if (pFlag->waitFlag[4]) {
        g_AreaFlag.set(pFlag->waitFlag[4]);
    }
    if (pFlag->waitFlag[5]) {
        g_AreaFlag.set(pFlag->waitFlag[5]);
    }
    TOWN_FLAG(byte_32, 1, 1)
    TOWN_FLAG(byte_32, 2, 2)
    TOWN_FLAG(byte_32, 3, 3)
    TOWN_FLAG(byte_32, 4, 4)
    TOWN_FLAG(byte_32, 5, 5)
    TOWN_FLAG(byte_32, 6, 6)
    TOWN_FLAG(byte_32, 7, 7)
    TOWN_FLAG(byte_33, 0, 8)
    TOWN_FLAG(byte_33, 1, 9)
    TOWN_FLAG(byte_33, 2, 10)
    TOWN_FLAG(byte_33, 3, 11)
    TOWN_FLAG(byte_33, 4, 12)
    TOWN_FLAG(byte_33, 5, 13)
    TOWN_FLAG(byte_33, 6, 14)
    TOWN_FLAG(byte_33, 7, 15)
    TOWN_FLAG(byte_34, 0, 16)
    TOWN_FLAG(byte_34, 1, 17)
    TOWN_FLAG(byte_34, 2, 18)
    TOWN_FLAG(byte_34, 3, 19)
    TOWN_FLAG(byte_32, 0, 20)
    TOWN_FLAG(byte_34, 4, 21)
    TOWN_FLAG(byte_34, 5, 22)
    TOWN_FLAG(byte_34, 6, 23)
    TOWN_FLAG(byte_34, 7, 24)
    TOWN_FLAG(byte_35, 0, 25)
    TOWN_FLAG(byte_35, 1, 26)
    TOWN_FLAG(byte_35, 2, 27)
    TOWN_FLAG(byte_35, 3, 28)
    TOWN_FLAG(byte_35, 4, 29)
    TOWN_FLAG(byte_35, 5, 30)
    TOWN_FLAG(byte_35, 6, 31)
    TOWN_FLAG(byte_35, 7, 32)
    TOWN_FLAG(byte_36, 0, 33)
    TOWN_FLAG(byte_36, 1, 34)
    TOWN_FLAG(byte_36, 2, 35)
    TOWN_FLAG(byte_36, 3, 36)
    TOWN_FLAG(byte_36, 4, 37)
    TOWN_FLAG(byte_36, 5, 38)

    g_StageInfo.returnChurchData_ = pFlag->church;
    g_StageInfo.loadChurchData_ = pFlag->church;
    dq6::level::MapChurch* pChurch = dq6::level::MapChurch::getRecord(pFlag->church);
    int location;
    if (g_Story.isChurchLocationStep1() == 0) {
        location = pChurch->ruraLocation[0];
    } else if (g_Story.isChurchLocationStep2() == 0) {
        location = pChurch->ruraLocation[1];
    } else if (g_Story.isChurchLocationStep3() == 1) {
        location = pChurch->ruraLocation[3];
    } else {
        location = pChurch->ruraLocation[2];
    }
    g_Vehicle.setRuraLocation(location);
    dq6::level::MapChurch::cleanup();
    dq6::level::EventFlag::cleanup();
}

#define EVENT_JOB(byte, shift, job) \
    if ((char)((pJob->level[byte] & (0xF << (shift))) >> (shift))) { \
        info.changeJob((DQ6_PLAYER_JOB)(job), true); \
        if ((char)((pJob->level[byte] & (0xF << (shift))) >> (shift)) > 1) { \
            info.levelupJob((char)((pJob->level[byte] & (0xF << (shift))) >> (shift))); \
        } \
    }

THUMB void status::Status::setEventJob(int playerIndex, int eventJob, int job)
{
    dq6::level::EventJob::setup();
    dq6::level::EventJob* pJob = dq6::level::EventJob::getRecord(eventJob);
    HaveStatusInfo& info = g_Party.getPlayerStatusForPlayerIndex(playerIndex).getHaveStatusInfo();
    info.clearJob();
    EVENT_JOB(0, 0, 1)
    EVENT_JOB(0, 4, 2)
    EVENT_JOB(1, 0, 3)
    EVENT_JOB(1, 4, 4)
    EVENT_JOB(2, 0, 5)
    EVENT_JOB(2, 4, 6)
    EVENT_JOB(3, 0, 7)
    EVENT_JOB(3, 4, 8)
    EVENT_JOB(4, 0, 9)
    EVENT_JOB(4, 4, 10)
    EVENT_JOB(5, 0, 11)
    EVENT_JOB(5, 4, 12)
    EVENT_JOB(6, 0, 13)
    EVENT_JOB(6, 4, 14)
    EVENT_JOB(7, 0, 15)
    EVENT_JOB(7, 4, 16)
    EVENT_JOB(8, 0, 17)
    EVENT_JOB(8, 4, 18)
    info.changeJob((DQ6_PLAYER_JOB)job, false);
    dq6::level::EventJob::cleanup();
}

THUMB void status::Status::setFlagShopIndex(int index)
{
    flagShopIndex = index;
}

THUMB void status::Status::setFlagShopExec()
{
    if (flagShopIndex == -1) {
        return;
    }
    dq6::level::EventList::setup();
    char buff[12];
    dss::memset(buff, 0, sizeof(buff));
    dss::strcpy_s(buff, sizeof(buff), dq6::level::EventList::getRecord(flagShopIndex)->floor);
    dq6::level::EventList::cleanup();
    initialize();
    setEventParty(flagShopIndex);
    flagShopIndex = -1;
}

int g_FlagShopStarted;                              // DQ VI: set by the load menu (ov013)
