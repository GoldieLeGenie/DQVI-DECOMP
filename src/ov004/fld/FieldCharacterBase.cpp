#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCharacterManager.hpp"
#include "main/leveldata/CharaData.hpp"

#pragma thumb on


inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static inline dss::Fix32Vector3& positionOf(fld::FIELD_CHARACTER& c) { return c.position; }
fld::FieldCharacterBase::FieldCharacterBase()
{
}

fld::FieldCharacterBase::~FieldCharacterBase()
{
}

void fld::FieldCharacterBase::setup(FIELD_CHARACTER& chara)
{
    chara_.enable = 1;
    chara_.charaIndex = chara.charaIndex;
    chara_.dir = chara.dir;
    chara_.position = chara.position;
    chara_.flag.flag_ = 0;
    switch ((dq6::level::CharaData::getRecord(dataIndex_)->voiceFlag & 6) >> 1) {
    case 0:
        voice_ = 0x30;
        break;
    case 1:
        voice_ = 0x31;
        break;
    case 2:
        voice_ = 0x32;
        break;
    case 3:
        voice_ = 0x33;
        break;
    }
    moving_ = 0;
}

void fld::FieldCharacterBase::setPosition(dss::Fix32Vector3& pos)
{
    chara_.position = pos;
}

void fld::FieldCharacterBase::setDir(int dir)
{
    chara_.dir = dir;
}

void fld::FieldCharacterBase::execute()
{
    switch (moving_) {
    case 0:
        break;
    case 1:
        simpleMove();
        break;
    }
}

void fld::FieldCharacterBase::setSimpleMove(dss::Fix32Vector3& pos, int frame)
{
    move_.setActionMove(chara_.position, pos);
    move_.setMoveFrame(frame);
    moving_ = 1;
}

void fld::FieldCharacterBase::simpleMove()
{
    dss::Fix32Vector3 prev = positionOf(chara_);
    dss::Fix32Vector3 pos = prev;
    move_.execMove(pos);
    setPosition(pos);
    dss::Fix32Vector3 diff = pos - prev;
    bool stop = false;
    if (diff.vx == dss::Fix32(0L)) {
        if (diff.vy == dss::Fix32(0L)) {
            stop = true;
        }
    }
    if (!stop) {
        setDir(fld::FieldActionCalculate::getDir8ByVector3(diff));
    }
    if (move_.moveUpdate() == true) {
        moving_ = 0;
    }
}

bool fld::FieldCharacterBase::isSimpleMoveEnd()
{
    return moving_ == 0;
}

void fld::FieldCharacterBase::setFadeIn(int frame)
{
}

void fld::FieldCharacterBase::setAlpha(unsigned char alpha)
{
}

void fld::FieldCharacterBase::setShadow(bool flag)
{
}

void fld::FieldCharacterBase::setDepth(int depth)
{
}

void fld::FieldCharacterBase::setFadeOut(int frame)
{
}

bool fld::FieldCharacterBase::isFadeEnd()
{
    return true;
}
