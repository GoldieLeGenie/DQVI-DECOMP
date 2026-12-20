#pragma ipa file
#include "ov004/fld/FieldPartyDraw.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short status::PlayerStatus::getIndex()
{
    return haveStatusInfo_.haveStatus_.playerIndex_;
}

fld::FieldPartyDraw::FieldPartyDraw()
{
}

fld::FieldPartyDraw::~FieldPartyDraw()
{
}

// setup calls its inline helpers out of line (their copies follow it in .text)
#pragma dont_inline on
void fld::FieldPartyDraw::setup()
{
    drawNone_ = 0;
    height_ = 0;
    status::PlayerStatus playerStatus;
    int charaIndex;
    status::g_Party.setDisplayMode();
    countReal_ = count_ = status::g_Party.getCount();
    int skip = 0;
    int no = 0;
    if (status::g_Party.isCarriage()) {
        count_ += 2;
        countReal_ = count_;
        for (int i = 0; i < count_; i++) {
            switch (i) {
            case 0:
                playerStatus = status::g_Party.getPlayerStatus(i);
                charaIndex = playerStatus.getHaveStatusInfo().getCharaIndex();
                break;
            case 1:
                charaIndex = 0x12d;
                break;
            case 2:
                charaIndex = 0x12c;
                break;
            default:
                playerStatus = status::g_Party.getPlayerStatus(i - 2);
                charaIndex = playerStatus.getHaveStatusInfo().getCharaIndex();
                break;
            }
            if (charaIndex != 0x12d && charaIndex != 0x12d) {
                if (playerStatus.getHaveStatusInfo().isDeath()) {
                    charaIndex = 0x59;
                }
            }
            if (checkCharaDraw(playerStatus.getIndex()) == false) {
                skip++;
            } else {
                setupChara(no, charaIndex);
                no++;
            }
        }
    } else {
        for (int i = 0; i < count_; i++) {
            playerStatus = status::g_Party.getPlayerStatus(i);
            charaIndex = playerStatus.getHaveStatusInfo().getCharaIndex();
            if (playerStatus.getHaveStatusInfo().isDeath()) {
                charaIndex = 0x59;
            }
            if (checkCharaDraw(playerStatus.getIndex()) == false) {
                skip++;
            } else {
                setupChara(no, charaIndex);
                no++;
            }
        }
    }
    count_ -= skip;
    countReal_ -= skip;
}
#pragma dont_inline reset

void fld::FieldPartyDraw::reload()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].reload();
    }
    SpriteCharacter::reloadShadowTexture();
}

void fld::FieldPartyDraw::setupChara(int index, int charaNo)
{
    char name[0x80];
    charaNo = getDQ6CharaIndex(charaNo);
    charaIndex_[index] = charaNo;
    int charaparam = dq6::level::g_LevelDataUtility.getCharaParamIndex(charaNo);
    if (dq6::level::CharaData::getRecord(charaparam)->width < 0x20) {
        dq6::level::CharaData::getRecord(charaparam)->width = 0x20;
    }
    int height;
    unsigned char width = dq6::level::CharaData::getRecord(charaparam)->width;
    height = dq6::level::CharaData::getRecord(charaparam)->height;
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.pack", charaNo);
    partyCharacter_[index].setup(name, width, height, dq6::level::CharaData::loadSwitch_);
    partyCharacter_[index].setDirection(4);
}

void fld::FieldPartyDraw::cleanup()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].cleanup();
    }
}

void fld::FieldPartyDraw::draw()
{
    SpriteCharacter* tempDraw[PARTY_DRAW_MAX];
    for (int i = 0; i < countReal_; i++) {
        tempDraw[i] = &partyCharacter_[i];
    }
    int no = 0;
    for (int n = 0; n < countReal_; n++) {
        int temp = -1000000;
        for (int i = 0; i < countReal_; i++) {
            if (tempDraw[i] != 0 && temp < depth_[i]) {
                no = i;
                temp = depth_[i];
            }
        }
        partyCharacter_[no].depth_ = 10 - n;
        partyCharacter_[no].draw();
        tempDraw[no] = 0;
    }
}

void fld::FieldPartyDraw::setPosition(int index, dss::Vector2<int> pos)
{
    pos.vy -= height_;
    partyCharacter_[index].setPosition(pos);
}

void fld::FieldPartyDraw::setDepth(int index, int value)
{
    depth_[index] = value;
}

void fld::FieldPartyDraw::setRotate(int index, unsigned int dirIdx)
{
    partyCharacter_[index].setDirection(dirIdx);
}

void fld::FieldPartyDraw::setDrawNone()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setDisplayEnable(false);
    }
}

void fld::FieldPartyDraw::resetDrawCount()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setDisplayEnable(true);
        partyCharacter_[i].setAlpha(0x1f);
    }
}

void fld::FieldPartyDraw::setAnimFlag(int flag)
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setAnimFlag(flag);
    }
}

void fld::FieldPartyDraw::setDrawPartyOne()
{
    for (int i = 1; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(false);
    }
}

void fld::FieldPartyDraw::changePlayerPose(int charaId, int charaIndex)
{
    int index = -1;
    for (int i = 0; i < count_; i++) {
        if (charaId == status::g_Party.getPlayerStatus(i).getIndex()) {
            index = i;
            break;
        }
    }
    if (index >= 0) {
        partyCharacter_[index].cleanup();
        setupChara(index, charaIndex);
    }
}

int fld::FieldPartyDraw::getDQ6CharaIndex(int chara)
{
    bool flag = false;
    switch (chara) {
    case 0xC8:
    case 0xCC:
        if (status::g_Story.isHeroVisible() == false) {
            flag = true;
        }
        break;
    case 0xD4:
        if (status::g_Story.isHassanVisible() == false) {
            flag = true;
        }
        break;
    }
    if (flag == true) {
        if (status::g_StageAttribute.isHiddenCharaAlt2() == true) {
            chara += 2;
        } else if (status::g_StageAttribute.isHiddenCharaAlt1() == true) {
            chara += 1;
        }
    }
    return chara;
}

void fld::FieldPartyDraw::setShadowFlagAll(int flag)
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setShadowFlag(flag);
    }
}

int fld::FieldPartyDraw::checkCharaDraw(int index)
{
    if (index == 0x10) {
        return false;
    }
    if (dq6::level::CharacterInitData::getRecord(index)->getType() == 4 || dq6::level::CharacterInitData::getRecord(index)->getType() == 3) {
        return dq6::level::g_LevelDataUtility.isEnablePictureCharaField(index, g_Global.getFieldType());
    }
    return true;
}

SpriteCharacter* fld::FieldPartyDraw::getBashaDraw()
{
    for (int i = 0; i < count_; i++) {
        if (charaIndex_[i] == 300) {
            return &partyCharacter_[i];
        }
    }
    return 0;
}
