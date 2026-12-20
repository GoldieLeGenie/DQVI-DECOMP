#pragma ipa file
// PartyTalk.cpp, part 2 (0x0207e200-0x0207efc0), after the setPartyTalkData gap (build/wip/PartyTalk.cpp).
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

void cmn::PartyTalk::setPartyTalkMessage()
{
    int hero = status::g_Party.getSortIndex(1);
    talkData_.mesCount_ = 1;
    talkData_.mesSoundIndex_[0] = 0x30;
    talkData_.record_ = 0;
    if (g_Global.getMapNameId() == 0x270 && !g_AreaFlag.check(0x2cf)) {
        if (status::g_Party.getPlayerStatus(0).getHaveStatusInfo().haveStatus_.playerIndex_ == 1) {
            talkData_.message_[0] = 0xc40ba;
        } else {
            talkData_.message_[0] = 0xc40bc;
        }
        return;
    }
    if (hero == -1) {
        talkData_.message_[0] = 0xc40bc;
        return;
    }
    if (status::g_Party.getPlayerStatus(hero).getHaveStatusInfo().isDeath() == true ||
        status::g_Party.isInsideCarriage(hero) == true) {
        talkData_.message_[0] = 0xc40bc;
        return;
    }
    int alive = 0;
    int npc = 0;
    for (int i = 0; i < carriageOutCount_; i++) {
        status::HaveStatusInfo& info = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
        int playerIndex = info.getHaveStatus().getPlayerIndex();
        if (playerIndex == 10 || playerIndex == 0x12) {
            continue;
        }
        if (info.getHaveStatus().isBattleNpc() == false && info.getHaveStatus().isNoBattleNpc() == false) {
            if (!info.isDeath()) {
                alive++;
            }
        } else if (dq6::level::g_LevelDataUtility.isNpcDrawMap(playerIndex) == 1) {
            npc = 1;
        }
    }
    if (alive <= 1 && npc == 0) {
        talkData_.message_[0] = 0xc40ba;
        return;
    }
    getPartyTalk();
}

int cmn::PartyTalk::getOpenYesNoFlag()
{
    int flag = openYesNoFlag_;
    openYesNoFlag_ = 0;
    return flag;
}

static inline bool isMonsterTalked(int flag, int index)
{
    if (flag & (1 << (index - 0x17))) {
        return true;
    }
    return false;
}

