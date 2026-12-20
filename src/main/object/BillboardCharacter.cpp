#pragma ipa file
#define BILLBOARD_CHARACTER_TU
// dead-stripped weak vtable (0x14 bytes): sets the order of the objects in mwcc's list
struct BillboardCharacterWeakVtable0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
};

#include "main/dss/Position.hpp"

#include "main/object/DisplayCharacter.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/ShadowPolygon.hpp"
#include "main/dss/TextureObject.hpp"
#include "nitro/fx/fx_atan.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/os.hpp"
#pragma explicit_zero_data on


namespace dss {
    template <>
    ARM inline Vector3<Fix16>::Vector3();
}



inline dss::Vector2<dss::Fix16>::Vector2(dss::Fix16 x, dss::Fix16 y)
{
    vx = x;
    vy = y;
}

inline PolygonQuadVertex::PolygonQuadVertex(const dss::Vector3<dss::Fix16>& v0, const dss::Vector3<dss::Fix16>& v1,
                                          const dss::Vector3<dss::Fix16>& v2, const dss::Vector3<dss::Fix16>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

inline void BillboardTexCoord::set(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
                                      const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

inline BillboardQuadTexCoord::BillboardQuadTexCoord(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
                                                      const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
{
    set(v0, v1, v2, v3);
}

ARM BillboardCharacter::BillboardCharacter() : direction_(0), flag_(0)
{
    width_ = 0x20;
    height_ = 0x20;
    flag_ = 0;
    texture_ = NULL;
}

ARM void DisplayCharacter::setCharacterSize(int width, int height)
{
    width_ = width;
    height_ = height;
}

static unsigned short s_rotationX = 0;
static long s_zeroLeftBottom = 0;
static float s_scaleInit = 1.915f;
dss::BitFlag<unsigned char> BillboardCharacter::allFlag_(BillboardCharacter::FLAG_ANIM);
static dss::Fix32 s_scale(s_scaleInit);
dss::Camera* BillboardCharacter::baseCamera_;
BillboardAnimationFrame BillboardCharacter::animation_[] = {
    { 0, 12 },
    { 1, 12 },
    { 2, 12 },
    { 1, 12 },
    { -1, -1 },
};
static long s_zeroVx = 0;
static int s_shadowType;
static float s_sleepScaleInit = 1.927f;
static TextureObject* s_shadowTexture;
char g_chara_scale_flag;
static long s_zeroRightBottom = 0;

ARM void BillboardCharacter::setupTextures(void* data)
{
    textureNum_ = getArchiveFileCount(data);
    for (int i = 0; i < textureNum_; i++) {
        textures_[i] = getArchiveFile(data, i);
    }
    OS_Wait();
    dss::Fix16 right;
    dss::Fix16 left;
    dss::Fix16 top;
    right.value = (width_ << 12) / 100;
    left.value = -right.value;
    top.value = ((height_ << 12) / 100) * 2;
    dss::Vector2<dss::Fix16> leftBottom(left, s_zeroLeftBottom);
    dss::Vector2<dss::Fix16> rightBottom(right, s_zeroRightBottom);
    dss::Vector2<dss::Fix16> rightTop(right, top);
    dss::Vector2<dss::Fix16> leftTop(left, top);
    dss::Vector2<dss::Fix32> texCoordLeftTop(0L, 0L);
    dss::Vector2<dss::Fix32> texCoordRightTop(width_, 0L);
    dss::Vector2<dss::Fix32> texCoordRightBottom(width_, height_);
    dss::Vector2<dss::Fix32> texCoordLeftBottom(0L, height_);
    BillboardVertex vertex;
    vertex.v[0] = leftBottom;
    vertex.v[1] = rightBottom;
    vertex.v[2] = rightTop;
    vertex.v[3] = leftTop;
    BillboardTexCoord texCoord;
    texCoord.set(texCoordLeftBottom, texCoordRightBottom, texCoordRightTop, texCoordLeftTop);
    setupBillboard(&vertex, &texCoord, textures_[0]);
    textureIndex_ = -1;
}


ARM void BillboardCharacter::resetTexture()
{
    setupTextures(data_.getAddr());
    textureIndex_ = -1;
}

ARM void DisplayCharacter::freeTextureVram()
{
    ((TextureObject*)RenderObject::texture_)->freeVram();
}

ARM void* BillboardCharacter::getTexture(int index)
{
    if (index >= textureNum_) {
        return NULL;
    }
    return textures_[index];
}

ARM void BillboardCharacter::load(const char* name, dss::File::LoadSwitch loadSwitch)
{
    data_.setup(name, loadSwitch, 0);
    initialize();
}

static long s_zeroVy = 0;
static int s_cameraAngle;
dss::Fix32 g_sleepScale(s_sleepScaleInit);
static dss::Vector3<dss::Fix16> s_shadowVertexRightTop(1.0f, 0.0f, 1.0f);
static long s_zeroVz = 0;

ARM void BillboardCharacter::initialize()
{
    enable_ = 1;
    flag_ |= FLAG_DEFAULT;
    setupTextures(data_.getAddr());
    anmIndex_ = 0;
    anmTime_ = 0;
    textureIndex_ = -1;
    setScale(s_scale);
    dss::Fix32Vector3 scale = CharacterShadow::getShadowScale();
    shadowScale_.vx.value = scale.vx.value * width_ / 32;
    shadowScale_.vy.value = scale.vy.value * width_ / 32;
    shadowScale_.vz.value = scale.vz.value * width_ / 32;
    shadow_.setup(0);
}

ARM void BillboardCharacter::cleanup()
{
    removeRender();
    releaseTexture();
    data_.cleanup();
    shadow_.cleanup();
    enable_ = 0;
    flag_ = 0;
}

static dss::Vector3<dss::Fix16> s_shadowVertexRightBottom(1.0f, 0.0f, -1.0f);
static dss::Vector3<dss::Fix16> s_shadowVertexLeftBottom(-1.0f, 0.0f, -1.0f);
static dss::Vector3<dss::Fix16> s_shadowVertexLeftTop(-1.0f, 0.0f, 1.0f);
static dss::Vector2<dss::Fix32> s_shadowTexCoordLeftTop(0L, 0L);
static dss::Vector2<dss::Fix32> s_shadowTexCoordLeftBottom(0L, 0x20L);
static unsigned short s_rotationZ = 0;
int BillboardCharacter::allAnimLock;
static dss::Vector2<dss::Fix32> s_shadowTexCoordRightBottom(0x20L, 0x20L);
static dss::Vector2<dss::Fix32> s_shadowTexCoordRightTop(0x20L, 0L);
namespace dss {
    template <>
    ARM inline Vector3<Fix16>::Vector3() : vy(s_zeroVy), vx(s_zeroVx), vz(s_zeroVz)
    {
    }
}

static PolygonQuadVertex s_shadowVertex(s_shadowVertexRightTop, s_shadowVertexRightBottom, s_shadowVertexLeftBottom,
                                       s_shadowVertexLeftTop);
static BillboardQuadTexCoord s_shadowTexCoord(s_shadowTexCoordLeftTop, s_shadowTexCoordLeftBottom, s_shadowTexCoordRightBottom,
                                             s_shadowTexCoordRightTop);

ARM void BillboardCharacter::draw()
{
    if (!enable_) {
        return;
    }
    setScale(s_scale);
    scaleByCameraDistance(s_scale);
    setCameraDirection();
    if (flag_ & FLAG_ANIM_PALLET) {
        applyTexturePaletteRgbRate((TextureObject*)texture_, paletteRgbRate_);
    }
    if (flag_ & FLAG_SHADOW) {
        shadow_.setScale(shadowScale_);
        shadow_.draw();
    }
    if (!(flag_ & FLAG_SHADOW_ONLY)) {
        Billboard::draw();
    }
}

ARM void BillboardCharacter::execute()
{
    if (allAnimLock == 1) {
        return;
    }
    if (flag_ & FLAG_SLEEP) {
        return;
    }
    if (flag_ & FLAG_ANIM_NEUTRAL) {
        if (!(allFlag_.flag_ & FLAG_ANIM)) {
            return;
        }
    } else if (!(flag_ & FLAG_ANIM)) {
        return;
    }
    if (flag_ & FLAG_WRIGGLE) {
        anmTime_ += 2;
    } else {
        anmTime_ += 1;
    }
    if (anmTime_ >= animation_[anmIndex_].time) {
        anmTime_ = 0;
        anmIndex_++;
        if (animation_[anmIndex_].index == -1) {
            anmTime_ = 0;
            anmIndex_ = 0;
        }
    }
    startAnimation(anmIndex_);
}

static unsigned short s_rotationY = 0;

ARM void BillboardCharacter::startAnimation(int index)
{
    uvOffset.vx.value = (width_ * animation_[index].index) << 12;
    texCoordOffset_.vx.value = uvOffset.vx.value;
    texCoordOffset_.vy.value = uvOffset.vy.value;
}

ARM void BillboardCharacter::setRotate(unsigned short direction)
{
    direction_ = direction;
}

ARM unsigned short BillboardCharacter::getRotate()
{
    return direction_;
}

static DataObject s_shadowData;
static dss::Fix32Vector3 s_shadowScale(0.347f, 10.0f, 0.206f);
static dss::Vector3<short> s_unused;

ARM void BillboardCharacter::selectDirectionTexture(int index)
{
    if (textureIndex_ == index && !(flag_ & FLAG_RELOAD)) {
        return;
    }
    textureIndex_ = index;
    changeTexture((int)textures_[index]);
    flag_ &= ~FLAG_RELOAD;
}

// mobile global that nothing uses here: dead-stripped (own section), but part of the pooled data layout

static int s_shadowEnable = 1;
static dss::Vector3<dss::Fix16> s_sideVertex[4];
static dss::Fix32Vector3 s_sideDirection[32];

ARM void BillboardCharacter::setCameraDirection()
{
    int cmrDir = s_cameraAngle;
    dispDirection_ = cmrDir - direction_ + 0x10000;
    dispDirection_ = (unsigned short)dispDirection_;
    if (textureNum_ == 4) {
        dispDirection_ = (unsigned short)(dispDirection_ + 0x2000);
        for (int i = 0; i < 4; i++) {
            int area = i * 0x4000 + 0x4000;
            if (area > dispDirection_) {
                if (flag_ & FLAG_SLEEP) {
                    if (i == 0) {
                        i = 2;
                    }
                    selectDirectionTexture(i);
                    reverse_ = i % 2;
                } else {
                    selectDirectionTexture(i);
                }
                break;
            }
        }
    } else if (!(flag_ & FLAG_SLEEP)) {
        dispDirection_ = (unsigned short)(dispDirection_ + 0x1000);
        for (int i = 0; i < 8; i++) {
            int area = i * 0x2000 + 0x2000;
            if (area > dispDirection_) {
                selectDirectionTexture(i);
                break;
            }
        }
    } else {
        dispDirection_ = (unsigned short)(dispDirection_ + 0x2000);
        for (int i = 0; i < 4; i++) {
            int area = i * 0x4000 + 0x4000;
            if (area > dispDirection_) {
                if (i == 0) {
                    i = 2;
                }
                selectDirectionTexture(i * 2);
                reverse_ = i % 2;
                break;
            }
        }
    }
    if (!CharacterShadow::isShadowEnable()) {
        return;
    }
    dss::Vector3<unsigned short> rotation;
    rotation.set(s_rotationX, s_rotationY, s_rotationZ);
    rotation.vy = cmrDir;
    shadow_.setRotationIdx(rotation);
}


ARM void BillboardCharacter::setPosition(const dss::Fix32Vector3& position)
{
    Position::setPosition(position);
    if (flag_ & FLAG_STAY) {
        shadow_.setPosition(position_);
    }
}

ARM void DisplayCharacter::setShadowPos(dss::Fix32Vector3& pos)
{
    shadow_.setPosition(pos);
}

ARM void DisplayCharacter::setShadowType(int type)
{
    CharacterShadow::setShadowType(type);
}

ARM void DisplayCharacter::setShadowAlpha(int alpha)
{
    shadow_.setAlpha(alpha);
}

ARM void BillboardCharacter::setDisplayEnable(int flag)
{
    if (flag) {
        flag_ |= FLAG_DISPLAY;
    } else {
        flag_ &= ~FLAG_DISPLAY;
    }
}

ARM void BillboardCharacter::setVisibleFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_VISIBLE;
    } else {
        flag_ &= ~FLAG_VISIBLE;
    }
}

ARM int BillboardCharacter::isVisible()
{
    return (flag_ & FLAG_VISIBLE) ? 1 : 0;
}

ARM bool BillboardCharacter::isDisplayEnable()
{
    return (flag_ & FLAG_DISPLAY) ? true : false;
}

ARM void DisplayCharacter::setShadowStay(int flag)
{
    if (flag) {
        flag_ |= FLAG_STAY;
    } else {
        flag_ &= ~FLAG_STAY;
    }
}

ARM void BillboardCharacter::setAnimFlag(int flag)
{
    if (flag == 1) {
        flag_ |= FLAG_ANIM;
        flag_ &= ~FLAG_ANIM_NEUTRAL;
    } else if (flag == 2) {
        flag_ &= ~FLAG_ANIM;
        flag_ |= FLAG_ANIM_NEUTRAL;
    } else {
        flag_ &= ~FLAG_ANIM;
        flag_ &= ~FLAG_ANIM_NEUTRAL;
    }
}

ARM void BillboardCharacter::setNearFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_NEAR;
    } else {
        flag_ &= ~FLAG_NEAR;
    }
}

