#pragma ipa file
#pragma thumb on
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/util/PartUtility.hpp"
#include "main/leveldata/ParticleData.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "ov001/town/riseup/TownRiseupExhibit.hpp"
#include "nitro/fx/fx_trig.h"


inline twn::BillboardCorners::BillboardCorners(const dss::Vector2<dss::Fix16>& v0, const dss::Vector2<dss::Fix16>& v1,
                                                   const dss::Vector2<dss::Fix16>& v2, const dss::Vector2<dss::Fix16>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

inline bool cmn::CommonParticle::isDelete()
{
    return phase == 5;
}

inline void BillboardTexCoord::set(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
                                      const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
{
    v[0] = v0;
    v[1] = v1;
    v[2] = v2;
    v[3] = v3;
}

namespace cmn
{
    inline int p_rand(int max)
    {
        return DssRand::rand(max);
    }
} // namespace cmn

static dss::Vector2<dss::Fix16> xyLeftBottom(-0.24f, -0.24f);
static int s_yRange = 0xffff;
static int s_xRange = 0xffff;
char CommonParticleEmitter_unused0[0x20];
static dss::Vector2<dss::Fix16> xyRightBottom(0.24f, -0.24f);
static dss::Vector2<dss::Fix16> xyRightTop(0.24f, 0.24f);
static dss::Vector2<dss::Fix16> xyLeftTop(-0.24f, 0.24f);
static twn::BillboardCorners xy(xyLeftBottom, xyRightBottom, xyRightTop, xyLeftTop);
static TextureObject* s_texture[3];
char CommonParticleEmitter_unused1[0x60];
static DataObject s_dataObject[3];
static int s_maxPattern;
static int s_xDownRange = -s_xRange / 2, s_xUpRange = s_xRange / 2;
static int s_yDownRange = -s_yRange * 7 / 8;
char CommonParticleEmitter_unused2[0xc];
char CommonParticleEmitter_unused3[0x30];
static int s_animWait = 8;
static VecFx32* s_lookDir;
static int s_zRange = 0xffff;
static int s_yUpRange = s_yRange / 8;
static int s_maxAnim[3];
static int s_zDownRange = -s_zRange / 2, s_zUpRange = s_zRange / 2;
static dss::Fix32 s_viewCos(0xfc2);
static BillboardTexCoord s_texCoord[8];

THUMB cmn::CommonParticle::CommonParticle()
{
}

THUMB cmn::CommonParticle::~CommonParticle()
{
}

namespace cmn
{
    THUMB static void setYRange(int range)
    {
        s_yRange = range;
        s_yDownRange = -range * 7 / 8;
        s_yUpRange = range / 8;
    }
} // namespace cmn

THUMB static void loadParticleTexture(int type)
{
    char filename[0x80];
    dq6::level::ParticleData* data = (dq6::level::ParticleData*)dq6::level::ParticleData::binary_.getRecord(
        type, dq6::level::ParticleData::addr_, dq6::level::ParticleData::filename_, dq6::level::ParticleData::loadSwitch_);
    dss::sprintf_s(filename, sizeof(filename), "data/particle/%s.tex", data->texture);
    s_dataObject[0].setup(filename, 1, 0);
    s_maxAnim[0] = (char)(data->bits & 7) - 1;
    s_maxPattern = (char)((data->bits & 0x38) >> 3) - 1;
    for (int i = 0; i < s_maxPattern + 1; i++) {
        s_texture[i] = (TextureObject*)s_dataObject[i].getAddr();
        s_texture[i]->loadToVram(1);
    }
}

THUMB static void releaseParticleTexture()
{
    for (int i = 0; i < s_maxPattern + 1; i++) {
        s_texture[i]->freeVram();
        s_dataObject[i].cleanup();
    }
}

THUMB void cmn::CommonParticle::setup()
{
    pattern = 0;
    for (int i = 0; i < 8; i++) {
        dss::Vector2<dss::Fix32> uvLeftTop(i * 16, 0);
        dss::Vector2<dss::Fix32> uvRightTop((i + 1) * 16, 0);
        dss::Vector2<dss::Fix32> uvRightBottom((i + 1) * 16, 16);
        dss::Vector2<dss::Fix32> uvLeftBottom(i * 16, 16);
        s_texCoord[i].set(uvLeftBottom, uvRightBottom, uvRightTop, uvLeftTop);
    }
    setVertex(&xy);
    setTexCoord(s_texCoord);
    setPolygonID(0x3c);
    if (s_maxPattern != 0) {
        pattern = DssRand::rand(s_maxPattern);
    }
    texture_ = s_texture[pattern];
    setAlpha(0);
    alpha_ = 0;
    frame = 0;
    anim = 0;
    phase = 1;
}

THUMB void cmn::CommonParticle::startRandomAnimation()
{
    frame = 0;
    if (s_maxAnim[pattern] != 0) {
        anim = DssRand::rand(s_maxAnim[pattern]);
    } else {
        anim = 0;
    }
}

THUMB void cmn::CommonParticle::execute()
{
    position_.vx.value += velocity.vx.value;
    position_.vy.value += velocity.vy.value;
    position_.vz.value += velocity.vz.value;
    updateAnimation();
    updateAlpha();
}

THUMB void cmn::CommonParticle::updateAnimation()
{
    int maxAnim = s_maxAnim[pattern];
    if (maxAnim == 0) {
        return;
    }
    if (frame >= s_animWait) {
        anim = (anim + 1) % (maxAnim + 1);
        frame = 0;
        setTexCoord(&s_texCoord[anim]);
    }
    frame++;
}

THUMB void cmn::CommonParticle::updateAlpha()
{
    switch (phase) {
        case 0:
            break;
        case 1:
            alpha_++;
            if (alpha_ > 31) {
                alpha_ = 31;
                phase = 0;
            }
            break;
        case 2:
            if (alpha_ < 1) {
                alpha_ = 0;
                phase = 3;
            } else {
                alpha_--;
            }
            break;
        case 3:
            phase = 1;
            break;
        case 4:
            if (alpha_ <= 1) {
                alpha_ = 0;
                phase = 5;
            } else {
                alpha_--;
                setAlpha(alpha_);
            }
            break;
    }
}

THUMB void cmn::CommonParticle::loopBack(dss::Camera* camera)
{
    dss::Fix32Vector3& target = camera->getTarget();
    if (phase == 3) {
        int distance = target.vx.value - position_.vx.value;
        if (distance < s_xDownRange) {
            position_.vx.value -= s_xRange;
        } else if (distance > s_xUpRange) {
            position_.vx.value += s_xRange;
        }
        distance = target.vy.value - position_.vy.value;
        if (distance < s_yDownRange) {
            position_.vy.value -= s_yRange;
        } else if (distance > s_yUpRange) {
            position_.vy.value += s_yRange;
        }
        distance = target.vz.value - position_.vz.value;
        if (distance < s_zDownRange) {
            position_.vz.value -= s_zRange;
        } else if (distance > s_zUpRange) {
            position_.vz.value += s_zRange;
        }
    } else if (phase != 2) {
        int distance = target.vx.value - position_.vx.value;
        if (distance < s_xDownRange) {
            phase = 2;
        } else if (distance > s_xUpRange) {
            phase = 2;
        }
        distance = target.vy.value - position_.vy.value;
        if (distance < s_yDownRange) {
            phase = 2;
        } else if (distance > s_yUpRange) {
            phase = 2;
        }
        distance = target.vz.value - position_.vz.value;
        if (distance < s_zDownRange) {
            phase = 2;
        } else if (distance > s_zUpRange) {
            phase = 2;
        }
    }
}

THUMB bool cmn::CommonParticle::isInView(dss::Camera* camera)
{
    VecFx32 v;
    dss::Fix32Vector3& pos = camera->getPosition();
    v.x = position_.vx.value - pos.vx.value;
    v.y = position_.vy.value - pos.vy.value;
    v.z = position_.vz.value - pos.vz.value;
    VEC_Normalize(&v, &v);
    return VEC_DotProduct(s_lookDir, &v) >= s_viewCos.value;
}

THUMB void cmn::CommonParticle::cleanup()
{
}

THUMB cmn::CommonParticleEmitter::CommonParticleEmitter() : loopBack_(1), enable_(0), stop_(0), particle_(0)
{
}

THUMB cmn::CommonParticleEmitter::~CommonParticleEmitter()
{
}

THUMB cmn::CommonParticleEmitter* cmn::CommonParticleEmitter::getSingleton()
{
    static CommonParticleEmitter s_singleton;
    return &s_singleton;
}

THUMB void cmn::CommonParticleEmitter::initialize()
{
    if (utl::PartUtility::isTownPart()) {
        camera_ = &TownCamera::getSingleton()->camera_;
    } else if (gGlobalSystem.isCurrentPart(11)) {
        camera_ = &curling::CurlingCamera::getSingleton()->camera_;
    }
    int fov = camera_->m_camera0.getFOV2();
    s_viewCos.value = FX_CosIdx(fov * 0x10000 / 360);
}

THUMB void cmn::CommonParticleEmitter::setupParameter(int type)
{
    dq6::level::ParticleData* data = (dq6::level::ParticleData*)dq6::level::ParticleData::binary_.getRecord(
        type, dq6::level::ParticleData::addr_, dq6::level::ParticleData::filename_, dq6::level::ParticleData::loadSwitch_);
    offset_ = 0x10000;
    maxScale_ = data->maxScale;
    minScale_ = data->minScale;
    count_ = data->count;
    baseVelocity_.set(dss::Fix32(data->baseVelocityX), dss::Fix32(data->baseVelocityY), dss::Fix32(data->baseVelocityZ));
    offsetVelocity_.set(dss::Fix32(data->offsetVelocityX), dss::Fix32(data->offsetVelocityY), dss::Fix32(data->offsetVelocityZ));
    setYRange(data->yRange);
}

THUMB void cmn::CommonParticleEmitter::setup(int type)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 velocity;
    dss::Fix32 scl;
    loadParticleTexture(type);
    setupParameter(type);
    stop_ = 0;
    enable_ = 1;
    CommonParticle particle;
    particle_ = (CommonParticle*)allocAppHeap(&g_MainHeap, sizeof(CommonParticle) * 196, 0x20);
    for (int i = 0; i < 196; i++) {
        dss::memcpy(&particle_[i], &particle, sizeof(CommonParticle));
        particle_[i].setup();
        setupParticle(i);
    }
}

THUMB void cmn::CommonParticleEmitter::setupParticle(int index)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 velocity;
    dss::Fix32 scl;
    int range = s_xRange;
    pos.vx.value = p_rand(range) - range / 2;
    range = s_zRange;
    pos.vz.value = p_rand(range) - range / 2;
    pos.vy.value = p_rand(offset_);
    scl.value = minScale_.value + p_rand(maxScale_.value - minScale_.value);
    if (offsetVelocity_.vx.value > 0) {
        velocity.vx.value = baseVelocity_.vx.value + p_rand(offsetVelocity_.vx.value) - offsetVelocity_.vx.value / 2;
    }
    if (offsetVelocity_.vy.value > 0) {
        velocity.vy.value = baseVelocity_.vy.value + p_rand(offsetVelocity_.vy.value) - offsetVelocity_.vy.value / 2;
    }
    if (offsetVelocity_.vz.value > 0) {
        velocity.vz.value = baseVelocity_.vz.value + p_rand(offsetVelocity_.vz.value) - offsetVelocity_.vz.value / 2;
    }
    particle_[index].setPosition(pos);
    particle_[index].setScale(scl);
    particle_[index].velocity = velocity;
    particle_[index].startRandomAnimation();
}