void cmn::PartyTalk::getPartyTalk()
{
    int count = floorRecordCount_;
    if (count != 0) {
        if (lastRecordNo_ == -1) {
            lastRecordNo_ = floorRecord_[count - 1].recordNo_;
        }
        int number[4] = {0, 0, 0, 0};
        for (int i = 0; i < 4; i++) {
            number[i] = 0;
        }
        for (int i = 0; i < count; i++) {
            number[floorRecord_[i].count_]++;
        }
        if (count != number[3]) {
            int level = 0;
            for (int i = 0; i < 4; i++) {
                if (number[i] != 0) {
                    level = i;
                    break;
                }
            }
            int list[FLOOR_RECORD_COUNT_MAX] = {-1};
            for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
                list[i] = -1;
            }
            int chapter = floorRecord_[0].floor_;
            int num = 0;
            setupData((CHAPTER_DATA)chapter);
            for (int j = 0; j < number[level]; j++) {
                if (chapter != floorRecord_[j].floor_) {
                    cleanupData((CHAPTER_DATA)chapter);
                    chapter = floorRecord_[j].floor_;
                    setupData((CHAPTER_DATA)chapter);
                }
                if (getPartytalkRecord((CHAPTER_DATA)chapter, floorRecord_[j].recordNo_)->getPriority() != 0) {
                    list[num] = j;
                    num++;
                }
            }
            cleanupData((CHAPTER_DATA)chapter);
            int select;
            if (num != 0) {
                select = list[DssRand::rand(num)];
                if (num > 1) {
                    while (lastRecordNo_ == floorRecord_[select].recordNo_) {
                        select = list[DssRand::rand(num)];
                    }
                }
            } else {
                select = DssRand::rand(number[level]);
                if (number[level] > 1) {
                    while (lastRecordNo_ == floorRecord_[select].recordNo_) {
                        select = DssRand::rand(number[level]);
                    }
                }
            }
            int floor = floorRecord_[select].floor_;
            int recordNo = floorRecord_[select].recordNo_;
            setupData((CHAPTER_DATA)floor);
            setPickMessage(floor, recordNo);
            setPartyTalkFlag(floor, recordNo);
            cleanupData((CHAPTER_DATA)floor);
            return;
        }
    }
    initializeTalkData();
    int talk = 0;
    int monster[4] = {-1};
    for (int i = 0; i < 4; i++) {
        monster[i] = -1;
    }
    int monsterCount = 0;
    for (int i = 0; i < carriageOutCount_; i++) {
        status::HaveStatusInfo& info = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
        int playerIndex = info.getHaveStatus().getPlayerIndex();
        if (info.haveStatus_.playerType_ == status::HaveStatus::TYPE_FRIENDMONSTER && playerIndex != 8 &&
            playerIndex != 9 && !info.isDeath()) {
            if (isMonsterTalked(monsterTalkFlag_, playerIndex) == false) {
                talk = 1;
                monster[monsterCount] = playerIndex;
                monsterCount++;
            }
        }
    }
    if (talk == 1) {
        int select = DssRand::rand(monsterCount);
        dq6::level::PartytalkMonster::setup();
        int num = dq6::level::PartytalkMonster::getArraySize();
        int record = 0;
        for (int i = 0; i < num; i++) {
            if (monster[select] == dq6::level::PartytalkMonster::getRecord(i)->getMonster()) {
                record = i + DssRand::rand(4);
                break;
            }
        }
        if (!status::g_StageAttribute.isEncount()) {
            record += 0x1c;
        }
        talkData_.mesSoundIndex_[0] = getPlayerVoice(monster[select]);
        talkData_.message_[0] = dq6::level::PartytalkMonster::getRecord(record)->getMessage();
        talkData_.mesCount_ = 1;
        talkData_.record_ = 2;
        setRecordNo(record);
        monsterTalkFlag_ |= 1 << (monster[select] - 0x17);
        dq6::level::PartytalkMonster::cleanup();
        return;
    }
    int type = 1;
    int message;
    if (!g_AreaFlag.check(0x33) && g_Global.areaNo_ == 1) {
        message = 0x7a317;
    } else if (status::g_Party.isCarriageEnableOnGame() == true) {
        message = 0xc40c0;
        type = 3;
        talkData_.mesSoundIndex_[0] = 0x32;
    } else {
        message = 0xc40be;
    }
    talkData_.message_[0] = message;
    talkData_.mesCount_ = 1;
    talkData_.record_ = type;
}

void cmn::PartyTalk::setPickMessage(int chapter, int recordNo)
{
    PARTY_TALK_RECORD* talk = getPartytalkRecord((CHAPTER_DATA)chapter, recordNo);
    setRecordNo(recordNo);
    int count = 0;
    int format = talk->format;
    unsigned long value = talk->conductValue;
    switch (talk->getConduct()) {
    case 8:
        if (g_AreaFlag.check(value) == true) {
            count = format % 10;
        }
        break;
    case 9:
        if (g_AreaFlag.check(value) == false) {
            count = format % 10;
        }
        break;
    case 10:
        if (checkHaveItem(value) == 1) {
            count = format % 10;
        }
        break;
    case 11:
        if (checkHaveItem(value) == 0) {
            count = format % 10;
        }
        break;
    case 12: {
        int index = status::g_Party.getSortIndex(value);
        if (index < carriageOutCount_ && index != -1 &&
            !status::g_Party.getPlayerStatus(index).getHaveStatusInfo().isDeath()) {
            count = format % 10;
        }
        break;
    }
    }
    setMessageData(chapter, recordNo, count);
    if (talk->getVoicePattern() != 0) {
        setVoicePattern(talk->getVoicePattern(), talk->voice);
    }
    int slot = talk->getSoundSlot();
    if (slot != 0) {
        talkData_.mesSoundIndex_[slot - 1] = 0x30;
    }
    lastRecordNo_ = recordNo;
}

