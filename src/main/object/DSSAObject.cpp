#pragma ipa file
#include "main/object/DSSAObject.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/CharacterPalette.hpp"
#include "main/dss/Sprite2D.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"
#include "main/dss/MainHeap.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/Matrix43.hpp"

namespace dss {
    template <typename T> T loop(T x, T a, T b)
    {
        if (x > b) {
            return a;
        }
        if (x < a) {
            return b;
        }
        return x;
    }
}

// definition order solved with the heap-sort layout model (see agent-mainB notes)
static dss::Fix32 defaultScale2_(1L);
static dss::Fix32 defaultScale_(1L);
dss::Fix32Vector3 DSSAObject::baseScale_;
dss::Fix32Vector3 DSSAObject::rootPosition_(0, 0, 0);
dss::Fix32Vector3 DSSAObject::offsetOrigin_(0, 0, 0);
int DSSAObject::sizeX_;
dss::Fix32Vector3 DSSAObject::offsetPosition_(0, 0, 0);
int DSSAObject::scaleY_;
int DSSAObject::angle_;
short DSSAObject::offsetAngle_;
dss::Fix32Vector3 DSSAObject::offsetScale_(1, 1, 1);
int DSSAObject::posY_;
int DSSAObject::priorityShift_ = 1;
int DSSAObject::calcType_;
int DSSAObject::hueChangeFlag_;
int DSSAObject::scaleX_;
int DSSAObject::posX_;
int DSSAObject::priority_;
int DSSAObject::sizeY_;
int DSSAObject::offsetTrans_ = 31;
long DSSAObject::trans_;

ARM int DSSAParts::getPartsIndex()
{
    return partsIndex_;
}

ARM int DSSAParts::getType()
{
    return flag_ & 0xf;
}

ARM int DSSAParts::getPosX()
{
    return posX_ << 12;
}

ARM int DSSAParts::getPosY()
{
    return posY_ << 12;
}

ARM int DSSAParts::getScaleX()
{
    return scaleX_;
}

ARM int DSSAParts::getScaleY()
{
    return scaleY_;
}

ARM int DSSAParts::getAngle()
{
    return angle_;
}

ARM int DSSAParts::getTrans()
{
    return trans_;
}

ARM int DSSAParts::getPriority()
{
    return priority_ << 12;
}

ARM bool DSSAParts::getFlipX()
{
    return (flag_ & 0x10) != 0;
}

ARM bool DSSAParts::getFlipY()
{
    return (flag_ & 0x20) != 0;
}

ARM bool DSSAParts::getAlpha()
{
    return (flag_ & 0x40) != 0;
}

ARM void DSSAParts::print()
{
}

ARM DSSAData::DSSAData()
{
    data_ = 0;
    for (int i = 0; i < 10; i++) {
        defineNullInfo[i] = 0;
    }
}

ARM DSSAData::~DSSAData()
{
}

ARM void DSSAData::setup(void* data)
{
    data_ = data;
    count_ = ((DSSAHeader*)data)->count_;
    frame_ = ((DSSAHeader*)data)->frame_;
    data = (DSSAHeader*)data + 1;
    basicInfo_ = (BasicInfo*)data;
    for (int i = 0; i < count_; i++) {
        data = (BasicInfo*)data + 1;
    }
    for (int i = 0; i < count_; i++) {
        if (basicInfo_[i].type_[0] == 2) {
            defineNullInfo[basicInfo_[i].type_[1]] = i;
        }
    }
    boundingBox_ = (DSSABoundingBox*)data;
    offset_ = (int*)(boundingBox_ + 1);
    roundUp(frame_, 2);
    for (int i = 0; i < frame_; i++) {
        setParts(i);
    }
}

ARM void DSSAData::cleanup()
{
    data_ = 0;
}

ARM void DSSAData::setParts(int frame)
{
    setParts((char*)data_ + offset_[frame * 2]);
}

ARM void DSSAData::setParts(void* frame)
{
    DSSAFrameHeader* header = (DSSAFrameHeader*)frame;
    currentFrame_ = header->currentFrame_;
    usableCount_ = header->usableCount_;
    parts_ = (DSSAParts*)(header + 1);
    parts_->print();
}

ARM DSSAParts* DSSAData::getParts(int index)
{
    return &parts_[index];
}

