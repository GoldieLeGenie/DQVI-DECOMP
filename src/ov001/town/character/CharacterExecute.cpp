#include "ov001/town/character/CharacterExecute.hpp"

#pragma thumb on

twn::CharacterMoveToPoint twn::CharacterExecute::moveToPoint_;
twn::CharacterMoveRandom twn::CharacterExecute::moveRandom_;
twn::CharacterMoveJump twn::CharacterExecute::moveJump_;
twn::CharacterMoveWithObject twn::CharacterExecute::moveWithObject_;
twn::CharacterMovePassive twn::CharacterExecute::movePassive_;
twn::CharacterRotEndless twn::CharacterExecute::rotEndless_;
twn::CharacterRotNormal twn::CharacterExecute::rotNormal_;
twn::CharacterMoveEndless twn::CharacterExecute::moveEndless_;

// unreferenced (dead-stripped by the linker): they only give mwcc's object list the ROM .bss order
char unusedCharacterExecute0[8];
char unusedCharacterExecute1[8];

void twn::CharacterExecute::initialize()
{
    move_ = NULL;
    offsetPos_ = NULL;
    rot_ = NULL;
}

void twn::CharacterExecute::execute(TownCharacterData* data)
{
    if (offsetPos_ != NULL) {
        offsetPos_->execute(data);
        if (offsetPos_->isEnd(data) == true) {
            cleanupOffsetPos(data);
        }
    }
    if (rot_ != NULL) {
        rot_->execute(data);
        if (rot_->isEnd(data) == true) {
            cleanupRot(data);
        }
    }
}

void twn::CharacterExecute::setMove(CharacterMoveBase* move)
{
    move_ = move;
}

void twn::CharacterExecute::cleanupMove(TownCharacterData* data)
{
    if (move_ != NULL) {
        move_->cleanup(data);
    }
    move_ = NULL;
}

void twn::CharacterExecute::setOffsetPos(CharacterOffsetPosBase* offsetPos)
{
    offsetPos_ = offsetPos;
}

void twn::CharacterExecute::cleanupOffsetPos(TownCharacterData* data)
{
    if (offsetPos_ != NULL) {
        offsetPos_->cleanup(data);
    }
    offsetPos_ = NULL;
}

void twn::CharacterExecute::setRot(CharacterRotBase* rot)
{
    rot_ = rot;
}

void twn::CharacterExecute::cleanupRot(TownCharacterData* data)
{
    if (rot_ != NULL) {
        rot_->cleanup(data);
    }
    rot_ = NULL;
}

bool twn::CharacterExecute::isMove(TownCharacterData* data)
{
    if (move_ == NULL) {
        return false;
    }
    return move_->isMove(data);
}

bool twn::CharacterExecute::isHitPlayer(TownCharacterData* data)
{
    if (move_ == NULL) {
        return false;
    }
    return move_->isHitPlayer(data);
}

void twn::CharacterExecute::moveExecute(TownCharacterData* data)
{
    if (move_ != NULL) {
        move_->moveExecute(data);
    }
}

void twn::CharacterExecute::moveUpdate(TownCharacterData* data)
{
    if (move_ != NULL) {
        move_->moveUpdate(data);
        if (move_->isEnd(data) == true) {
            move_->cleanup(data);
            move_ = NULL;
        }
    }
}

void twn::CharacterExecute::settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no)
{
    if (move_ != NULL) {
        move_->settingToCharaColl(data, type, len, no);
    }
}

void twn::CharacterExecute::setMoveToPoint(TownCharacterData* data)
{
    cleanupMove(data);
    setMove(&moveToPoint_);
    moveToPoint_.setMoveToPoint(data);
}

void twn::CharacterExecute::setMoveToParty(TownCharacterData* data)
{
    moveToPoint_.setMoveToParty(data);
}

void twn::CharacterExecute::setMoveRandom(dss::Fix32Vector3 min, dss::Fix32Vector3 max, dss::Fix32 speed, TownCharacterData* data)
{
    cleanupMove(data);
    setMove(&moveRandom_);
    moveRandom_.setMoveRandom(min, max, speed, data);
}

void twn::CharacterExecute::setMoveJump(dss::Fix32Vector3 target, int frame, TownCharacterData* data)
{
    cleanupMove(data);
    setMove(&moveJump_);
    moveJump_.setJumpMove(target, frame, data);
}

void twn::CharacterExecute::setMoveWithObject(int uid, dss::Fix32Vector3& offset, int type, TownCharacterData* data)
{
    if (uid != 0) {
        cleanupMove(data);
        setMove(&moveWithObject_);
        moveWithObject_.setMoveWithObject(uid, offset, type, data);
    } else {
        cleanupMove(data);
    }
}

void twn::CharacterExecute::setMovePassive(TownCharacterData* data)
{
    cleanupMove(data);
    setMove(&movePassive_);
    movePassive_.setMovePassive(data);
}

void twn::CharacterExecute::setRotEndless(short speed, TownCharacterData* data)
{
    cleanupRot(data);
    setRot(&rotEndless_);
    rotEndless_.setRotEndless(speed, data);
}

void twn::CharacterExecute::resetRotEndless(TownCharacterData* data)
{
    cleanupRot(data);
}

void twn::CharacterExecute::setSimpleRot(short idx, int frame, int type, TownCharacterData* data)
{
    cleanupRot(data);
    setRot(&rotNormal_);
    rotNormal_.setSimpleRot(idx, frame, type, data);
}

void twn::CharacterExecute::setRotFrame(int frame, short idx, int type, int flag, TownCharacterData* data)
{
    cleanupRot(data);
    setRot(&rotNormal_);
    rotNormal_.setRotFrame(frame, idx, type, flag, data);
}

void twn::CharacterExecute::setUpAndDown(dss::Fix32Vector3& offset, int frame, TownCharacterData* data)
{
    cleanupOffsetPos(data);
    setOffsetPos(&moveEndless_);
    moveEndless_.setUpAndDown(offset, frame, data);
}

void twn::CharacterExecute::cancelUpAndDown(TownCharacterData* data)
{
    cleanupOffsetPos(data);
}
