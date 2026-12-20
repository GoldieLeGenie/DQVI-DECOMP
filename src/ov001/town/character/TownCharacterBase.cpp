#pragma ipa file
#include "ov001/town/character/TownCharacterBase.hpp"
#include "ov001/town/character/TownCharacterDrawBase.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownMoveReserve.hpp"
#include "ov001/town/TownUpAndDown.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/town/stage/TownExtraCollManager.hpp"
#include "main/cmn/ControlChangeColor.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/dss/DssVectorDefault.hpp"

#pragma thumb on

const dss::Fix32 twn::TownCharacterBase::unkFix_02155c04((fx32)0x333);
const dss::Fix32 twn::TownCharacterBase::unkFix_02155c00((fx32)0x19A);
// unreferenced (dead-stripped by the linker): gives the ROM .data order of the two constants
char TownCharacterBase_unusedPad[4];

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int dq6::level::CharaData::getVoice()
{
    return (voiceFlag & 6) >> 1;
}

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

twn::TownCharacterBase::TownCharacterBase()
{
    draw_ = 0;
}

twn::TownCharacterBase::~TownCharacterBase()
{
}

void twn::TownCharacterBase::setup(TOWN_CHARACTER& chara, int no)
{
    data_.enable_ = 1;
    data_.charaIndex_ = chara.charaIndex;
    data_.dir_ = chara.dir;
    data_.position_ = chara.position;
    data_.flag_.clear();
    data_.moveFlag_.clear();
    data_.move_.setup();
    switch (dq6::level::CharaData::getRecord(no)->getVoice()) {
    case 0:
        data_.voice_ = 0x30;
        break;
    case 1:
        data_.voice_ = 0x31;
        break;
    case 2:
        data_.voice_ = 0x32;
        break;
    case 3:
        data_.voice_ = 0x33;
        break;
    }
    if (TownSystem::getSingleton().getScriptSystem().isEventLock() == true) {
        setPersonalEventLock(true);
    }
    data_.flag_.set(0x100000);
    data_.moveReserveNo_ = -1;
    data_.saveScript_ = 0;
    data_.changeColorNo_ = -1;
    data_.fadeNo_ = -1;
    data_.upAndDownNo_ = -1;
    data_.riseupNo_ = -1;
    execute_.initialize();
    int index = data_.charaIndex_;
    if (index == 999) {
        draw_->TownCharacterDrawBase::setup();
        setDisplay(false);
        setCollFlag(false);
        return;
    }
    charaIndex_ = index;
    draw_->setup(chara, no);
}

void twn::TownCharacterBase::cleanup()
{
    data_.enable_ = 0;
    if (data_.charaIndex_ != 999 && draw_ != 0) {
        draw_->cleanup();
    }
}

void twn::TownCharacterBase::draw()
{
    if (draw_ != 0) {
        draw_->draw();
    }
}

void twn::TownCharacterBase::setDir(int dir)
{
    data_.dir_ = dir;
    if (draw_ != 0) {
        draw_->setDir(dir);
    }
}

int twn::TownCharacterBase::getDir()
{
    return data_.dir_;
}

dss::Fix32Vector3& twn::TownCharacterBase::getPosition()
{
    return data_.position_;
}

void twn::TownCharacterBase::setPosition(dss::Fix32Vector3& pos)
{
    if (data_.charaType_ == 1 || data_.flag_.check(0x8000000) == true) {
        if (pos != data_.position_) {
            TownExtraCollManager::getSingleton().addMoveColl(data_.ctrlNo_, data_.charaType_, pos);
        }
    }
    data_.position_ = pos;
    if (draw_ != 0) {
        draw_->setPosition(pos);
    }
}

void twn::TownCharacterBase::setRotation(dss::Vector3<short>& rot)
{
    if (draw_ != 0) {
        draw_->setRotation(rot);
    }
}

void twn::TownCharacterBase::setShadow(int flag)
{
    if (draw_ != 0) {
        draw_->setShadow(flag);
    }
}