ARM void DisplayCharacter::setShadowFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_SHADOW;
    } else {
        flag_ &= ~FLAG_SHADOW;
    }
}

ARM void DisplayCharacter::setShadowOnlyFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_SHADOW_ONLY;
    } else {
        flag_ &= ~FLAG_SHADOW_ONLY;
    }
}

ARM void DisplayCharacter::setSleepFlag(int flag)
{
    if (!flag) {
        flag_ &= ~FLAG_SLEEP;
        return;
    }
    anmIndex_ = 1;
    startAnimation(1);
    flag_ |= FLAG_SLEEP;
}

ARM void BillboardCharacter::setWriggleFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_WRIGGLE;
    } else {
        flag_ &= ~FLAG_WRIGGLE;
    }
}

static PolygonVertex s_side;

ARM void BillboardCharacter::scaleByCameraDistance(dss::Fix32 scale)
{
    dss::Fix32Vector3& cameraPosition = baseCamera_->getPosition();
    fx32 rate = FX_Sqrt(FX_Divide(cameraPosition.lengthsq(*getPosition()).value, baseCamera_->getDistanceSq().value));
    setScale(dss::Fix32(FX_Mul(scale.value, rate)));
}

static ShadowPolygon s_shadowPolygons[32];

ARM void BillboardCharacter::setCamera(dss::Camera* camera)
{
    baseCamera_ = camera;
}

