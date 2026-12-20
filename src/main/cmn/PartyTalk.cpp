#pragma ipa file
#include "main/cmn/PartyTalk.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/PartyTalkChapter1.hpp"
#include "main/leveldata/PartyTalkChapter1Index.hpp"
#include "main/leveldata/PartyTalkChapter2.hpp"
#include "main/leveldata/PartyTalkChapter2Index.hpp"
#include "main/leveldata/PartyTalkChapter3.hpp"
#include "main/leveldata/PartyTalkChapter3Index.hpp"
#include "main/leveldata/PartyTalkChapter4.hpp"
#include "main/leveldata/PartyTalkChapter4Index.hpp"
#include "main/leveldata/PartyTalkChapterEnding.hpp"
#include "main/leveldata/PartyTalkChapterEndingIndex.hpp"
#include "main/leveldata/PartytalkMonster.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

#define LEVEL_GET_RECORD(T) \
    inline void* dq6::level::T::getRecord(int index) \
    { \
        return binary_.getRecord(index, addr_, filename_, loadSwitch_); \
    } \
    inline unsigned int dq6::level::T::getArraySize() \
    { \
        return binary_.record_; \
    }

LEVEL_GET_RECORD(PartyTalkChapter1)
LEVEL_GET_RECORD(PartyTalkChapter1Index)
LEVEL_GET_RECORD(PartyTalkChapter2)
LEVEL_GET_RECORD(PartyTalkChapter2Index)
LEVEL_GET_RECORD(PartyTalkChapter3)
LEVEL_GET_RECORD(PartyTalkChapter3Index)
LEVEL_GET_RECORD(PartyTalkChapter4)
LEVEL_GET_RECORD(PartyTalkChapter4Index)
LEVEL_GET_RECORD(PartyTalkChapterEnding)
LEVEL_GET_RECORD(PartyTalkChapterEndingIndex)