THUMB void cmn::CommonParticleEmitter::cleanup()
{
    for (int i = 0; i < 196; i++) {
        particle_[i].cleanup();
    }
    freeAppHeap(&g_MainHeap, particle_);
    particle_ = 0;
    releaseParticleTexture();
    enable_ = 0;
}

THUMB void cmn::CommonParticleEmitter::terminate()
{
    if (enable_) {
        cleanup();
    }
}

THUMB void cmn::CommonParticleEmitter::reconfiguration()
{
    for (int i = 0; i < 196; i++) {
        setupParticle(i);
    }
}

THUMB void cmn::CommonParticleEmitter::setAlpha(unsigned char alpha)
{
    for (int i = 0; i < 196; i++) {
        particle_[i].setAlpha(alpha);
    }
}

THUMB void cmn::CommonParticleEmitter::execute()
{
    if (!enable_) {
        return;
    }
    if (stop_) {
        return;
    }
    int delCount = 0;
    for (int i = 0; i < count_; i++) {
        particle_[i].execute();
        if (particle_[i].isDelete()) {
            delCount++;
        }
    }
    count_ -= delCount;
}

THUMB void cmn::CommonParticleEmitter::draw()
{
    int polygonID = 0;
    if (!enable_) {
        return;
    }
    int screen = (getDisplayFrame() & 1) == 0 ? 1 : 0;
    s_lookDir = (VecFx32*)&camera_->getCamera(screen)->m_lookDir;
    if (loopBack_) {
        for (int i = 0; i < count_; i++) {
            particle_[i].loopBack(&camera_->m_camera0);
        }
    }
    for (int i = 0; i < count_; i++) {
        if (particle_[i].isInView(camera_->getCamera(screen))) {
            particle_[i].setPolygonID((unsigned char)(polygonID & 0x3f));
            particle_[i].draw();
            polygonID++;
        }
    }
}

THUMB void cmn::CommonParticleEmitter::setCount(int count)
{
    if (!enable_) {
        return;
    }
    if (count_ > count) {
        for (int i = count; i < count_; i++) {
            particle_[i].phase = 4;
        }
    } else {
        for (int i = count; i < count_; i++) {
            particle_[i].phase = 1;
        }
        count_ = count;
    }
}

#include "main/dss/DssVectorDefault.hpp"
