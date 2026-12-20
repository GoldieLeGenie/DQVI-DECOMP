#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/leveldata/MirrorImage.hpp"
#include "ov001/leveldata/MirrorRect.hpp"
#include "main/global/Global.hpp"
#include "main/status/GameFlag.hpp"

#pragma thumb on

inline dq6::level::MirrorImage* dq6::level::MirrorImage::getRecord(int index)
{
    return (MirrorImage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::MirrorRect* dq6::level::MirrorRect::getRecord(int index)
{
    return (MirrorRect*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

// DQ VI TownCharacterManager: 0x108-byte characters from 0x04
struct MirrorCharaEntry {
    unsigned char data[0x108];
};

struct MirrorCharaManagerView {
    int count;
    MirrorCharaEntry chara_[32];
};

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return (twn::TownCharacterBase&)((MirrorCharaManagerView*)this)->chara_[index];
}

inline short twn::TownPlayerManager::getPartyCharaIndex(int index)
{
    return *(short*)((char*)this + 0x1530 + index * 2);
}

// DQ VI TownPlayerManager layout (header still has the DQ V one)
static inline int getPartyCount(twn::TownPlayerManager& player)
{
    return *(int*)((char*)&player + 0x151C);
}

// DQ VI TownPlayerManager: party characters at 0x9C
struct MirrorPlayerView {
    unsigned char playerManagerBase_[0x9C];
    DisplayCharacter partyCharacter_[8];        // 0x09C
    unsigned char partyDrawTailAndPlayer_[0x1A34 - 0x149C];
    twn::TownPartyAction partyAction_;          // 0x1A34
};

twn::TownStageMirror::TownStageMirror()
{
    enable_ = 0;
}

twn::TownStageMirror::~TownStageMirror()
{
}

void twn::TownStageMirror::setup()
{
    dq6::level::MirrorRect::setup();
    dq6::level::MirrorImage::setup();
    setupMirrorRect();
    if (rectCount_ == 0) {
        dq6::level::MirrorRect::cleanup();
        dq6::level::MirrorImage::cleanup();
        enable_ = 0;
    } else {
        enable_ = 1;
        charaCount_ = 0;
    }
}

void twn::TownStageMirror::resetMirrorCharacter()
{
    if (enable_ == 0) {
        return;
    }
    for (int i = 0; i < charaCount_; i++) {
        if (chara_[i].party != 0) {
            TownCharacterManager::getSingleton()->cleanup(chara_[i].chara);
        }
    }
    int party = 0;
    for (int i = 0; i < charaCount_; i++) {
        if (chara_[i].party != 0) {
            chara_[i].index = TownPlayerManager::getSingleton().getPartyCharaIndex(party);
            setPartyMirrorImage(i);
            party++;
        }
    }
}

void twn::TownStageMirror::setupMirrorParty()
{
    if (enable_ == 0) {
        return;
    }
    int count = getPartyCount(TownPlayerManager::getSingleton());
    for (int i = 0; i < count; i++) {
        if (TownPlayerManager::getSingleton().getPartyCharaIndex(i) == 0) {
            return;
        }
        chara_[charaCount_].party = 1;
        chara_[charaCount_].index = TownPlayerManager::getSingleton().getPartyCharaIndex(i);
        setPartyMirrorImage(charaCount_);
        charaCount_++;
    }
}

void twn::TownStageMirror::addPlyaerMirrorImage(int index)
{
    chara_[charaCount_].party = 1;
    chara_[charaCount_].index = index;
    setPartyMirrorImage(charaCount_);
    charaCount_++;
}

void twn::TownStageMirror::setPartyMirrorImage(int index)
{
    TOWN_CHARACTER chara;
    MIRROR_CHARACTER* mirror = &chara_[index];
    mirror->rect = -1;
    chara.charaIndex = mirror->index;
    for (unsigned int i = 0; i < dq6::level::MirrorImage::binary_.getRecordCount(); i++) {
        if (chara.charaIndex == dq6::level::MirrorImage::getRecord(i)->charaIndex) {
            chara.charaIndex = dq6::level::MirrorImage::getRecord(i)->mirrorIndex;
            break;
        }
    }
    mirror->chara = TownCharacterManager::getSingleton()->setup(chara);
    TownCharacterManager::getSingleton()->setCollFlag(mirror->chara, 0);
}

void twn::TownStageMirror::setupMirrorRect()
{
    rectCount_ = 0;
    for (unsigned int i = 0; i < dq6::level::MirrorRect::binary_.getRecordCount(); i++) {
        if (g_Global.nextMapNameId == dq6::level::MirrorRect::getRecord(i)->mapNameId) {
            if (dq6::level::MirrorRect::getRecord(i)->areaFlag == 0
                || !g_AreaFlag.check(dq6::level::MirrorRect::getRecord(i)->areaFlag)) {
                rect_[rectCount_] = i;
                rectCount_++;
            }
        }
    }
}

void twn::TownStageMirror::setupMirrorCharacter(int index)
{
    TOWN_CHARACTER chara;
    MIRROR_CHARACTER* mirror = &chara_[charaCount_];
    mirror->party = 0;
    mirror->rect = -1;
    chara.charaIndex = TownCharacterManager::getSingleton()->getCharaIndex(index);
    for (unsigned int i = 0; i < dq6::level::MirrorImage::binary_.getRecordCount(); i++) {
        if (chara.charaIndex == dq6::level::MirrorImage::getRecord(i)->charaIndex) {
            chara.charaIndex = dq6::level::MirrorImage::getRecord(i)->mirrorIndex;
            break;
        }
    }
    mirror->chara = TownCharacterManager::getSingleton()->setup(chara);
    TownCharacterManager::getSingleton()->setCollFlag(mirror->chara, 0);
    mirror->index = index;
    charaCount_++;
}

int twn::TownStageMirror::isMirrorCharacterShow(int index)
{
    int no;
    for (int i = 0; i < charaCount_; i++) {
        if (index == chara_[i].index) {
            no = i;
        }
    }
    int chara = chara_[no].chara;
    return TownCharacterManager::getSingleton()->getCharacterData(chara).TownCharacterBase::isDisplay();
}

void twn::TownStageMirror::cleanup()
{
    if (enable_ != 0) {
        dq6::level::MirrorImage::cleanup();
        dq6::level::MirrorRect::cleanup();
    }
}

void twn::TownStageMirror::execute()
{
    if (enable_ == 0) {
        return;
    }
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    MirrorPlayerView& player = (MirrorPlayerView&)TownPlayerManager::getSingleton();
    dss::Fix32Vector3 pos[MIRROR_CHARACTER_MAX];
    int frame[MIRROR_CHARACTER_MAX];
    int rot[MIRROR_CHARACTER_MAX];

    int party = 0;
    for (int i = 0; i < charaCount_; i++) {
        if (chara_[i].party != 0) {
            pos[i] = player.partyAction_.getMemberPos(party);
            // partyCharacter_[party].anmIndex_, the offset form gives the ROM induction variables
            frame[i] = *(int*)((char*)&player + 0x1B8 + party * 0x280);
            rot[i] = ((DisplayCharacter*)((char*)&player + 0x9C + party * 0x280))->getRotate();
            party++;
        } else {
            pos[i] = manager->getPosition(chara_[i].index);
            frame[i] = manager->getCharacterData(i).getCurrentFrame();
            rot[i] = manager->getDirection(i);
        }
    }

    for (int i = 0; i < charaCount_; i++) {
        chara_[i].rect = -1;
        manager->setDisplay(chara_[i].chara, 0);
        for (int j = 0; j < rectCount_; j++) {
            int rect = rect_[j];
            if (pos[i].vx.value >= dq6::level::MirrorRect::getRecord(rect)->left
                && pos[i].vx.value <= dq6::level::MirrorRect::getRecord(rect)->right
                && pos[i].vz.value >= -dq6::level::MirrorRect::getRecord(rect)->top
                && pos[i].vz.value <= -dq6::level::MirrorRect::getRecord(rect)->bottom) {
                chara_[i].rect = rect;
                manager->setDisplay(chara_[i].chara, 1);
                manager->setCollFlag(chara_[i].chara, 0);
                manager->getCharacterData(chara_[i].chara).setMotionLock(1);
            }
        }
    }

    for (int i = 0; i < charaCount_; i++) {
        if (chara_[i].rect >= 0) {
            dss::Fix32Vector3 mirrorPos = pos[i];
            mirrorPos.vz.value = -dq6::level::MirrorRect::getRecord(chara_[i].rect)->mirrorZ * 2 - mirrorPos.vz.value;
            manager->setPosition(chara_[i].chara, mirrorPos);
            manager->setRotate(chara_[i].chara, rot[i]);
            manager->getCharacterData(chara_[i].chara).setCurrentFrame(frame[i]);
        }
    }
}