void twn::TownCharacterBase::setAnimation(int flag)
{
    if (data_.flag_.check(0x8000) != true || flag == 0) {
        draw_->setAnimation(flag);
    }
}

void twn::TownCharacterBase::setNearCharacter(int flag)
{
    if (draw_ != 0) {
        draw_->setNearCharacter(flag);
    }
}

void twn::TownCharacterBase::setDisplay(int flag)
{
    if (draw_ != 0) {
        draw_->setDisplay(flag);
    }
}

int twn::TownCharacterBase::isDisplay()
{
    if (draw_ != 0) {
        return draw_->isDisplay();
    }
    return 0;
}

void twn::TownCharacterBase::setSleepCharacter(int flag)
{
    data_.charaType_ = flag == 1 ? 1 : 0;
    if (draw_ != 0) {
        draw_->setSleepCharacter(flag);
    }
}

void twn::TownCharacterBase::setWriggleCharacter(int flag)
{
    if (draw_ != 0) {
        draw_->setWriggleCharacter(flag);
    }
}

void twn::TownCharacterBase::setAlpha(unsigned char alpha)
{
    if (draw_ != 0) {
        draw_->setAlpha(alpha);
    }
}

unsigned char twn::TownCharacterBase::getAlpha()
{
    if (draw_ != 0) {
        return draw_->getAlpha();
    }
    return 0;
}

void twn::TownCharacterBase::changePose(int pose)
{
    if (data_.charaIndex_ != 999) {
        data_.charaIndex_ = pose;
        if (draw_ != 0) {
            draw_->changePose(pose, data_.position_);
        }
    }
}

void twn::TownCharacterBase::requestReload()
{
    if (draw_ != 0) {
        draw_->requestReload(charaIndex_, data_.position_);
    }
}

void twn::TownCharacterBase::setHueChange(unsigned char type, unsigned short frame)
{
    if (data_.charaIndex_ != 999 && draw_ != 0) {
        draw_->setHueChange(type, frame);
    }
}

bool twn::TownCharacterBase::isHueChange()
{
    if (draw_ != 0) {
        return draw_->isHueChange();
    }
    return true;
}

void twn::TownCharacterBase::allHueChange(unsigned char type)
{
    if (draw_ != 0) {
        draw_->allHueChange(type);
    }
}

void twn::TownCharacterBase::setShadowOnly(int flag)
{
    if (draw_ != 0) {
        draw_->setShadowOnly(flag);
    }
}

void twn::TownCharacterBase::setScale(dss::Fix32 scale)
{
    if (draw_ != 0) {
        draw_->setScale(scale);
    }
}

void twn::TownCharacterBase::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    if (draw_ != 0) {
        draw_->setPaletteRate(r, g, b);
    }
}

void twn::TownCharacterBase::setMotion(int motion, int flag)
{
    if (draw_ != 0) {
        draw_->setMotion(motion, flag);
    }
}

bool twn::TownCharacterBase::isMotion()
{
    if (draw_ != 0) {
        return draw_->isMotion();
    }
    return false;
}

void twn::TownCharacterBase::setCurrentFrame(int frame)
{
    if (draw_ != 0) {
        draw_->setCurrentFrame(frame);
    }
}

int twn::TownCharacterBase::getCurrentFrame()
{
    if (draw_ != 0) {
        return draw_->getCurrentFrame();
    }
    return 0;
}

int twn::TownCharacterBase::getMaxFrame()
{
    if (draw_ != 0) {
        return draw_->getMaxFrame();
    }
    return 0;
}

void twn::TownCharacterBase::setBoxTestOff(bool flag)
{
    if (draw_ != 0) {
        draw_->setBoxTestOff(flag);
    }
}

dss::Fix32Vector3 twn::TownCharacterBase::getNullPosition(int index, int no)
{
    if (draw_ != 0) {
        return draw_->getNullPosition(index, no);
    }
    dss::Fix32Vector3 pos;
    return pos;
}