void cmn::PartyTalk::setMessageData(int chapter, int recordNo, int count)
{
    PARTY_TALK_RECORD* talk = getPartytalkRecord((CHAPTER_DATA)chapter, recordNo);
    int format = talk->format % 1000;
    int message = talk->message;
    if (talk->getConduct() == 7) {
        int count0 = format / 100;
        int rest = format % 100;
        int count1 = rest / 10;
        int count2 = rest % 10;
        int total = 0;
        talkData_.yesnoCount_[0] = count0;
        for (int i = 0; i < count0; i++) {
            talkData_.message_[total + i] = message + i;
        }
        total += count0;
        message += count0;
        talkData_.yesnoCount_[1] = count1;
        for (int i = 0; i < count1; i++) {
            talkData_.message_[total + i] = message + i;
        }
        total += count1;
        message += count1;
        talkData_.yesnoCount_[2] = count2;
        for (int i = 0; i < count2; i++) {
            talkData_.message_[total + i] = message + i;
        }
        talkData_.mesCount_ = total + count2;
        talkData_.record_ = 4;
    } else {
        int rest = format % 100;
        int count0 = rest / 10;
        for (int i = 0; i < count0; i++) {
            talkData_.message_[i] = message + i;
        }
        if (count0 == 0) {
            count = rest % 10;
        }
        for (int i = 0; i < count; i++) {
            talkData_.message_[count0 + i] = message + count0 + i;
        }
        talkData_.mesCount_ = count0 + count;
        talkData_.record_ = 0;
    }
    if (talk->getConduct() == 0xd) {
        talkData_.record_ = 5;
    }
    int mesCount = talkData_.mesCount_;
    int voice = getPlayerVoice(
        status::g_Party.getPlayerStatusForPlayerIndex(talk->alivePC).getHaveStatusInfo().haveStatus_.playerIndex_);
    for (int i = 0; i < mesCount; i++) {
        talkData_.mesSoundIndex_[i] = voice;
    }
}

int cmn::PartyTalk::checkPriority(int type, int value)
{
    int result = 0;
    switch (type) {
    case 1:
        if (isPreMessageNo(value) != -1) {
            result = 1;
        }
        break;
    case 2:
        if (value == prevItem_) {
            result = 1;
        }
        break;
    case 3:
        if (value == useItem_) {
            result = 1;
        }
        break;
    case 4: {
        int count = addPlayerCount_;
        for (int i = 0; i < count; i++) {
            if (value == player_[i]) {
                result = 1;
                break;
            }
        }
        break;
    }
    case 5:
        if (value == treasureUid_) {
            result = 1;
        }
        break;
    case 6:
        result = status::g_BattleResult.isPlayerDemolition();
        break;
    case 8:
        result = status::g_BattleResult.isDemolitionPartyTalk();
        if (g_Global.getMapNameId() == 0x32c) {
            result = 1;
        }
        break;
    case 9:
        result = intoFloor_;
        break;
    }
    return result;
}