// unreferenced (dead-stripped): with it, mwcc's sorted object list gives the ROM .bss order
char BillboardCharacter_unused1[128];

ARM dss::Camera* BillboardCharacter::getBaseCamera()
{
    return baseCamera_;
}

ARM void BillboardCharacter::setCharacterScale(const dss::Fix32& scale)
{
    s_scale = scale;
}

ARM void BillboardCharacter::setAllCharaAnim(int flag)
{
    if (flag) {
        allFlag_.flag_ |= FLAG_ANIM;
    } else {
        allFlag_.flag_ &= ~FLAG_ANIM;
    }
}

ARM bool BillboardCharacter::isAllAnimation()
{
    return allFlag_.check(FLAG_ANIM);
}

ARM void DisplayCharacter::setPaletteRgbRate(const dss::Fix32Vector3* rate)
{
    paletteRgbRate_ = *rate;
}

ARM void DisplayCharacter::setAnimPalletFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_ANIM_PALLET;
    } else {
        flag_ &= ~FLAG_ANIM_PALLET;
    }
}

ARM void DisplayCharacter::requestReload()
{
    flag_ |= FLAG_RELOAD;
    shadow_.cleanup();
    shadow_.setup(0);
}

ARM void DisplayCharacter::setCurrentFrame(int frame)
{
    anmTime_ = 0;
    anmIndex_ = frame;
    startAnimation(frame);
}