ARM int DSSAData::getAreaTop(int index)
{
    return basicInfo_[index].area_[0];
}

ARM int DSSAData::getAreaLeft(int index)
{
    return basicInfo_[index].area_[1];
}

ARM int DSSAData::getAreaBottom(int index)
{
    return basicInfo_[index].area_[2];
}

ARM int DSSAData::getAreaRight(int index)
{
    return basicInfo_[index].area_[3];
}

ARM int DSSAData::getOriginX(int index)
{
    return basicInfo_[index].origin_[1];
}

ARM int DSSAData::getOriginY(int index)
{
    return basicInfo_[index].origin_[0];
}

ARM int DSSAData::getNullIndex(int index)
{
    return defineNullInfo[index];
}

ARM DSSAObject::DSSAObject() : data_(0), palette_(0), flag_(0)
{
    calcType_ = 0;
}

ARM DSSAObject::~DSSAObject()
{
}

ARM void DSSAObject::setup(void* data)
{
    data_ = data;
    frame_ = 0;
    speed_ = 0;
    skipInterval_ = 0;
    flag_ = 0;
    alpha_ = dss::Fix32(1L);
    dssaData_.setup(data);
    displayPartsCount_ = 0;
    initOffset();
}

ARM void DSSAObject::cleanup()
{
    dssaData_.cleanup();
    data_ = 0;
}

ARM void DSSAObject::setTexture(void* texture)
{
    texture_ = texture;
    int hue = hueChangeFlag_;
    if (hue == 0) {
        return;
    }
    TextureObject* tex = (TextureObject*)texture_;
    if (tex->flags_ & 1) {
        applyPaletteTone((unsigned short*)tex->getPlttData(), tex->getPlttSize(), hue);
        ((TextureObject*)texture_)->transferToVram(0);
    } else {
        applyPaletteTone((unsigned short*)((int)texture_ + tex->getPlttData()), tex->getPlttSize(), hue);
    }
}

ARM void DSSAObject::setPalette(void* palette)
{
    palette_ = palette;
}


ARM void DSSAObject::draw()
{
    if (!isEnable()) {
        return;
    }
    G3_PushMtx();
    G3_Identity();
    setupDraw();
    dssaData_.setParts(frame_);
    setupRoot();
    G3_PushMtx();
    displayPartsCount_ = 0;
    int count = dssaData_.usableCount_;
    for (int i = 1; i < count; i++) {
        DSSAParts parts = *dssaData_.getParts(i);
        if (parts.getType() == 2) {
            continue;
        }
        int index = parts.getPartsIndex();
        posX_ = parts.getPosX();
        posY_ = parts.getPosY();
        sizeX_ = (dssaData_.getAreaRight(index) - dssaData_.getAreaLeft(index) + 1) << 12;
        sizeY_ = (dssaData_.getAreaBottom(index) - dssaData_.getAreaTop(index) + 1) << 12;
        priority_ = parts.getPriority() / 4096;
        if (priority_ > 63) {
            priority_ = 50;
        }
        if (priority_ < 0) {
            priority_ = 0;
        }
        angle_ = parts.getAngle();
        if (angle_ != 0) {
            dss::Fix32 radian;
            radian.value = angle_;
            angle_ = radianToAngle(radian);
        }
        scaleX_ = parts.getScaleX();
        scaleY_ = parts.getScaleY();
        trans_ = parts.getTrans();
        if (isOffsetEnable()) {
            trans_ = trans_ * offsetTrans_ / 31;
        }
        trans_ = (dss::Fix32(trans_) * alpha_).value >> 12;
        if (trans_ == 0) {
            continue;
        }
        REG_GFX_FIFO_POLYGON_ATTR = (priority_ << 24) | 0xc0 | (trans_ << 16);
        if (parts.getAlpha()) {
            ((TextureObject*)texture_)->applySubTexImageParam();
            ((TextureObject*)texture_)->applySubPlttBase();
        } else {
            ((TextureObject*)texture_)->applyTexImageParam();
            ((TextureObject*)texture_)->applyPlttBase();
            if (palette_) {
                ((CharacterPalette*)palette_)->applyPlttBase();
            }
        }
        displayPartsCount_++;
        G3_PushMtx();
        drawParts(&parts);
        G3_PopMtx(1);
    }
    G3_PopMtx(1);
    G3_PopMtx(1);
}

