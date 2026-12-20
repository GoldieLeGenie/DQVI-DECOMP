#pragma ipa file
#include "ov001/town/TownContestManager.hpp"
#include "ov001/leveldata/DresserBonusEquipment.hpp"
#include "ov001/leveldata/DresserEntryList.hpp"
#include "ov001/leveldata/DresserGalleryMessage.hpp"
#include "main/leveldata/DresserRankList.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/status/ContestData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

inline dq6::level::DresserRankList* dq6::level::DresserRankList::getRecord(int index)
{
    return (DresserRankList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::DresserEntryList* dq6::level::DresserEntryList::getRecord(int index)
{
    return (DresserEntryList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::DresserGalleryMessage* dq6::level::DresserGalleryMessage::getRecord(int index)
{
    return (DresserGalleryMessage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::DresserBonusEquipment* dq6::level::DresserBonusEquipment::getRecord(int index)
{
    return (DresserBonusEquipment*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

twn::TownContestManager::TownContestManager()
{
}

twn::TownContestManager::~TownContestManager()
{
}

twn::TownContestManager& twn::TownContestManager::getSingleton()
{
    static TownContestManager s_instance;
    return s_instance;
}

void twn::TownContestManager::setContestPlayer(int playerIndex)
{
    judgement_.setPlayerIndex(playerIndex);
    setAdjudicator();
}

int twn::TownContestManager::getContestPlayer()
{
    return status::g_ContestData.contestPlayer_;
}

void twn::TownContestManager::setupContestCharacter(int entry)
{
    if (entry == 1) {
        status::g_ContestData.otherContestMacro_ = DssRand::rand(7) + 1;
    }
    status::g_ContestData.entry_ = entry;
    character_.setupCharacter(entry);
    judgement_.setPlayerIndex(0);
    setAdjudicator();
    character_.setupRandomJudge(getContestLimitation(false));
}

int twn::TownContestManager::getAdjudicator()
{
    return status::g_ContestData.adjudicator_;
}

int twn::TownContestManager::getAdjudicatorMessage(int index)
{
    return status::g_ContestData.adjudicatorMessage_[index];
}

int twn::TownContestManager::getAdjudicatorMessageCount()
{
    return status::g_ContestData.adjudicatorMessageCount_;
}

int twn::TownContestManager::getContestRank()
{
    return status::g_Story.getContestRank();
}

int twn::TownContestManager::getContestLimitation(bool entry)
{
    dq6::level::DresserRankList::setup();
    int rank = getContestRank();
    if (entry == false && status::g_ContestData.entry_ == 1) {
        rank = getOtherContestMacro();
    }
    int limitation = (signed char)(dq6::level::DresserRankList::getRecord(rank)->limitation & 3);
    dq6::level::DresserRankList::cleanup();
    return limitation;
}

bool twn::TownContestManager::isWinner(int index)
{
    if (judgement_.isPlayerWin() == 1) {
        if (index == 4) {
            return true;
        }
        return false;
    }
    if (index == judgement_.getWinnerNpc()) {
        return true;
    }
    return false;
}

int twn::TownContestManager::getWinnerNo()
{
    if (judgement_.isPlayerWin() == 1) {
        return 4;
    }
    return judgement_.getWinnerNpc();
}

int twn::TownContestManager::getWinnerPoint()
{
    if (judgement_.isPlayerWin() == 1) {
        return judgement_.getPlayerPoint(true);
    }
    return judgement_.getNpcPoint();
}

int twn::TownContestManager::getContestPrize()
{
    dq6::level::DresserRankList::setup();
    dq6::level::DresserRankList* record;
    if (status::g_ContestData.entry_ == 1) {
        record = dq6::level::DresserRankList::getRecord(getOtherContestMacro());
    } else {
        record = dq6::level::DresserRankList::getRecord(getContestRank());
    }
    int prize = record->item;
    dq6::level::DresserRankList::cleanup();
    return prize;
}

int twn::TownContestManager::getOtherContestMacro()
{
    return status::g_ContestData.otherContestMacro_;
}

void twn::TownContestManager::setAdjudicator()
{
    status::g_ContestData.setupJudge();
    int adjudicator = 0;
    switch (getContestLimitation(false)) {
    case 0:
        if (DssRand::rand(2) == 0) {
            adjudicator = 1;
        }
        break;
    case 1:
    case 2:
        adjudicator = 2;
        break;
    case 3:
        adjudicator = 3;
        break;
    }
    status::g_ContestData.adjudicator_ = adjudicator;
    setAdjudicatorMessage();
}

void twn::TownContestManager::setAdjudicatorMessage()
{
    int message[5] = {0};
    int count = 0;
    for (int i = 0; i < 5; i++) {
        message[i] = 0;
    }
    switch (status::g_ContestData.adjudicator_) {
    case 0:
        switch (DssRand::rand(4)) {
        case 0:
            count = 2;
            message[0] = 0x12233;
            message[1] = 0x12234;
            break;
        case 1:
            count = 1;
            message[0] = 0x12236;
            break;
        case 2:
            count = 2;
            message[0] = 0x12238;
            message[1] = 0x12239;
            break;
        case 3:
            count = 2;
            message[0] = 0x1223b;
            message[1] = 0x1223c;
            break;
        }
        break;
    case 1:
        if (getContestPlayer() != 0) {
            if (judgement_.isPlayerWin() == 0 && judgement_.isEquipTie() == 1) {
                count = 2;
                message[0] = 0x1224a;
                message[1] = 0x1224b;
            }
            if (count == 0 && judgement_.isEquipPlatinum() == 1) {
                count = 3;
                message[0] = 0x1224d;
                message[1] = 0x1224e;
                message[2] = 0x1224f;
            }
            if (count == 0 && judgement_.getPlayerPoint(false) != 0) {
                int equipCount = judgement_.getBonusEquipCount();
                count = 2;
                message[0] = 0x12251;
                message[1] = 0x12252;
                if (equipCount == 3) {
                    message[2] = 0x12253;
                    count++;
                }
                if (equipCount == 4) {
                    count++;
                    message[2] = 0x12254;
                }
                message[count] = 0x12255;
                count++;
                if (judgement_.isPlayerWin() == 0) {
                    message[count] = 0x12256;
                    count++;
                }
            }
        }
        if (count == 0) {
            switch (DssRand::rand(4)) {
            case 0:
                count = 2;
                message[0] = 0x1223f;
                message[1] = 0x12240;
                break;
            case 1:
                count = 2;
                message[0] = 0x12242;
                message[1] = 0x12243;
                break;
            case 2:
                count = 2;
                message[0] = 0x12245;
                message[1] = 0x12246;
                break;
            case 3:
                count = 1;
                message[0] = 0x12248;
                break;
            }
        }
        break;
    case 2:
        if (getContestLimitation(false) == 1) {
            if (DssRand::rand(2) == 1) {
                message[0] = 0x1225c;
                message[1] = 0x1225d;
            } else {
                message[0] = 0x1225f;
                message[1] = 0x12260;
            }
        } else {
            if (DssRand::rand(2) == 1) {
                message[0] = 0x12266;
                message[1] = 0x12267;
            } else {
                message[0] = 0x12269;
                message[1] = 0x1226a;
            }
        }
        count = 2;
        break;
    case 3:
        count = 1;
        message[0] = 0x1226f;
        break;
    }
    for (int i = 0; i < count; i++) {
        status::g_ContestData.adjudicatorMessage_[i] = message[i];
    }
    status::g_ContestData.adjudicatorMessageCount_ = count;
}

twn::TownContestCharacter::TownContestCharacter()
{
}

twn::TownContestCharacter::~TownContestCharacter()
{
}

void twn::TownContestCharacter::setupCharacter(int entry)
{
    dq6::level::DresserEntryList::setup();
    status::g_ContestData.setupCharacter();
    char used[4] = {0};
    for (int i = 0; i < 4; i++) {
        used[i] = 0;
    }
    setupCharacterCgNo(entry, used);
    setupCharacterName(used);
    dq6::level::DresserEntryList::cleanup();
}

int twn::TownContestCharacter::getCgNo(int index)
{
    return status::g_ContestData.character_[index].cgNo_;
}

int twn::TownContestCharacter::getNameNo(int index)
{
    return status::g_ContestData.character_[index].nameNo_;
}

int twn::TownContestCharacter::getMessageNo(int index)
{
    return status::g_ContestData.character_[index].messageNo_;
}

void twn::TownContestCharacter::setupCharacterCgNo(int entry, char* used)
{
    int rank = status::g_Story.getContestRank();
    if (entry == 1) {
        rank = status::g_ContestData.otherContestMacro_;
    }
    int count = 0;
    int recordCount = dq6::level::DresserEntryList::binary_.record_;
    int list[15] = {0};
    for (int i = 0; i < 15; i++) {
        list[i] = 0;
    }
    for (int i = 0; i < recordCount; i++) {
        dq6::level::DresserEntryList* record = dq6::level::DresserEntryList::getRecord(i);
        int id = 0;
        switch (rank) {
        case 1:
            if ((signed char)(record->rank & 0x1) == 1) {
                id = i;
            }
            break;
        case 2:
            if ((signed char)((record->rank & 0x2) >> 1) == 1) {
                id = i;
            }
            break;
        case 3:
            if ((signed char)((record->rank & 0x4) >> 2) == 1) {
                id = i;
            }
            break;
        case 4:
            if ((signed char)((record->rank & 0x8) >> 3) == 1) {
                id = i;
            }
            break;
        case 5:
            if ((signed char)((record->rank & 0x10) >> 4) == 1) {
                id = i;
            }
            break;
        case 6:
            if ((signed char)((record->rank & 0x20) >> 5) == 1) {
                id = i;
            }
            break;
        case 7:
            if ((signed char)((record->rank & 0x40) >> 6) == 1) {
                id = i;
            }
            break;
        case 8:
            if ((signed char)((record->rank & 0x80) >> 7) == 1) {
                id = i;
            }
            break;
        }
        if (id != 0) {
            list[count] = id;
            count++;
        }
    }
    dq6::level::DresserGalleryMessage::setup();
    status::ContestData::Character* character = status::g_ContestData.character_;
    for (int i = 0; i < 4; i++) {
        int index = DssRand::rand(count);
        int* p = &list[index];
        character->cgNo_ = dq6::level::DresserEntryList::getRecord(list[index])->cgNo;
        setupCharacterMessage(i, list[index]);
        used[i] = list[index];
        for (; index < count - 1; index++) {
            *p = p[1];
            p++;
        }
        count--;
        character++;
    }
    dq6::level::DresserGalleryMessage::cleanup();
}

void twn::TownContestCharacter::setupCharacterName(char* used)
{
    status::ContestData::Character* character = status::g_ContestData.character_;
    for (int i = 0; i < 4; i++) {
        char* entry = &used[i];
        bool found;
        do {
            found = false;
            int name = DssRand::rand(8);
            int type = (signed char)((dq6::level::DresserEntryList::getRecord(*entry)->message[1] & 0x18) >> 3);
            if (type == 1) {
                name += 8;
            }
            if (type == 2) {
                name += 16;
            }
            for (int j = 0; j < 4; j++) {
                if (name == status::g_ContestData.character_[j].nameNo_) {
                    found = true;
                    break;
                }
            }
            if (found == false) {
                character->nameNo_ = name;
            }
        } while (found != false);
        character++;
    }
}

void twn::TownContestCharacter::setupCharacterMessage(int index, int entry)
{
    int list[11] = {0};
    for (int i = 0; i < 11; i++) {
        list[i] = 0;
    }
    int count = 0;
    dq6::level::DresserEntryList* record = dq6::level::DresserEntryList::getRecord(entry);
    if ((signed char)(record->message[0] & 0x1)) {
        list[count] = 1;
        count++;
    }
    if ((signed char)((record->message[0] & 0x2) >> 1)) {
        list[count] = 2;
        count++;
    }
    if ((signed char)((record->message[0] & 0x4) >> 2)) {
        list[count] = 3;
        count++;
    }
    if ((signed char)((record->message[0] & 0x8) >> 3)) {
        list[count] = 4;
        count++;
    }
    if ((signed char)((record->message[0] & 0x10) >> 4)) {
        list[count] = 5;
        count++;
    }
    if ((signed char)((record->message[0] & 0x20) >> 5)) {
        list[count] = 6;
        count++;
    }
    if ((signed char)((record->message[0] & 0x40) >> 6)) {
        list[count] = 7;
        count++;
    }
    if ((signed char)((record->message[0] & 0x80) >> 7)) {
        list[count] = 8;
        count++;
    }
    if ((signed char)(record->message[1] & 0x1)) {
        list[count] = 9;
        count++;
    }
    if ((signed char)((record->message[1] & 0x2) >> 1)) {
        list[count] = 10;
        count++;
    }
    if ((signed char)((record->message[1] & 0x4) >> 2)) {
        list[count] = 11;
        count++;
    }
    status::g_ContestData.character_[index].messageNo_ =
        dq6::level::DresserGalleryMessage::getRecord(list[DssRand::rand(count)])->messageNo;
}

void twn::TownContestCharacter::setupRandomJudge(int limitation)
{
    switch (limitation) {
    case 0:
        status::g_ContestData.randomJudgeCgNo_ = 0x23;
        status::g_ContestData.setRandomJudgeMessageNo(true, 0x12183);
        status::g_ContestData.setRandomJudgeMessageNo(false, 0x12184);
        break;
    case 1:
    case 2:
        status::g_ContestData.randomJudgeCgNo_ = 0x63;
        status::g_ContestData.setRandomJudgeMessageNo(true, 0x12186);
        status::g_ContestData.setRandomJudgeMessageNo(false, 0x12187);
        break;
    case 3:
        status::g_ContestData.randomJudgeCgNo_ = 0x1ac;
        status::g_ContestData.setRandomJudgeMessageNo(true, 0x12189);
        status::g_ContestData.setRandomJudgeMessageNo(false, 0);
        break;
    }
}

int twn::TownContestCharacter::getRandomJudgeCgNo()
{
    return status::g_ContestData.randomJudgeCgNo_;
}

int twn::TownContestCharacter::getRandomJudgeMessage(bool flag)
{
    if (flag) {
        return status::g_ContestData.randomJudgeMessageNo_[0];
    }
    return status::g_ContestData.randomJudgeMessageNo_[1];
}

twn::TownContestJudgement::TownContestJudgement()
{
}

twn::TownContestJudgement::~TownContestJudgement()
{
}

void twn::TownContestJudgement::setPlayerIndex(int playerIndex)
{
    status::g_ContestData.setupJudgement();
    status::g_ContestData.contestPlayer_ = playerIndex;
    checkEquipPoint();
}

int twn::TownContestJudgement::getPlayerPoint(bool bonus)
{
    dq6::level::DresserBonusEquipment::setup();
    int point = dq6::level::DresserBonusEquipment::getRecord(status::g_ContestData.bonusEquipIndex_)->point;
    dq6::level::DresserBonusEquipment::cleanup();
    if (bonus == true) {
        point += status::g_Party.getPlayerStatusForPlayerIndex(status::g_ContestData.contestPlayer_).haveStatusInfo_.getCool(0);
    }
    return point;
}

int twn::TownContestJudgement::getNpcPoint()
{
    return status::g_ContestData.npcPoint_;
}

int twn::TownContestJudgement::isPlayerWin()
{
    return status::g_ContestData.playerWin_;
}

int twn::TownContestJudgement::getWinnerNpc()
{
    return status::g_ContestData.winnerNpc_;
}

int twn::TownContestJudgement::getBonusEquip(int index)
{
    return status::g_ContestData.bonusEquip_[index];
}

int twn::TownContestJudgement::getBonusEquipCount()
{
    dq6::level::DresserBonusEquipment::setup();
    int count = (signed char)(dq6::level::DresserBonusEquipment::getRecord(status::g_ContestData.bonusEquipIndex_)->equipCount & 7);
    dq6::level::DresserBonusEquipment::cleanup();
    return count;
}

int twn::TownContestJudgement::getBonusPoint()
{
    dq6::level::DresserBonusEquipment::setup();
    int point = dq6::level::DresserBonusEquipment::getRecord(status::g_ContestData.bonusEquipIndex_)->point;
    dq6::level::DresserBonusEquipment::cleanup();
    return point;
}

int twn::TownContestJudgement::isEquipTie()
{
    return status::g_Party.getPlayerStatusForPlayerIndex(status::g_ContestData.contestPlayer_).haveStatusInfo_.haveEquipment_.isEquipment(0xc7);
}

bool twn::TownContestJudgement::isEquipPlatinum()
{
    status::PlayerStatus& player = status::g_Party.getPlayerStatusForPlayerIndex(status::g_ContestData.contestPlayer_);
    status::HaveEquipment& equip = player.haveStatusInfo_.haveEquipment_;
    if (equip.isEquipment(0x14) == 0) {
        return false;
    }
    if (equip.isEquipment(0x7a) == 0) {
        return false;
    }
    if (equip.isEquipment(0x9c) == 0) {
        return false;
    }
    if (equip.isEquipment(0xb7) != 0) {
        return true;
    }
    return false;
}

void twn::TownContestJudgement::checkEquipPoint()
{
    dq6::level::DresserBonusEquipment::setup();
    dq6::level::DresserRankList::setup();
    int playerIndex = status::g_ContestData.contestPlayer_;
    if (playerIndex == 0) {
        status::g_ContestData.winnerNpc_ = DssRand::rand(4);
        int rank = status::g_Story.getContestRank();
        if (status::g_ContestData.entry_ == 1) {
            rank = status::g_ContestData.otherContestMacro_;
        }
        dq6::level::DresserRankList* rankRecord = dq6::level::DresserRankList::getRecord(rank);
        int minPoint = rankRecord->minPoint;
        status::g_ContestData.npcPoint_ = minPoint + DssRand::rand(rankRecord->maxPoint - minPoint);
        dq6::level::DresserRankList::cleanup();
        dq6::level::DresserBonusEquipment::cleanup();
        return;
    }
    int rank = status::g_Story.getContestRank();
    unsigned int mode = status::g_Party.getAccessMode();
    status::g_Party.setPlayerMode();
    status::PlayerStatus& player = status::g_Party.getPlayerStatusForPlayerIndex(playerIndex);
    status::HaveEquipment& equip = player.haveStatusInfo_.haveEquipment_;
    int recordCount = dq6::level::DresserBonusEquipment::binary_.record_;
    int bestIndex = 0;
    int bestPoint = 0;
    for (int i = 0; i < recordCount; i++) {
        dq6::level::DresserBonusEquipment* record = dq6::level::DresserBonusEquipment::getRecord(i);
        if ((signed char)(record->equipCount & 7) == 0) {
            continue;
        }
        if (record->equip[0] != 0 && equip.isEquipment(record->equip[0]) == 0) {
            continue;
        }
        if (record->equip[1] != 0 && equip.isEquipment(record->equip[1]) == 0) {
            continue;
        }
        if (record->equip[2] != 0 && equip.isEquipment(record->equip[2]) == 0) {
            continue;
        }
        if (record->equip[3] != 0 && equip.isEquipment(record->equip[3]) == 0) {
            continue;
        }
        if (record->equip[4] != 0 && equip.isEquipment(record->equip[4]) == 0) {
            continue;
        }
        if (bestPoint < record->point) {
            bestPoint = record->point;
            bestIndex = i;
        }
    }
    status::g_ContestData.bonusEquipIndex_ = bestIndex;
    if (bestIndex != 0) {
        int count = 0;
        dq6::level::DresserBonusEquipment* record = dq6::level::DresserBonusEquipment::getRecord(bestIndex);
        if (record->equip[0] != 0) {
            status::g_ContestData.bonusEquip_[count] = record->equip[0];
            count++;
        }
        if (record->equip[1] != 0) {
            status::g_ContestData.bonusEquip_[count] = record->equip[1];
            count++;
        }
        if (record->equip[2] != 0) {
            status::g_ContestData.bonusEquip_[count] = record->equip[2];
            count++;
        }
        if (record->equip[3] != 0) {
            status::g_ContestData.bonusEquip_[count] = record->equip[3];
            count++;
        }
        if (record->equip[4] != 0) {
            status::g_ContestData.bonusEquip_[count] = record->equip[4];
        }
    }
    int minPoint = dq6::level::DresserRankList::getRecord(rank)->minPoint;
    int point = dq6::level::DresserBonusEquipment::getRecord(bestIndex)->point;
    if (point + status::g_Party.getPlayerStatusForPlayerIndex(playerIndex).haveStatusInfo_.getCool(0) >= minPoint) {
        status::g_ContestData.playerWin_ = 1;
    } else {
        status::g_ContestData.winnerNpc_ = DssRand::rand(4);
        status::g_ContestData.npcPoint_ = minPoint + DssRand::rand(dq6::level::DresserRankList::getRecord(rank)->maxPoint - minPoint);
    }
    dq6::level::DresserRankList::cleanup();
    dq6::level::DresserBonusEquipment::cleanup();
    status::g_Party.setAccessMode(mode);
}