ARM void BillboardCharacter::updateCameraAngle()
{
    dss::Fix32Vector3 direction = baseCamera_->getDirection();
    s_cameraAngle = FX_Atan2Idx(direction.vx.value, direction.vz.value);
}

ARM CharacterShadow::CharacterShadow()
{
}

ARM CharacterShadow::~CharacterShadow()
{
}

ARM void BillboardCharacter::reloadShadowTexture()
{
    releaseShadowTexture();
    loadShadowTexture();
}

ARM void BillboardCharacter::loadShadowTexture()
{
    s_shadowData.setup("data/common.tex", 0, 0);
    s_shadowTexture = (TextureObject*)s_shadowData.getAddr();
    s_shadowTexture->loadToVram(1);
    dss::Matrix43 matrix;
    dss::Fix32Vector3 direction;
    dss::Fix32Vector3 work;
    direction.set(1.0f, 0.0f, 0.0f);
    s_sideDirection[0] = direction;
    for (int i = 1, angle = 0x2000; i < 9; angle += 0x2000, i++) {
        matrix.setRotY(angle);
        s_sideDirection[i] = matrix * direction;
    }
    for (int i = 0; i < 8; i++) {
        s_sideVertex[0].vx = s_sideDirection[i].vx;
        s_sideVertex[0].vy = s_sideDirection[i].vy;
        s_sideVertex[0].vz = s_sideDirection[i].vz;
        s_sideVertex[0].vy = -2.0f;
        s_sideVertex[1].vx = s_sideDirection[i + 1].vx;
        s_sideVertex[1].vy = s_sideDirection[i + 1].vy;
        s_sideVertex[1].vz = s_sideDirection[i + 1].vz;
        s_sideVertex[1].vy = -2.0f;
        s_sideVertex[2].vx = s_sideDirection[i + 1].vx;
        s_sideVertex[2].vy = s_sideDirection[i + 1].vy;
        s_sideVertex[2].vz = s_sideDirection[i + 1].vz;
        s_sideVertex[2].vy = 2.0f;
        s_sideVertex[3].vx = s_sideDirection[i].vx;
        s_sideVertex[3].vy = s_sideDirection[i].vy;
        s_sideVertex[3].vz = s_sideDirection[i].vz;
        s_sideVertex[3].vy = 2.0f;
        s_side.v[0] = s_sideVertex[0];
        s_side.v[1] = s_sideVertex[1];
        s_side.v[2] = s_sideVertex[2];
        s_side.v[3] = s_sideVertex[3];
        s_shadowPolygons[i].setVertex(&s_side);
        s_shadowPolygons[i].setScale(s_shadowScale);
        s_shadowPolygons[0].setVolumeVertex(i, &s_side);
    }
}