ARM void DSSAObject::execute()
{
    if (!isEnable()) {
        return;
    }
    if (flag_ & 1) {
        return;
    }
    if (!(getDisplayFrame() & 1)) {
        return;
    }
    nextFrame();
    if (speed_ == 1) {
        nextFrame();
    }
    if (speed_ == 2) {
        nextFrame();
        nextFrame();
    }
    if (speed_ == 3) {
        nextFrame();
        nextFrame();
        nextFrame();
    }
    if (speed_ == 4) {
        nextFrame();
        nextFrame();
        nextFrame();
        nextFrame();
    }
    if (skipInterval_ != 0 && frame_ % skipInterval_ == 0) {
        nextFrame();
    }
}

// DQ VI
ARM void DSSAObject::nextFrame()
{
    frame_++;
    if (frame_ == dssaData_.frame_) {
        flag_ |= 2;
    }
    frame_ = dss::loop<long>(frame_, 0, dssaData_.frame_ - 1);
}

ARM void DSSAObject::start(int frame)
{
    frame_ = frame;
    flag_ = 0;
}

ARM void DSSAObject::pause(int pause)
{
    if (pause) {
        flag_ |= 1;
    } else {
        flag_ &= ~1;
    }
}

ARM int DSSAObject::isPause()
{
    return (flag_ & 1) != 0;
}

ARM int DSSAObject::isEnd()
{
    return (flag_ & 2) != 0;
}

ARM int DSSAObject::isEnable()
{
    return data_ != 0;
}

ARM void DSSAObject::setAlpha(dss::Fix32 alpha)
{
    alpha_ = alpha;
}

ARM void DSSAObject::setCurrentFrame(int frame)
{
    frame_ = frame;
    frame_ = dss::clamp<int>(frame, 0, dssaData_.frame_ - 1);
}

ARM dss::Fix32Vector3 DSSAObject::getNullPosition(int index, bool scaled)
{
    int nullIndex = dssaData_.getNullIndex(index);
    dss::Fix32Vector3 position;
    position.vx = (long)dssaData_.getOriginX(nullIndex);
    position.vx *= -1;
    position.vy = (long)dssaData_.getOriginY(nullIndex);
    if (scaled) {
        position.vx *= defaultScale_;
        position.vy *= defaultScale_;
    }
    return position;
}

ARM dss::Vector3<int> DSSAObject::getNullPositionInt(int index)
{
    int nullIndex = dssaData_.getNullIndex(index);
    dss::Vector3<int> position;
    position.vx = (long)dssaData_.getOriginX(nullIndex);
    position.vy = (long)dssaData_.getOriginY(nullIndex);
    return position;
}

ARM void DSSAObject::setHueChange(int hue)
{
    hueChangeFlag_ = hue;
}

ARM void DSSAObject::setDefaultScale2(dss::Fix32 scale)
{
    defaultScale2_ = scale;
}

ARM dss::Fix32 DSSAObject::getDefaultScale2()
{
    return defaultScale2_;
}

ARM void DSSAObject::setDefaultScale(dss::Fix32 scale)
{
    defaultScale_ = scale;
}

ARM dss::Fix32 DSSAObject::getDefaultScale()
{
    return defaultScale_;
}

ARM void DSSAObject::setReverse(int reverse)
{
    if (reverse) {
        flag_ |= 4;
    } else {
        flag_ &= ~4;
    }
}

ARM int DSSAObject::isReverse()
{
    return (flag_ & 4) != 0;
}

ARM void DSSAObject::setupDraw()
{
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    func_0201410c(&scale);
    func_020140e8(&position_);
    func_020140bc();
    func_020163e4();
    if (texture_) {
        ((TextureObject*)texture_)->applyTexImageParam();
        ((TextureObject*)texture_)->applyPlttBase();
    }
    if (calcType_) {
        baseScale_.vx = defaultScale2_ * scale_.vx;
        baseScale_.vy = defaultScale2_ * scale_.vy;
    } else {
        baseScale_.vx = defaultScale2_;
        baseScale_.vy = defaultScale2_;
    }
}

