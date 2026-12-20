#pragma ipa file
#include "main/object/DSSACharacter.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssMath.hpp"
#include <printf.h>

static DSSAStream s_stream;
static DataObject s_dataObject[2];
static char s_format[0x20];
DataObject DSSACharacter::commonDSSADataObject_;

ARM DSSACharacter::DSSACharacter()
{
    currentAnimationIndex_ = 0;
}

inline FileDataObject::FileDataObject()
{
}

#pragma thumb off
inline FileDataObject::~FileDataObject()
{
}

ARM DSSACharacter::~DSSACharacter()
{
}

ARM void DSSACharacter::setupFromData(DataObject* texture, DataObject* animation)
{
    TextureObject* textureObject = (TextureObject*)texture->getAddr();
    textureObject->loadToVram(1);
    textureLoaded_ = 1;
    setup(textureObject, animation);
    reloadEnable_ = 0;
}

ARM void DSSACharacter::setup(TextureObject* texture, DataObject* animation)
{
    flag_.clear();
    texture_ = texture;
    palette_.loadFromTexture(texture, 0);
    dataObject_ = animation;
    currentAnimationIndex_ = -1;
    int count = getArchiveFileCount(dataObject_->getAddr());
    for (int i = 0; i < count; i++) {
        if (isEnable(i)) {
            if (currentAnimationIndex_ == -1) {
                currentAnimationIndex_ = i;
                firstAnimationIndex_ = i;
            }
            setupAnimation(i, getArchiveFile(dataObject_->getAddr(), i));
        }
    }
    initDSSAData();
}

// DQ VI
ARM void DSSACharacter::setupAnimation(int index, void* data)
{
    if (dssaObject_[index].isEnable()) {
        return;
    }
    dssaObject_[index].setup(data);
    dssaObject_[index].setTexture(texture_);
    dssaObject_[index].setPalette(&palette_);
    dssaObject_[index].setOffsetEnable(true);
}

ARM void DSSACharacter::cleanup()
{
    palette_.freeVram();
    if (textureLoaded_ != 0) {
        texture_->freeVram();
        textureLoaded_ = 0;
    }
    for (int i = 0; i < 17; i++) {
        if (dssaObject_[i].isEnable()) {
            dssaObject_[i].cleanup();
        }
    }
    if (flag_.check(0x40)) {
        flag_.remove(0x40);
        s_dataObject[0].cleanup();
        s_dataObject[1].cleanup();
    }
    cleanupReloadAnimation();
    dataObject_ = 0;
}

ARM void DSSACharacter::updateStream()
{
    char filename[0x20];
    if (!flag_.check(0x40)) {
        return;
    }
    if (s_stream.nextFile_ > s_stream.fileCount_) {
        return;
    }
    if (!dssaObject_[s_stream.bufferIndex_].isEnd()) {
        return;
    }
    if (s_stream.nextFile_ < s_stream.fileCount_) {
        sprintf(filename, s_format, s_stream.nextFile_);
        s_dataObject[s_stream.bufferIndex_].cleanup();
        s_dataObject[s_stream.bufferIndex_].setup(filename, 0, 1);
    }
    currentAnimationIndex_ = s_stream.bufferIndex_ = s_stream.bufferIndex_ == 0 ? 1 : 0;
    dssaObject_[s_stream.bufferIndex_].cleanup();
    dssaObject_[s_stream.bufferIndex_].setup(s_dataObject[s_stream.bufferIndex_].getAddr());
    dssaObject_[s_stream.bufferIndex_].setTexture(texture_);
    dssaObject_[s_stream.bufferIndex_].setPalette(&palette_);
    s_stream.nextFile_++;
}

ARM void DSSACharacter::draw()
{
    dssaObject_[currentAnimationIndex_].setPosition(position_);
    execDSSAData();
    DSSAObject::setOffset(offsetOrigin_, offsetPosition_, offsetScale_, offsetTrans_, offsetAngle_);
    dssaObject_[currentAnimationIndex_].draw();
    DSSAObject::Init();
    if (isPause()) {
        dssaObject_[currentAnimationIndex_].pause(1);
    } else {
        dssaObject_[currentAnimationIndex_].pause(0);
    }
    dssaObject_[currentAnimationIndex_].execute();
    updateStream();
    if (nextAnimationIndex_ != -1 && dssaObject_[currentAnimationIndex_].isEnd()) {
        start(nextAnimationIndex_, false);
        if (flag_.check(0x20)) {
            dssaObject_[nextAnimationIndex_].setAlpha(dss::Fix32(0L));
        }
    }
    if (flag_.check(1)) {
        dss::Fix32 alpha(0x1f - flagCount_);
        alpha /= 0x1f;
        dssaObject_[currentAnimationIndex_].setAlpha(alpha);
        flagCount_++;
        flagCount_ = dss::clamp<int>(flagCount_, 0, 0x1f);
        if (flagCount_ == 0x1f) {
            flagCount_ = 0;
            flag_.remove(1);
            dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0L));
        }
    }
    if (flag_.check(8)) {
        dss::Fix32 alpha(flagCount_);
        alpha /= 0x1f;
        dssaObject_[currentAnimationIndex_].setAlpha(alpha);
        flagCount_++;
        flagCount_ = dss::clamp<int>(flagCount_, 0, 0x1f);
        if (flagCount_ == 0x1f) {
            flagCount_ = 0;
            flag_.remove(8);
            dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
    }
    if (flag_.check(2)) {
        if (flagCount_ & 4) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0L));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
        } else {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
        if (++flagCount_ == 0x19) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
            flagCount_ = 0;
            flag_.remove(2);
        }
    }
    if (flag_.check(4)) {
        if (flagCount_ & 4) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0L));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
        } else {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
        if (++flagCount_ >= 0x18) {
            flagCount_ = 0;
            flag_.remove(4);
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
            currentAnimationIndex_ = firstAnimationIndex_;
        }
    }
}

