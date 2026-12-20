#pragma ipa file
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

fld::FieldPlayerDoku& fld::FieldPlayerDoku::getSingleton()
{
    static FieldPlayerDoku fieldPlayerDoku;
    return fieldPlayerDoku;
}

void fld::FieldPlayerDoku::setup()
{
    WalkEffect::setup();
    topStride_ = 0x10;
    partyStride_ = 0xd;
    walkInfo_ = 0;
}

bool fld::FieldPlayerDoku::checkBarrier()
{
    return false;
}

bool fld::FieldPlayerDoku::checkPoison()
{
    return blockAttr_ == 10;
}

void fld::FieldPlayerDoku::setPartyMemberColor(int index, dq6::WalkEffectType type)
{
    unsigned int mode = status::g_Party.getAccessMode();
    unsigned short rgb = FieldPlayerManager::getSingleton().getDamageColor(type);
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();
    int temp = 0;
    for (int i = 0; i < count; i++) {
        if (index == status::g_Party.getPlayerIndex(i)) {
            temp = i;
            break;
        }
    }
    if (status::g_Party.carriage_ == true && temp > 0) {
        temp += 2;
    }
    FieldPlayerManager::getSingleton().setMemberColor(temp, rgb);
    if (isPlaySe() == true) {
        nextSe_ = 0;
        if (type == 1) {
            SoundManager::playSe(0x13b, 0);
        }
        seCounter_ = 0;
    } else {
        setNextSe(type);
    }
    status::g_Party.setAccessMode(mode);
}

void fld::FieldPlayerDoku::setWalkInfo(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    walkInfo_ = 1;
    nowPos_ = nowPos;
    nextPos_ = nextPos;
}

void fld::FieldPlayerDoku::checkEffect()
{
    if (walkInfo_ == 1) {
        checkWalk(nowPos_, nextPos_);
    }
    walkInfo_ = 0;
}

void fld::FieldPlayerDoku::setBlockAttr(int blockAttr)
{
    blockAttr_ = blockAttr;
}

void fld::FieldPlayerDoku::clearMove()
{
    walkInfo_ = 0;
    nextPos_ = nowPos_;
}