int cmn::PartyTalk::checkCondition(int type, int value)
{
    int result = 0;
    switch (type) {
    case 1:
        if (g_AreaFlag.check(value) == true) {
            result = 1;
        }
        break;
    case 2:
        if (g_AreaFlag.check(value) == false) {
            result = 1;
        }
        break;
    case 3:
        if (g_LocalFlag.check(value) == true) {
            result = 1;
        }
        break;
    case 4:
        if (g_LocalFlag.check(value) == false) {
            result = 1;
        }
        break;
    case 5:
        if (g_GlobalFlag.check(value) == true) {
            result = 1;
        }
        break;
    case 6:
        if (g_GlobalFlag.check(value) == false) {
            result = 1;
        }
        break;
    case 7:
        if (checkHaveItem(value) == 0) {
            result = 1;
        }
        break;
    case 8:
        result = checkHaveItem(value);
        break;
    case 9: {
        int index = status::g_Party.getSortIndex(value);
        if (index != -1 && index < carriageOutCount_ &&
            !status::g_Party.getPlayerStatus(index).getHaveStatusInfo().isDeath()) {
            result = 1;
        }
        break;
    }
    case 10: {
        int index = status::g_Party.getSortIndex(value);
        result = 1;
        if (index != -1 && index < carriageOutCount_) {
            result = status::g_Party.getPlayerStatus(index).getHaveStatusInfo().isDeath();
        }
        break;
    }
    case 11:
        if (status::g_Party.getSortIndex(value) == 0) {
            result = 1;
        }
        break;
    case 12:
        if (value == lastExit_) {
            result = 1;
        }
        break;
    }
    return result;
}

int cmn::PartyTalk::checkHaveItem(int itemID)
{
    status::g_Party.setBattleModeAndCarriage();
    int result = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().haveItem_.isItem(itemID)) {
            result = 1;
            break;
        }
    }
    if (result == 0) {
        result = status::g_Party.haveItemSack_.isItem(itemID);
    }
    status::g_Party.setPlayerMode();
    return result;
}

void cmn::PartyTalk::setVoicePattern(int pattern, int playerIndex)
{
    int voice = getPlayerVoice(playerIndex);
    switch (pattern) {
    case 1:
    case 2:
    case 3:
    case 4:
        talkData_.mesSoundIndex_[pattern - 1] = voice;
        break;
    case 5:
        talkData_.mesSoundIndex_[1] = voice;
        talkData_.mesSoundIndex_[3] = voice;
        break;
    case 6:
        talkData_.mesSoundIndex_[1] = voice;
        talkData_.mesSoundIndex_[2] = voice;
        break;
    case 7:
        talkData_.mesSoundIndex_[2] = voice;
        talkData_.mesSoundIndex_[4] = voice;
        break;
    case 8:
        talkData_.mesSoundIndex_[2] = voice;
        talkData_.mesSoundIndex_[3] = voice;
        break;
    }
}

void cmn::PartyTalk::setPartyTalkFlag(int chapter, int recordNo)
{
    PARTY_TALK_RECORD* talk = getPartytalkRecord((CHAPTER_DATA)chapter, recordNo);
    unsigned long value = talk->conductValue;
    switch (talk->getConduct()) {
    case 1:
        g_AreaFlag.set(value);
        break;
    case 2:
        g_AreaFlag.remove(value);
        break;
    case 3:
        g_LocalFlag.set(value);
        break;
    case 4:
        g_LocalFlag.remove(value);
        break;
    case 5:
        g_GlobalFlag.set(value);
        break;
    case 6:
        g_GlobalFlag.remove(value);
        break;
    }
}

int cmn::PartyTalk::getPlayerVoice(int playerIndex)
{
    int i;
    int num;
    int chara = dq6::level::CharacterInitData::getRecord(playerIndex)->CGNumber;
    num = dq6::level::CharaData::binary_.record_;
    for (i = 0; i < num; i++) {
        dq6::level::CharaData* data = dq6::level::CharaData::getRecord(i);
        if (chara == data->index) {
            switch (data->getVoice()) {
            case 1:
                return 0x31;
            case 2:
                return 0x32;
            case 3:
                return 0x33;
            }
        }
    }
    return 0x30;
}