void twn::TownCharacterBase::start2DDraw(int flag)
{
    if (draw_ != 0) {
        draw_->start2DDraw(flag);
    }
}

void twn::TownCharacterBase::setPosing(int pose)
{
    changePose(pose);
}

void twn::TownCharacterBase::setSleepCloseup(int flag)
{
    if (draw_ != 0) {
        draw_->setSleepCloseup(flag);
    }
}

void twn::TownCharacterBase::execSetup()
{
    data_.newPos_ = data_.position_;
    data_.rotIdx_ = data_.dir_;
    data_.moveFlag_.remove(0x40);
    data_.moveFlag_.remove(0x80);
}

bool twn::TownCharacterBase::isMove()
{
    if (data_.flag_.check(0x80) == true) {
        return false;
    }
    if (execute_.isMove(&data_) == true) {
        return true;
    }
    return false;
}

void twn::TownCharacterBase::moveExecute()
{
    execute_.moveExecute(&data_);
}

void twn::TownCharacterBase::moveUpdate()
{
    execute_.moveUpdate(&data_);
}

void twn::TownCharacterBase::settingToCharaColl(int type, dss::Fix32 len, int no)
{
    execute_.settingToCharaColl(&data_, type, len, no);
}

bool twn::TownCharacterBase::isHitPlayer()
{
    return execute_.isHitPlayer(&data_);
}

void twn::TownCharacterBase::execute()
{
    if (draw_ != 0) {
        draw_->execute();
    }
    if (data_.flag_.check(0x80) == true) {
        return;
    }
    bool unlock = TownSystem::getSingleton().getScriptSystem().isEventLock() == false;
    if (unlock == true) {
        if (data_.flag_.check(0x20) == true && data_.flag_.check(0x40) == true) {
            data_.flag_.remove(0x40);
            data_.rotIdx_ = data_.swingRoundRotIdx_;
        }
    }
    dss::Fix32Vector3 oldPos = data_.position_;
    execute_.execute(&data_);
    if (data_.charaType_ == 1 || data_.flag_.check(0x8000000) == true) {
        if (data_.newPos_ != data_.position_) {
            TownExtraCollManager::getSingleton().addMoveColl(data_.ctrlNo_, data_.charaType_, data_.newPos_);
        }
    }
    setPosition(data_.newPos_);
    setDir(data_.rotIdx_);
    changeRGB();
    changeAlpha();
}

void twn::TownCharacterDrawBase::execute()
{
}

void twn::TownCharacterBase::setChangePaletteRate(dss::Fix32Vector3& rate, int frame)
{
    data_.flag_.set(0x20000);
    data_.flag_.set(0x40000);
    data_.changeColorNo_ = cmn::g_ControlChangeColor.setChangeRGB(rate, frame);
}

bool twn::TownCharacterBase::isEndPalletRate()
{
    if (data_.changeColorNo_ == -1) {
        if ((unsigned char)data_.charaType_ <= 1) {
            dss::Fix32 one;
            one.value = 0x1000;
            draw_->setPaletteRate(one, one, one);
        }
        return true;
    }
    return false;
}

void twn::TownCharacterBase::changeRGB()
{
    if (data_.flag_.check(0x20000) == true) {
        if (data_.flag_.check(0x40000) == true) {
            dss::Fix32Vector3 rgb;
            cmn::g_ControlChangeColor.changeColor_[data_.changeColorNo_].getNextRGB(rgb);
            setPaletteRate(rgb.vx, rgb.vy, rgb.vz);
        }
        if (cmn::g_ControlChangeColor.changeColor_[data_.changeColorNo_].isEndChangeRGB()) {
            data_.flag_.remove(0x20000);
            data_.flag_.remove(0x40000);
            data_.changeColorNo_ = -1;
        }
    }
}