ARM bool DSSACharacter::start(int index, int loop)
{
    specialIndex_ = index;
    if (index == 0x1e) {
        return true;
    }
    if (index == 0x1f) {
        specialIndex_ = index;
        flag_.set(1);
        flagCount_ = 0;
        return true;
    }
    if (index == 0x20) {
        specialIndex_ = index;
        flag_.set(8);
        flagCount_ = 0;
        return true;
    }
    if (index == 0x21) {
        specialIndex_ = index;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (index == 0x22) {
        specialIndex_ = index;
        flag_.set(4);
        flagCount_ = 0;
        flagIndex_ = currentAnimationIndex_;
        return true;
    }
    if (index == 0x23) {
        specialIndex_ = index;
        flag_.set(2);
        flagIndex_ = currentAnimationIndex_;
        flagCount_ = 0;
        return true;
    }
    if (index == 0x24) {
        specialIndex_ = index;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (index == 0x26) {
        specialIndex_ = index;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        dssaObject_[nextAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (index == 0x25) {
        specialIndex_ = 0x25;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        return true;
    }
    if (!isEnable(index)) {
        if (reloadEnable_ == 0) {
            return false;
        }
        if (!setupReloadAnimation(index)) {
            return false;
        }
    }
    if (specialIndex_ == 0x20 && flagCount_ > 0x18 && currentAnimationIndex_ == 0) {
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
    }
    currentAnimationIndex_ = index;
    nextAnimationIndex_ = !loop ? firstAnimationIndex_ : -1;
    dssaObject_[currentAnimationIndex_].start(0);
    if (currentAnimationIndex_ == 0 && reloadData_.getAddr()) {
        reloadData_.cleanup();
        if (dssaObject_[reloadIndex_].isEnable()) {
            dssaObject_[reloadIndex_].cleanup();
        }
    }
    return true;
}

ARM void DSSACharacter::setAlpha(int alpha)
{
    dss::Fix32 trans;
    trans.value = (alpha << 12) / 31;
    dssaObject_[currentAnimationIndex_].setAlpha(trans);
}

// DQ VI
ARM void DSSACharacter::startCommon(int index, int nullIndex, int delay, int keep)
{
    specialIndex_ = index;
    if (delay == 0) {
        startDSSAData(index, nullIndex);
    } else {
        startDelayDSSAData(index, nullIndex, delay);
    }
    if (keep) {
        flag_.set(0x80);
    } else {
        flag_.remove(0x80);
    }
}

// DQ VI
ARM void DSSACharacter::setPause(int pause)
{
    if (pause) {
        flag_.set(0x100);
    } else {
        flag_.remove(0x100);
    }
}

// DQ VI
ARM bool DSSACharacter::isPause()
{
    return flag_.check(0x100);
}

ARM bool DSSACharacter::isEnable(int index)
{
    if (dataObject_ == 0) {
        return false;
    }
    if (getArchiveFileSize(dataObject_->getAddr(), index) != 0) {
        return true;
    }
    return false;
}

// DQ VI
ARM bool DSSACharacter::isEnd()
{
    if (flag_.check(0x40)) {
        if (s_stream.nextFile_ > s_stream.fileCount_ && dssaObject_[s_stream.bufferIndex_].isEnd()) {
            return true;
        }
        return false;
    }
    if (dataObject_ == 0) {
        return false;
    }
    if (dssaObject_[currentAnimationIndex_].isEnd()) {
        return true;
    }
    return false;
}

ARM int DSSACharacter::getCurrentFrame()
{
    return dssaObject_[currentAnimationIndex_].frame_;
}

ARM int DSSACharacter::getMaxFrame()
{
    return dssaObject_[currentAnimationIndex_].dssaData_.frame_;
}

ARM dss::Fix32Vector3 DSSACharacter::getNullPosition(int index, int no)
{
    return dssaObject_[index].getNullPosition(no, true);
}

ARM void DSSACharacter::setCurrentFrame(int index, int frame)
{
    dssaObject_[index].setCurrentFrame(frame);
}

// DQ VI
ARM int DSSACharacter::getMaxFrame(int index)
{
    return dssaObject_[index].dssaData_.frame_;
}

ARM void DSSACharacter::setScale(dss::Fix32 scale)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].setScale(scale);
    }
}

// DQ VI
ARM void DSSACharacter::setSkipFrame(int interval)
{
    dssaObject_[currentAnimationIndex_].skipInterval_ = interval;
}

ARM void DSSACharacter::setCameraType(DSSAObjectWithCamera::CameraType type)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].type_ = type;
    }
}