int cmn::PartyTalk::setupData(CHAPTER_DATA chapter)
{
    switch (chapter) {
    case CHAPTER_DATA_1:
        dq6::level::PartyTalkChapter1::setup();
        dq6::level::PartyTalkChapter1Index::setup();
        return dq6::level::PartyTalkChapter1Index::getArraySize();
    case CHAPTER_DATA_2:
        dq6::level::PartyTalkChapter2::setup();
        dq6::level::PartyTalkChapter2Index::setup();
        return dq6::level::PartyTalkChapter2Index::getArraySize();
    case CHAPTER_DATA_3:
        dq6::level::PartyTalkChapter3::setup();
        dq6::level::PartyTalkChapter3Index::setup();
        return dq6::level::PartyTalkChapter3Index::getArraySize();
    case CHAPTER_DATA_4:
        dq6::level::PartyTalkChapter4::setup();
        dq6::level::PartyTalkChapter4Index::setup();
        return dq6::level::PartyTalkChapter4Index::getArraySize();
    case CHAPTER_DATA_ENDING:
        dq6::level::PartyTalkChapterEnding::setup();
        dq6::level::PartyTalkChapterEndingIndex::setup();
        return dq6::level::PartyTalkChapterEndingIndex::getArraySize();
    }
    return 0;
}

void cmn::PartyTalk::cleanupData(CHAPTER_DATA chapter)
{
    switch (chapter) {
    case CHAPTER_DATA_1:
        dq6::level::PartyTalkChapter1::cleanup();
        dq6::level::PartyTalkChapter1Index::cleanup();
        break;
    case CHAPTER_DATA_2:
        dq6::level::PartyTalkChapter2::cleanup();
        dq6::level::PartyTalkChapter2Index::cleanup();
        break;
    case CHAPTER_DATA_3:
        dq6::level::PartyTalkChapter3::cleanup();
        dq6::level::PartyTalkChapter3Index::cleanup();
        break;
    case CHAPTER_DATA_4:
        dq6::level::PartyTalkChapter4::cleanup();
        dq6::level::PartyTalkChapter4Index::cleanup();
        break;
    case CHAPTER_DATA_ENDING:
        dq6::level::PartyTalkChapterEnding::cleanup();
        dq6::level::PartyTalkChapterEndingIndex::cleanup();
        break;
    }
}

cmn::PARTY_TALK_RECORD* cmn::PartyTalk::getPartytalkRecord(CHAPTER_DATA chapter, int index)
{
    switch (chapter) {
    case CHAPTER_DATA_1:
        return (PARTY_TALK_RECORD*)dq6::level::PartyTalkChapter1::getRecord(index);
    case CHAPTER_DATA_2:
        return (PARTY_TALK_RECORD*)dq6::level::PartyTalkChapter2::getRecord(index);
    case CHAPTER_DATA_3:
        return (PARTY_TALK_RECORD*)dq6::level::PartyTalkChapter3::getRecord(index);
    case CHAPTER_DATA_4:
        return (PARTY_TALK_RECORD*)dq6::level::PartyTalkChapter4::getRecord(index);
    case CHAPTER_DATA_ENDING:
        return (PARTY_TALK_RECORD*)dq6::level::PartyTalkChapterEnding::getRecord(index);
    }
    return 0;
}

cmn::PARTY_TALK_INDEX* cmn::PartyTalk::getPartytalkRecordIndex(CHAPTER_DATA chapter, int index)
{
    switch (chapter) {
    case CHAPTER_DATA_1:
        return (PARTY_TALK_INDEX*)dq6::level::PartyTalkChapter1Index::getRecord(index);
    case CHAPTER_DATA_2:
        return (PARTY_TALK_INDEX*)dq6::level::PartyTalkChapter2Index::getRecord(index);
    case CHAPTER_DATA_3:
        return (PARTY_TALK_INDEX*)dq6::level::PartyTalkChapter3Index::getRecord(index);
    case CHAPTER_DATA_4:
        return (PARTY_TALK_INDEX*)dq6::level::PartyTalkChapter4Index::getRecord(index);
    case CHAPTER_DATA_ENDING:
        return (PARTY_TALK_INDEX*)dq6::level::PartyTalkChapterEndingIndex::getRecord(index);
    }
    return 0;
}

int cmn::PartyTalk::checkDisableShowMessage(int message, int chapter)
{
    if (((message >= 0x9c4e6 && message <= 0x9c4f3) || message == 0x918a0 || message == 0x918a5 ||
         message == 0x918a7) &&
        chapter == 3) {
        return 1;
    }
    return 0;
}