void twn::TownCharacterBase::changeAlpha()
{
    if (data_.flag_.check(0x80000) == true) {
        unsigned char alpha = cmn::g_ControlChangeColor.fadeColor_[data_.fadeNo_].getNextAlpha(getAlpha());
        setAlpha(alpha);
        if (cmn::g_ControlChangeColor.fadeColor_[data_.fadeNo_].isEndChangeAlpha() == true) {
            if (alpha == 0) {
                setDisplay(false);
            }
            data_.flag_.remove(0x80000);
            data_.fadeNo_ = -1;
        }
    }
}

void twn::TownCharacterBase::setFadeType(int type, int frame)
{
    unsigned char alpha;
    data_.flag_.set(0x80000);
    switch (type) {
    case 1:
    case 2:
        setDisplay(true);
        setAlpha(0);
        alpha = 0x1F;
        break;
    default:
        alpha = getAlpha();
        break;
    }
    data_.fadeNo_ = cmn::g_ControlChangeColor.setFade(type, frame, alpha);
}

bool twn::TownCharacterBase::isEndFade()
{
    if (data_.fadeNo_ == -1) {
        return true;
    }
    return false;
}

void twn::TownCharacterBase::resetTalk()
{
    data_.flag_.remove(2);
    data_.flag_.remove(1);
    data_.flag_.remove(4);
    if (data_.flag_.check(0x4000) && data_.moveReserveNo_ != -1) {
        g_TownMoveReserve.entry_[data_.moveReserveNo_].state = 0;
    }
}

void twn::TownCharacterBase::setVoice(int voice)
{
    if (voice == 0x39) {
        data_.flag_.remove(0x800);
        return;
    }
    data_.flag_.set(0x800);
    data_.voice_ = voice;
}

bool twn::TownCharacterBase::checkVoice()
{
    return data_.flag_.check(0x800);
}

int twn::TownCharacterBase::getVoice()
{
    return data_.voice_;
}

bool twn::TownCharacterBase::isEndMoveToPoint()
{
    return !data_.moveFlag_.check(1);
}

bool twn::TownCharacterBase::isJumpEnd()
{
    return !data_.moveFlag_.check(4);
}

void twn::TownCharacterBase::setTremble()
{
    data_.moveFlag_.set(0x10);
}

bool twn::TownCharacterBase::isTrembleEnd()
{
    return !data_.moveFlag_.check(0x10);
}

void twn::TownCharacterBase::setSynchronous(int flag, int no)
{
    if (flag == 1) {
        data_.flag_.set(0x4000);
        data_.moveReserveNo_ = g_TownMoveReserve.reserve(no);
    } else {
        data_.flag_.remove(0x4000);
        g_TownMoveReserve.release(data_.moveReserveNo_);
    }
}

void twn::TownCharacterBase::setSyncroPos()
{
    if (TownSystem::getSingleton().getScriptSystem().isEventLock() == true) {
        return;
    }
    dss::Fix32Vector3 pos = getPosition();
    g_TownMoveReserve.check(data_.moveReserveNo_, pos, (TownMoveReserve::MoveState*)&data_.move_);
    setPosition(pos);
}

void twn::TownCharacterBase::setCollFlag(int flag)
{
    if (flag == 1) {
        data_.flag_.set(0x100000);
    } else {
        data_.flag_.remove(0x100000);
    }
}

bool twn::TownCharacterBase::getCollFlag()
{
    return data_.flag_.check(0x100000);
}

bool twn::TownCharacterBase::isCharaColl()
{
    return data_.flag_.check(0x800000);
}

void twn::TownCharacterBase::setPersonalEventLock(bool flag)
{
    if (flag == true) {
        data_.flag_.set(0x80);
    } else {
        data_.flag_.remove(0x80);
    }
}

void twn::TownCharacterBase::setMonsterSpeak(int flag)
{
    if (flag == 1) {
        data_.flag_.set(0x100);
    } else {
        data_.flag_.remove(0x100);
    }
}

bool twn::TownCharacterBase::getSpeak()
{
    return data_.flag_.check(1);
}