ARM void DSSAObject::setupRoot()
{
    DSSAParts* root = dssaData_.getParts(0);
    int x = root->getPosX() / 4096;
    int y = root->getPosY() / 4096;
    loadBillboardMatrix();
    y *= -1;
    if (calcType_) {
        G3_Scale(defaultScale_.value, defaultScale_.value, FX32_ONE);
    } else {
        dss::Fix32Vector3 scale;
        scale.vx = defaultScale_ * scale_.vx;
        scale.vy = defaultScale_ * scale_.vx;
        if (isReverse()) {
            scale.vx.value = -scale.vx.value;
        }
        G3_Scale(scale.vx.value, scale.vy.value, FX32_ONE);
    }
    if (isOffsetEnable()) {
        x += offsetPosition_.vx.value / 4096;
        y -= offsetPosition_.vy.value / 4096;
    }
    G3_Translate(x * baseScale_.vx.value, y * baseScale_.vy.value, 0);
    G3_Color(0x7fff);
    rootPosition_.vx.value = root->getPosX();
    rootPosition_.vy.value = -root->getPosY();
    rootPosition_.vz = 0L;
    rootPosition_.vx *= defaultScale_;
    rootPosition_.vy *= defaultScale_;
    rootPosition_.vz *= defaultScale_;
    rootPosition_.vx *= baseScale_.vx;
    rootPosition_.vy *= baseScale_.vy;
    rootPosition_.vz *= baseScale_.vz;
}

ARM void DSSAObject::setPriority(int priority)
{
    priorityShift_ = priority;
}

ARM void DSSAObject::setupTRS(DSSAParts* parts)
{
    int index = parts->getPartsIndex();
    posY_ *= -1;
    sizeY_ *= -1;
    dss::Fix32Vector3 pos;
    pos.vx.value = posX_;
    pos.vy.value = posY_;
    pos.vz.value = 0;
    dss::Fix32Vector3 scale;
    scale.vx.value = scaleX_;
    scale.vy.value = scaleY_;
    scale.vz.value = 0;
    if (isOffsetEnable()) {
        scale.vx *= offsetScale_.vx;
        scale.vy *= offsetScale_.vy;
        scale.vz *= offsetScale_.vz;
        if (offsetAngle_ != 0) {
            dss::Fix32Vector3 local = pos - offsetOrigin_;
            dss::Matrix43 rot;
            rot.setRotZ(offsetAngle_);
            dss::Fix32Vector3 rotated = rot * local;
            dss::Fix32Vector3 moved = rotated + offsetOrigin_;
            pos = moved;
            pos.vx *= offsetScale_.vx;
            pos.vy *= offsetScale_.vy;
            pos.vz *= offsetScale_.vz;
            angle_ = (unsigned short)(angle_ + offsetAngle_);
        }
    }
    dss::Fix32Vector3 trans;
    if (baseScale_.vx == dss::Fix32(FX32_ONE)) {
        trans.vx.value = pos.vx.value - sizeX_ / 2;
        trans.vy.value = pos.vy.value - sizeY_ / 2;
    } else {
        trans.vx.value = ((pos.vx.value - sizeX_ / 2) * baseScale_.vx.value) >> 12;
        trans.vy.value = ((pos.vy.value - sizeY_ / 2) * baseScale_.vy.value) >> 12;
    }
    G3_Translate(trans.vx.value, trans.vy.value, priority_ * (1 << priorityShift_));
    G3_Translate(dssaData_.getOriginX(index) * baseScale_.vx.value, -(dssaData_.getOriginY(index) * baseScale_.vy.value), 0);
    G3_RotZ(FX_SinIdx(angle_), FX_CosIdx(angle_));
    G3_Scale(scale.vx.value, scale.vy.value, FX32_ONE);
    G3_Translate(-(dssaData_.getOriginX(index) * baseScale_.vx.value), dssaData_.getOriginY(index) * baseScale_.vy.value, 0);
    if (baseScale_.vx == dss::Fix32(FX32_ONE)) {
        G3_Scale(sizeX_, sizeY_, FX32_ONE);
    } else {
        G3_Scale((sizeX_ * baseScale_.vx.value) >> 12, (sizeY_ * baseScale_.vy.value) >> 12, FX32_ONE);
    }
}

// texture area trace (compiled out)
inline void printArea(int bottom, int right, int top, int left) {}