inline dq6::level::PartytalkMonster* dq6::level::PartytalkMonster::getRecord(int index)
{
    return (PartytalkMonster*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::PartytalkMonster::getArraySize()
{
    return binary_.record_;
}

inline unsigned long dq6::level::PartytalkMonster::getMessage()
{
    return message;
}

inline char dq6::level::PartytalkMonster::getMonster()
{
    return monster;
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int dq6::level::CharaData::getVoice()
{
    return (voiceFlag & 6) >> 1;
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus()
{
    return haveStatus_;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline bool status::HaveStatus::isNoBattleNpc() const
{
    return playerType_ == TYPE_NOBATTLENPC;
}

inline bool status::HaveStatus::isBattleNpc() const
{
    int flag = (playerType_ == TYPE_BATTLENPC || playerType_ == TYPE_CALLBACKMONSTER);
    if (flag) {
        return true;
    }
    return false;
}

inline int status::BattleResult::isPlayerDemolition()
{
    return playerDemolition_;
}

inline int status::BattleResult::isDemolitionPartyTalk()
{
    return demolitionPartyTalk_;
}

cmn::PartyTalk::PartyTalk()
{
    monsterTalkFlag_ = 0;
    initialize();
}

cmn::PartyTalk::~PartyTalk()
{
}

cmn::PartyTalk& cmn::PartyTalk::getSingleton()
{
    static PartyTalk instance;
    return instance;
}

void cmn::PartyTalk::initialize()
{
    PartyTalkData::initialize();
    openYesNoFlag_ = 0;
    carriageOutCount_ = 0;
    lastRecordNo_ = -1;
    monsterTalkFlag_ = 0;
    for (int i = 0; i < CHAPTER_DATA_MAX; i++) {
        floorIndex_[i].start = 0;
        floorIndex_[i].end = 0;
    }
}

void cmn::PartyTalk::setFloorDataIndex()
{
    for (int i = 0; i < CHAPTER_DATA_MAX; i++) {
        floorIndex_[i].start = 0;
        floorIndex_[i].end = 0;
    }
    int chapter = 0;
    int story = status::g_Story.chapter_;
    if (story == 1) {
        return;
    }
    int last = CHAPTER_DATA_ENDING;
    int mapId = g_Global.getMapNameId();
    if (utl::PartUtility::isFieldPart() == 1) {
        mapId = g_Global.getFieldMapId();
    }
    if (story == 6) {
        chapter = CHAPTER_DATA_ENDING;
        last = CHAPTER_DATA_MAX;
    }
    for (; chapter < last; chapter++) {
        int count = setupData((CHAPTER_DATA)chapter);
        for (int i = 0; i < count; i++) {
            PARTY_TALK_INDEX* index = getPartytalkRecordIndex((CHAPTER_DATA)chapter, i);
            if (mapId == index->getFloor()) {
                floorIndex_[chapter].start = index->getOffset();
                floorIndex_[chapter].end = floorIndex_[chapter].start + index->getSize();
                break;
            }
        }
        cleanupData((CHAPTER_DATA)chapter);
    }
    initializeFloorRecordData(-1);
    lastRecordNo_ = -1;
    monsterTalkFlag_ = 0;
}

static inline int getStoryChapter()
{
    return status::g_Story.chapter_;
}

void cmn::PartyTalk::setPartyTalkData()
{
    status::g_Party.setDisplayMode();
    carriageOutCount_ = status::g_Party.getCarriageOutCount();
    int chapter = 0;
    int last = CHAPTER_DATA_ENDING;
    int story = getStoryChapter();
    if (story == 6) {
        chapter = last;
        last = CHAPTER_DATA_MAX;
    }
    for (; chapter < last; chapter++) {
        setupData((CHAPTER_DATA)chapter);
        int count = 0;
        int flag[FLOOR_RECORD_COUNT_MAX] = {0};
        for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
            flag[i] = 0;
        }
        int record[FLOOR_RECORD_COUNT_MAX] = {0};
        for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
            record[i] = 0;
        }
        int used[FLOOR_RECORD_COUNT_MAX] = {0};
        for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
            used[i] = 0;
        }
        for (int no = floorIndex_[chapter].start; no < floorIndex_[chapter].end; no++) {
            PARTY_TALK_RECORD* talk = getPartytalkRecord((CHAPTER_DATA)chapter, no);
            if (talk->getDelete() == 1) {
                continue;
            }
            if (talk->flagOn != 0 && !g_AreaFlag.check(talk->flagOn)) {
                continue;
            }
            if (talk->flagOff != 0 && g_AreaFlag.check(talk->flagOff) == true) {
                continue;
            }
            if (talk->getPriority() != 0 && !checkPriority(talk->getPriority(), talk->priorityValue)) {
                continue;
            }
            if (talk->getCondition1() != 0) {
                if (!checkCondition(talk->getCondition1(), talk->value1)) {
                    continue;
                }
                if (talk->getCondition2() != 0 && !checkCondition(talk->getCondition2(), talk->value2)) {
                    continue;
                }
            }
            if (talk->alivePC != 0) {
                int alive = 0;
                for (int i = 0; i < carriageOutCount_; i++) {
                    status::HaveStatusInfo& info = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
                    int playerIndex = info.getHaveStatus().getPlayerIndex();
                    if (playerIndex == talk->alivePC) {
                        if (!info.isDeath() || info.haveStatus_.playerType_ == status::HaveStatus::TYPE_NOBATTLENPC) {
                            alive = 1;
                            break;
                        }
                    }
                }
                if (alive == 0) {
                    continue;
                }
            }
            if (talk->message == 0) {
                continue;
            }
            if (checkDisableShowMessage(talk->message, story) == 1) {
                continue;
            }
            flag[count] = talk->getPriority() != 0 ? 1 : 0;
            record[count] = no;
            count++;
        }
        int number[FLOOR_RECORD_COUNT_MAX] = {0};
        for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
            number[i] = 0;
        }
        int recordCount = floorRecordCount_;
        for (int i = 0; i < count; i++) {
            for (int j = 0; j < recordCount; j++) {
                if (record[i] == floorRecord_[j].recordNo_) {
                    used[i] = floorRecord_[j].count_;
                    break;
                }
            }
        }
        initializeFloorRecordData(chapter);
        for (int i = 0; i < count; i++) {
            setFloorRecordData(record[i], used[i], chapter, flag[i]);
        }
        cleanupData((CHAPTER_DATA)chapter);
    }
    sortFloorRecord();
}