void twn::TownCharacterBase::setSpeak(bool flag)
{
    if (flag == true) {
        data_.flag_.set(1);
    } else {
        data_.flag_.remove(1);
    }
}

bool twn::TownCharacterBase::getTalked()
{
    return data_.flag_.check(2);
}

void twn::TownCharacterBase::setTalked(bool flag)
{
    if (flag == true) {
        data_.flag_.set(2);
    } else {
        data_.flag_.remove(2);
    }
}

void twn::TownCharacterBase::setCounterTalk(bool flag)
{
    if (flag == true) {
        data_.flag_.set(4);
    } else {
        data_.flag_.remove(4);
    }
}

bool twn::TownCharacterBase::getCounterTalk()
{
    return data_.flag_.check(4);
}

void twn::TownCharacterBase::setLockRot(int flag)
{
    if (flag == 1) {
        data_.flag_.set(8);
    } else {
        data_.flag_.remove(8);
    }
}

void twn::TownCharacterBase::setSwingRoundIdx()
{
    if (data_.flag_.check(0x40) == false) {
        data_.swingRoundRotIdx_ = data_.dir_;
    }
    data_.flag_.set(0x40);
}

void twn::TownCharacterBase::setSwingRound(int flag)
{
    if (flag == 1) {
        data_.flag_.set(0x20);
    } else {
        data_.flag_.remove(0x20);
    }
}

void twn::TownCharacterBase::setMotionLock(int flag)
{
    if (flag == 1) {
        data_.flag_.set(0x8000);
    } else {
        data_.flag_.remove(0x8000);
    }
}

void twn::TownCharacterBase::setRemeberPosFlag(bool flag)
{
    if (flag == true) {
        data_.flag_.set(0x10000);
    } else {
        data_.flag_.remove(0x10000);
    }
}

bool twn::TownCharacterBase::isRemeberPosFlag()
{
    return data_.flag_.check(0x10000);
}

void twn::TownCharacterBase::setStageColl(char flag)
{
    if (flag & 2) {
        data_.flag_.set(0x400000);
    } else {
        data_.flag_.remove(0x400000);
    }
    if (flag & 1) {
        data_.flag_.set(0x200000);
    } else {
        data_.flag_.remove(0x200000);
    }
    if (flag & 4) {
        data_.flag_.set(0x800000);
    } else {
        data_.flag_.remove(0x800000);
    }
}

void twn::TownCharacterBase::setMoveToParty()
{
    execute_.setMoveToParty(&data_);
}

void twn::TownCharacterBase::setScriptData(TOWN_SCRIPT_DATA& data)
{
    data_.script_ = data;
    data_.script_.isEnd = 0;
}

void twn::TownCharacterBase::setSimpleMove()
{
    execute_.setMoveToPoint(&data_);
}

void twn::TownCharacterBase::setMoveArea(dss::Fix32Vector3 start, dss::Fix32Vector3 end, dss::Fix32 speed)
{
    execute_.setMoveRandom(start, end, speed, &data_);
}

void twn::TownCharacterBase::setJumpMove(dss::Fix32Vector3 target, int frame)
{
    execute_.setMoveJump(target, frame, &data_);
}

void twn::TownCharacterBase::setObjectMove(int uid, dss::Fix32Vector3& offset, int type)
{
    execute_.setMoveWithObject(uid, offset, type, &data_);
}

void twn::TownCharacterBase::setMovePassive()
{
    execute_.setMovePassive(&data_);
}

void twn::TownCharacterBase::setEnableLockWait(int frame)
{
    data_.moveFlag_.set(8);
    data_.script_.frame = frame;
    data_.script_.counter = 0;
}

bool twn::TownCharacterBase::isMoveWaitEnd()
{
    if (data_.moveFlag_.check(8) == true) {
        return false;
    }
    return true;
}

void twn::TownCharacterBase::setEndlessRot(short idx)
{
    execute_.setRotEndless(idx, &data_);
}