ARM void DSSAObject::drawParts(DSSAParts* parts)
{
    setupTRS(parts);
    int index = parts->getPartsIndex();
    int left;
    int top;
    int right;
    int bottom;
    if (parts->getFlipX() && parts->getFlipY()) {
        left = (dssaData_.getAreaRight(index) - 1) << 12;
        top = (dssaData_.getAreaBottom(index) - 1) << 12;
        right = dssaData_.getAreaLeft(index) << 12;
        bottom = dssaData_.getAreaTop(index) << 12;
        printArea(dssaData_.getAreaTop(index), dssaData_.getAreaLeft(index), dssaData_.getAreaBottom(index), dssaData_.getAreaRight(index));
    } else if (parts->getFlipX()) {
        left = (dssaData_.getAreaRight(index) - 1) << 12;
        top = dssaData_.getAreaTop(index) << 12;
        right = dssaData_.getAreaLeft(index) << 12;
        bottom = dssaData_.getAreaBottom(index) << 12;
        printArea(dssaData_.getAreaBottom(index), dssaData_.getAreaLeft(index), dssaData_.getAreaTop(index), dssaData_.getAreaRight(index));
    } else if (parts->getFlipY()) {
        left = dssaData_.getAreaLeft(index) << 12;
        top = (dssaData_.getAreaBottom(index) - 1) << 12;
        right = dssaData_.getAreaRight(index) << 12;
        bottom = dssaData_.getAreaTop(index) << 12;
        printArea(dssaData_.getAreaTop(index), dssaData_.getAreaRight(index), dssaData_.getAreaBottom(index), dssaData_.getAreaLeft(index));
    } else {
        left = dssaData_.getAreaLeft(index) << 12;
        top = dssaData_.getAreaTop(index) << 12;
        right = dssaData_.getAreaRight(index) << 12;
        bottom = dssaData_.getAreaBottom(index) << 12;
        printArea(dssaData_.getAreaBottom(index), dssaData_.getAreaRight(index), dssaData_.getAreaTop(index), dssaData_.getAreaLeft(index));
    }
    G3_Begin(1);
    G3_TexCoord(left, bottom);
    G3_Vtx(0, FX32_ONE, 0);
    G3_TexCoord(right, bottom);
    G3_Vtx(FX32_ONE, FX32_ONE, 0);
    G3_TexCoord(right, top);
    G3_Vtx(FX32_ONE, 0, 0);
    G3_TexCoord(left, top);
    G3_Vtx(0, 0, 0);
    G3_End();
}

