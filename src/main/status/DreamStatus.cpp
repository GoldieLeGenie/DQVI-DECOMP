#include "main/status/DreamStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/leveldata/DreamActorList.hpp"
#include "main/leveldata/DreamResultList.hpp"
#include "main/dss/DssUtils.hpp"

#pragma always_inline off

using dq6::level::DreamActorList;
using dq6::level::DreamResultList;

inline DreamActorList* DreamActorList::getRecord(int index)
{
    return (DreamActorList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline DreamResultList* DreamResultList::getRecord(int index)
{
    return (DreamResultList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

template <> inline unsigned char dss::max<unsigned char>(unsigned char a, unsigned char b)
{
    return (a > b) ? a : b;
}

template <> inline unsigned char dss::min<unsigned char>(unsigned char a, unsigned char b)
{
    return (a < b) ? a : b;
}

template <> inline unsigned char dss::clamp<unsigned char>(unsigned char a, unsigned char b, unsigned char c)
{
    return min(max(a, b), c);
}

template <> inline unsigned short dss::max<unsigned short>(unsigned short a, unsigned short b)
{
    return (a > b) ? a : b;
}

template <> inline unsigned short dss::min<unsigned short>(unsigned short a, unsigned short b)
{
    return (a < b) ? a : b;
}

template <> inline unsigned short dss::clamp<unsigned short>(unsigned short a, unsigned short b, unsigned short c)
{
    return min(max(a, b), c);
}

status::DreamStatus status::g_DreamStatus;

THUMB __declspec(noinline) status::DreamBase::DreamBase()
{
}

THUMB __declspec(noinline) status::DreamBase::~DreamBase()
{
}

THUMB void status::DreamBase::initialize()
{
    isDream_ = 0;
    uniqueId_ = 0;
    actor_ = 0;
    hobby_ = 0;
    disposition_ = 0;
    occupation_ = 0;
    speechStyle_ = 0;
    place_ = 0;
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        message_[i] = 0;
    }
    for (int i = 0; i < AUTHOR_SIZE; i++) {
        author_[i] = 0;
    }
}

THUMB void status::DreamBase::setDreamAuthor(char* author)
{
    for (int i = 0; i < AUTHOR_SIZE; i++) {
        author_[i] = 0;
    }
    dss::strcpy_s(author_, AUTHOR_SIZE, author);
}

THUMB void status::DreamBase::setDreamMessage(char* message)
{
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        message_[i] = 0;
    }
    dss::strcpy_s(message_, MESSAGE_SIZE, message);
}

THUMB status::DreamStatus::DreamStatus()
{
}

THUMB status::DreamStatus::~DreamStatus()
{
}

THUMB void status::DreamStatus::initialize()
{
    playerDream_.initialize();
    for (int i = 0; i < DREAM_MAX; i++) {
        dream_[i].initialize();
    }
    saveDream_.initialize();
    for (int i = 0; i < ACTOR_MAX; i++) {
        characterFlag_[i] = 0;
    }
    for (int i = 0; i < PLACE_MAX; i++) {
        placeFlag_[i] = 0;
    }
    success_ = 0;
    receiveDream_.isDream_ = 0;
    receiveDream_.uniqueId_ = 0;
    receiveDream_.dreamParam_[0] = 0;
    receiveDream_.dreamParam_[1] = 0;
    receiveDream_.dreamParam_[2] = 0;
    receiveDream_.dreamParam_[3] = 0;
    receiveDream_.dreamParam_[4] = 0;
    receiveDream_.dreamParam_[5] = 0;
    for (int i = 0; i < DreamBase::MESSAGE_SIZE; i++) {
        receiveDream_.message_[i] = 0;
    }
    for (int i = 0; i < DreamBase::AUTHOR_SIZE; i++) {
        receiveDream_.author_[i] = 0;
    }
    setDreamCharacterFlag();
    setDreamPlaceFlag();
    surechigaiAllCount_ = 0;
    surechigaiSendCount_ = 0;
    surechigaiCount_ = 0;
    admissionMessage_ = 0;
    oldNumerator_ = 0;
    oldDenominator_ = 0;
}

THUMB void status::DreamStatus::deleteOthersDream(int index)
{
    dream_[index].initialize();
    for (int i = 0; i < DREAM_MAX - 1; i++) {
        if (dream_[i].isDream_ == 0) {
            for (; i < DREAM_MAX - 1; i++) {
                dream_[i] = dream_[i + 1];
            }
            dream_[DREAM_MAX - 1].initialize();
            return;
        }
    }
}

THUMB int status::DreamStatus::getExistDream(unsigned int id)
{
    for (int i = 0; i < DREAM_MAX; i++) {
        if (dream_[i].isDream_ == 1 && id == dream_[i].uniqueId_) {
            return i;
        }
    }
    return -1;
}

THUMB int status::DreamStatus::getDreamCount()
{
    int count = 0;
    for (int i = 0; i < DREAM_MAX; i++) {
        if (dream_[i].isDream_ == 1) {
            count++;
        }
    }
    return count;
}

THUMB int status::DreamStatus::getBlankDreamNo()
{
    for (int i = 0; i < DREAM_MAX; i++) {
        if (dream_[i].isDream_ == 0) {
            return i;
        }
    }
    return -1;
}

THUMB void status::DreamStatus::saveDream()
{
    saveDream_ = playerDream_;
}

THUMB void status::DreamStatus::recoveryDream()
{
    playerDream_ = saveDream_;
}

THUMB void status::DreamStatus::resetSaveDream()
{
    saveDream_.initialize();
}

THUMB void status::DreamStatus::setSuccessDream(DREAM_DATA* data, bool flag)
{
    success_ = flag;
    if (data == 0) {
        return;
    }
    dss::memcpy(&receiveDream_, data, sizeof(DreamBase));
    int index = getExistDream(receiveDream_.uniqueId_);
    if (index == -1) {
        index = getBlankDreamNo();
        if (index == -1) {
            return;
        }
    }
    DreamBase* dream = &dream_[index];
    dream_[index].isDream_ = 1;
    dream->uniqueId_ = receiveDream_.uniqueId_;
    dream->setDreamAuthor(receiveDream_.author_);
    dream->actor_ = receiveDream_.dreamParam_[0];
    dream->hobby_ = receiveDream_.dreamParam_[1];
    dream->disposition_ = receiveDream_.dreamParam_[2];
    dream->occupation_ = receiveDream_.dreamParam_[3];
    dream->speechStyle_ = receiveDream_.dreamParam_[4];
    dream->place_ = receiveDream_.dreamParam_[5];
    dream->setDreamMessage(receiveDream_.message_);
    characterFlag_[receiveDream_.dreamParam_[0] - 1] = 1;
    surechigaiCount_++;
    surechigaiCount_ = dss::clamp<unsigned char>(surechigaiCount_, 0, 3);
    surechigaiAllCount_++;
    surechigaiAllCount_ = dss::clamp<unsigned short>(surechigaiAllCount_, 0, 999);
    surechigaiSendCount_++;
    surechigaiSendCount_ = dss::clamp<unsigned short>(surechigaiSendCount_, 0, 999);
    g_AreaFlag.remove(0x39e);
    if (surechigaiAllCount_ == 3) {
        g_AreaFlag.set(0x39d);
    }
    if (surechigaiCount_ == 3) {
        g_AreaFlag.remove(0x3a0);
        oldNumerator_ = 0;
    }
}

THUMB void status::DreamStatus::setDreamCharacterFlag()
{
    DreamActorList::setup();
    int count = getDreamCount();
    for (int i = 0; i < ACTOR_MAX; i++) {
        if (characterFlag_[i] == 1) {
            continue;
        }
        switch (DreamActorList::getRecord(i + 1)->openDreamCount) {
        case 1:
            characterFlag_[i] = checkDreamFlagOpen(i + 1);
            break;
        case 2:
            if (count >= 5) {
                characterFlag_[i] = checkDreamFlagOpen(i + 1);
            }
            break;
        case 3:
            if (count >= 10) {
                characterFlag_[i] = checkDreamFlagOpen(i + 1);
            }
            break;
        case 4:
            if (count >= 15) {
                characterFlag_[i] = checkDreamFlagOpen(i + 1);
            }
            break;
        }
    }
    DreamActorList::cleanup();
}

THUMB void status::DreamStatus::setDreamPlaceFlag()
{
    DreamResultList::setup();
    for (int i = 0; i < PLACE_MAX; i++) {
        if (placeFlag_[i] != 1 && DreamResultList::getRecord(i + 1)->condition == 0) {
            placeFlag_[i] = 1;
        }
    }
    DreamResultList::cleanup();
}

THUMB int status::DreamStatus::checkDreamFlagOpen(int index)
{
    DreamActorList* record = DreamActorList::getRecord(index);
    switch (record->openType) {
    case 0:
        return 1;
    case 1:
        return PartyStatusUtility::isExistPlayer(record->playerIndex);
    case 3:
        break;
    }
    return 0;
}

THUMB void status::DreamStatus::setSurechigaiCount(unsigned char count)
{
    surechigaiCount_ = count;
    surechigaiCount_ = dss::clamp<unsigned char>(surechigaiCount_, 0, 3);
}

THUMB void status::DreamStatus::setSurechigaiAllCount(unsigned short count)
{
    surechigaiAllCount_ = count;
    surechigaiAllCount_ = dss::clamp<unsigned short>(surechigaiAllCount_, 0, 999);
}

THUMB void status::DreamStatus::setSurechigaiSendCount(unsigned short count)
{
    surechigaiSendCount_ = count;
    surechigaiSendCount_ = dss::clamp<unsigned short>(surechigaiSendCount_, 0, 999);
}

THUMB void status::DreamStatus::setOldDenominator(unsigned short count)
{
    oldDenominator_ = count;
    oldDenominator_ = dss::clamp<unsigned short>(oldDenominator_, 0, 999);
}