ARM void DSSACharacter::pause(int flag)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].pause(flag);
    }
}

// DQ VI
ARM dss::Fix32Vector3 DSSACharacter::getRootPosition()
{
    dss::Fix32Vector3 position = *getPosition();
    position += DSSAObject::getRootPosition();
    return position;
}

THUMB dss::Fix32Vector3& DSSAObject::getRootPosition()
{
    return rootPosition_;
}

// DQ VI
ARM void DSSACharacter::setupDSSAData(const char* path)
{
    commonDSSADataObject_.setup(path, 0, 0);
}

// DQ VI
ARM void DSSACharacter::cleanupDSSAData()
{
    commonDSSADataObject_.cleanup();
}

// DQ VI
ARM void DSSACharacter::initDSSAData()
{
    offsetOrigin_.set(0, 0, 0);
    offsetPosition_.set(0, 0, 0);
    offsetRotation_.set(0, 0, 0);
    dss::Fix32 one(0x1000);
    offsetScale_.set(one, one, one);
    offsetTrans_ = 31;
    offsetAngle_ = 0;
    dssaEnable_ = 0;
    delayIndex_ = 0;
    delayNullIndex_ = 0;
    delayCount_ = 0;
    dssaData_.cleanup();
}

// DQ VI
ARM void DSSACharacter::startDSSAData(int index, int nullIndex)
{
    initDSSAData();
    if (dssaData_.data_) {
        dssaData_.cleanup();
    }
    dssaData_.setup(getArchiveFile(commonDSSADataObject_.getAddr(), index));
    dssaFrame_ = 0;
    offsetOrigin_ = dssaObject_[1].getNullPosition(nullIndex, false);
    offsetOrigin_.vy *= -1;
    dssaObject_[currentAnimationIndex_].setOffsetEnable(true);
    dssaEnable_ = 1;
    dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
}

// DQ VI
ARM void DSSACharacter::startDelayDSSAData(int index, int nullIndex, int delay)
{
    delayIndex_ = index;
    delayNullIndex_ = nullIndex;
    delayCount_ = delay;
}

// DQ VI
ARM void DSSACharacter::endDSSAData()
{
    dssaData_.cleanup();
    dssaObject_[currentAnimationIndex_].setOffsetEnable(false);
    if (flag_.check(0x80)) {
        dssaEnable_ = 0;
    }
}

// DQ VI
ARM void DSSACharacter::execDSSAData()
{
    if (dssaData_.data_) {
        dssaData_.setParts(dssaFrame_);
        DSSAParts parts = *dssaData_.getParts(1);
        offsetPosition_.vx.value = parts.getPosX();
        offsetPosition_.vy.value = parts.getPosY();
        offsetPosition_.vz.value = 0;
        offsetTrans_ = parts.getTrans();
        offsetScale_.vx.value = parts.getScaleX();
        offsetScale_.vy.value = parts.getScaleY();
        offsetScale_.vz.value = 0;
        offsetAngle_ = parts.getAngle();
        if (offsetAngle_ != 0) {
            dss::Fix32 radian;
            radian.value = offsetAngle_;
            offsetAngle_ = radianToAngle(radian);
        }
        if (getDisplayFrame() & 1) {
            if (++dssaFrame_ == dssaData_.frame_) {
                endDSSAData();
            }
        }
    } else if (offsetTrans_ == 30) {
        offsetTrans_ = 31;
    }
    if (delayCount_ != 0 && --delayCount_ == 0) {
        startDSSAData(delayIndex_, delayNullIndex_);
    }
    if (dssaEnable_) {
        dssaObject_[currentAnimationIndex_].setOffsetEnable(true);
    }
}

// DQ VI
ARM bool DSSACharacter::setupReloadAnimation(int index)
{
    char path[0x80];
    if (reloadData_.getAddr()) {
        reloadData_.cleanup();
        if (dssaObject_[reloadIndex_].isEnable()) {
            dssaObject_[reloadIndex_].cleanup();
        }
    }
    dss::sprintf_s(path, 0x80, "%s", reloadPath_);
    if (!dss::g_File.isExist(path, (dss::File::LoadSwitch)0)) {
        return false;
    }
    reloadData_.setup(path, 0, 0);
    setupAnimation(index, reloadData_.getAddr());
    reloadIndex_ = index;
    return true;
}

// DQ VI
ARM void DSSACharacter::cleanupReloadAnimation()
{
    if (reloadData_.getAddr()) {
        reloadData_.cleanup();
    }
}