ARM void DSSAObject2D::setupDraw()
{
    func_020140e8(&position_);
    func_020140bc();
    func_020163e4();
    func_020163e4();
    G3_Viewport(0, 0, 255, 191);
    func_0200e284(0, 192 << FX32_SHIFT, 0, 256 << FX32_SHIFT, -1024 << FX32_SHIFT, 1024 << FX32_SHIFT, 2 * FX32_ONE, 1, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
    VecFx32 camPos = { 0, 0, 100 << FX32_SHIFT };
    VecFx32 camUp = { 0, FX32_ONE, 0 };
    VecFx32 target = { 0, 0, 0 };
    func_0200e2bc(&camPos, &camUp, &target, 1, NULL);
    if (texture_) {
        ((TextureObject*)texture_)->applyTexImageParam();
        ((TextureObject*)texture_)->applyTexImageParam();
    }
    baseScale_.vx = 1L;
    baseScale_.vy = 1L;
    baseScale_.vz = 1L;
}

ARM void DSSAObject2D::setupRoot()
{
    DSSAParts* root = dssaData_.getParts(0);
    int x = root->getPosX() / 4096;
    int y = root->getPosY() / 4096;
    isReverse();
    G3_Scale(FX32_ONE, FX32_ONE, FX32_ONE);
    G3_Translate((x + 128) * baseScale_.vx.value, (y + 96) * baseScale_.vy.value, 0);
    G3_Color(0x7fff);
}

ARM void DSSAObject2D::setupTRS(DSSAParts* parts)
{
    int index = parts->getPartsIndex();
    int z = priority_ << 12;
    int y = (baseScale_.vy.value >> 12) * (posY_ - sizeY_ / 2);
    y += position_.vy.value;
    int x = (baseScale_.vx.value >> 12) * (posX_ - sizeX_ / 2);
    G3_Translate(x + position_.vx.value, y, z);
    G3_Translate(dssaData_.getOriginX(index) * baseScale_.vx.value, dssaData_.getOriginY(index) * baseScale_.vy.value, 0);
    G3_RotZ(-FX_SinIdx(angle_), FX_CosIdx(angle_));
    G3_Scale(scaleX_, scaleY_, FX32_ONE);
    G3_Translate(-(dssaData_.getOriginX(index) * baseScale_.vx.value), -(dssaData_.getOriginY(index) * baseScale_.vy.value), 0);
    G3_Scale(sizeX_ * (baseScale_.vx.value >> 12), sizeY_ * (baseScale_.vy.value >> 12), FX32_ONE);
}

ARM void DSSAObject2D::drawParts(DSSAParts* parts)
{
    setupTRS(parts);
    int index = parts->getPartsIndex();
    int left;
    int top;
    int right;
    int bottom;
    if (parts->getFlipX() && parts->getFlipY()) {
        left = dssaData_.getAreaRight(index) << 12;
        top = dssaData_.getAreaBottom(index) << 12;
        right = dssaData_.getAreaLeft(index) << 12;
        bottom = dssaData_.getAreaTop(index) << 12;
    } else if (parts->getFlipX()) {
        left = dssaData_.getAreaRight(index) << 12;
        top = dssaData_.getAreaTop(index) << 12;
        right = dssaData_.getAreaLeft(index) << 12;
        bottom = dssaData_.getAreaBottom(index) << 12;
    } else if (parts->getFlipY()) {
        left = dssaData_.getAreaLeft(index) << 12;
        top = dssaData_.getAreaBottom(index) << 12;
        right = dssaData_.getAreaRight(index) << 12;
        bottom = dssaData_.getAreaTop(index) << 12;
    } else {
        left = dssaData_.getAreaLeft(index) << 12;
        top = dssaData_.getAreaTop(index) << 12;
        right = dssaData_.getAreaRight(index) << 12;
        bottom = dssaData_.getAreaBottom(index) << 12;
    }
    G3_Begin(1);
    G3_TexCoord(left, bottom);
    G3_Vtx(0, FX32_ONE, 0);
    G3_TexCoord(right, bottom);
    G3_Vtx(FX32_ONE, FX32_ONE, 0);
    G3_TexCoord(right, top);
    G3_Vtx(FX32_ONE, 0, 0);
    G3_TexCoord(left, top);
    G3_Vtx(0, 0, 0);
    G3_End();
}

// DQ VI
ARM void DSSAObject::initOffset()
{
    Init();
}

// DQ VI
ARM void DSSAObject::setOffset(const dss::Fix32Vector3& origin, const dss::Fix32Vector3& position, const dss::Fix32Vector3& scale, int trans, short angle)
{
    offsetOrigin_ = origin;
    offsetPosition_ = position;
    offsetScale_ = scale;
    offsetTrans_ = trans;
    offsetAngle_ = angle;
}

// DQ VI
ARM void DSSAObject::Init()
{
    offsetOrigin_.set(0, 0, 0);
    offsetPosition_.set(0, 0, 0);
    offsetScale_.set(1, 1, 1);
    offsetTrans_ = 31;
    offsetAngle_ = 0;
}

// DQ VI
ARM void DSSAObject::setOffsetEnable(bool enable)
{
    if (enable) {
        flag_ |= 8;
    } else {
        flag_ &= ~8;
    }
}

// DQ VI
ARM bool DSSAObject::isOffsetEnable()
{
    return (flag_ & 8) != 0;
}

// Never called (dead-stripped): materializes the three unreferenced scalar constants in front of the
// camera vectors in .rodata, created last like the original's
static const int s_unusedFx32OneA = FX32_ONE;
static const int s_unusedFx32Hundred = 100 << FX32_SHIFT;
static const int s_unusedFx32OneB = FX32_ONE;

ARM const int* unusedGetFx32Const(int index)
{
    if (index == 0) {
        return &s_unusedFx32OneA;
    }
    if (index == 1) {
        return &s_unusedFx32Hundred;
    }
    return &s_unusedFx32OneB;
}