void twn::TownCharacterBase::cancelEndlessRot()
{
    execute_.resetRotEndless(&data_);
}

void twn::TownCharacterBase::setUpAndDown(dss::Fix32Vector3& offset, int frame)
{
    execute_.setUpAndDown(offset, frame, &data_);
}

void twn::TownCharacterBase::cancelUpAndDown()
{
    execute_.cancelUpAndDown(&data_);
}

void twn::TownCharacterBase::setStopUpAndDown(int flag)
{
    if (data_.upAndDownNo_ != -1) {
        g_TownUpAndDown.move_[data_.upAndDownNo_].setStop(flag);
    }
}

void twn::TownCharacterBase::setEndUpAndDownThisCycle()
{
    if (data_.upAndDownNo_ != -1) {
        g_TownUpAndDown.move_[data_.upAndDownNo_].setEnd();
    }
}

void twn::TownCharacterBase::setSimpleRot(short idx, int frame, int mode)
{
    if (frame == 0) {
        setDir(idx);
        return;
    }
    execute_.setSimpleRot(idx, frame, mode, &data_);
}

bool twn::TownCharacterBase::isRotEnd()
{
    return !data_.flag_.check(0x10);
}

void twn::TownCharacterBase::setRotFrame(int frame, short idx, int flag, int typeA)
{
    execute_.setRotFrame(frame, idx, flag, typeA, &data_);
}

bool twn::TownCharacterBase::isRotFrameEnd()
{
    if (data_.flag_.check(0x400) == true) {
        data_.flag_.remove(0x400);
        return true;
    }
    return isRotEnd();
}

void twn::TownCharacterBase::execWait()
{
    if (data_.flag_.check(0x80) == true) {
        return;
    }
    if (++data_.script_.counter >= data_.script_.frame) {
        data_.moveFlag_.remove(8);
    }
}

void twn::TownCharacterBase::setRiseup(TOWN_SCRIPT_DATA data)
{
    data_.riseupNo_ = TownRiseupManager::getSingleton().setup(data.num[0], getPosition());
}

bool twn::TownCharacterBase::isRiseupEnd()
{
    int no = data_.riseupNo_;
    if (no == -1) {
        return true;
    }
    if (TownRiseupManager::getSingleton().isFinish(no)) {
        data_.riseupNo_ = -1;
        return true;
    }
    return false;
}

void twn::TownCharacterBase::execTremble()
{
    dss::Fix32Vector3& node = data_.script_.node[0];
    int* type = &data_.script_.num[0];
    int& counter = data_.script_.counter;
    int& frame = data_.script_.frame;
    int* dir = &data_.script_.num[1];
    int* cycle = &data_.script_.num[2];
    int div;
    if (*cycle == 0) {
        *cycle = 0x10;
    }
    switch (*dir) {
    case 0:
        div = 1;
        break;
    case 1:
        div = 2;
        break;
    case 2:
        div = 4;
        break;
    case 3:
        div = 8;
        break;
    }
    if (counter == 0) {
        node = data_.position_;
    }
    dss::Fix32Vector3 pos = node;
    int axis = *type;
    int value;
    switch (axis) {
    case 0:
        value = pos.vy.value;
        break;
    case 1:
        value = pos.vx.value;
        break;
    case 2:
        value = pos.vz.value;
        break;
    }
    int c = *cycle;
    int mod = counter % c;
    if (mod < c / 2) {
        if (mod < c / 4) {
            value += 0x100 / div;
        } else {
            value -= 0x100 / div;
        }
    } else {
        if (mod < c * 3 / 4) {
            value -= 0x100 / div;
        } else {
            value += 0x100 / div;
        }
    }
    switch (axis) {
    case 0:
        pos.vy.value = value;
        break;
    case 1:
        pos.vx.value = value;
        break;
    case 2:
        pos.vz.value = value;
        break;
    }
    setPosition(pos);
    if (++counter >= frame) {
        setPosition(node);
        data_.moveFlag_.remove(0x10);
    }
}