ARM void BillboardCharacter::releaseShadowTexture()
{
    s_shadowTexture->freeVram();
    s_shadowData.cleanup();
}

ARM void CharacterShadow::setup(int type)
{
    s_shadowType = type;
    setVertex(&s_shadowVertex);
    setTexCoord(&s_shadowTexCoord);
    texture_ = s_shadowTexture;
    setAlpha(12);
    position_.vy.value = 0x400;
    setScale(s_shadowScale);
}

ARM void CharacterShadow::cleanup()
{
}

ARM void CharacterShadow::draw()
{
    if (!s_shadowEnable || !alpha_) {
        return;
    }
    if (s_shadowType == 0) {
        fx32 x = position_.vx.value;
        fx32 z = position_.vz.value;
        fx32 s = FX_SinIdx(rotationIdx_.vy);
        fx32 c = FX_CosIdx(rotationIdx_.vy);
        position_.vx.value += s / 16;
        position_.vz.value += c / 16;
        PolygonObject::draw();
        position_.vx.value = x;
        position_.vz.value = z;
        return;
    }
    s_shadowPolygons[0].setRotationIdx(rotationIdx_);
    s_shadowPolygons[0].setPosition(position_);
    s_shadowPolygons[0].drawVolume();
}

ARM void CharacterShadow::setShadowType(int type)
{
    s_shadowType = type;
}

ARM int CharacterShadow::isShadowEnable()
{
    return s_shadowEnable;
}

ARM dss::Fix32Vector3 CharacterShadow::getShadowScale()
{
    return s_shadowScale;
}

ARM void CharacterShadow::setPosition(const dss::Fix32Vector3& position)
{
    position_.vx.value = position.vx.value;
    position_.vy.value = position.vy.value + 0x80;
    position_.vz.value = position.vz.value;
}

#include "main/dss/DssVectorDefault.hpp"


inline void BillboardCharacterWeakVtable0::f0()
{
}

inline void BillboardCharacterWeakVtable0::f1()
{
}

inline void BillboardCharacterWeakVtable0::f2()
{
}

void BillboardCharacter_weakVtable0()
{
    BillboardCharacterWeakVtable0 unused;
}