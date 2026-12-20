#pragma ipa file
#include "main/ceremony/CeremonyCamera.hpp"
#include "main/dss/DisplayManager.hpp"
#include "ov004/ceremony/CeremonyStage.hpp"
#include "main/object/BillboardCharacter.hpp"

namespace dq6 {
    const float TOWN_CAMERA_DISTANCE = 39.55f;
}

// The default angle is built from named shorts (the ctor takes const references, the ROM reads them from .data).
// Their definition points give the ROM .data order (fov, y, dir_offset, x, z are equal-size objects of the sorted list).
namespace {
    extern short angleX;
    extern short angleZ;
}

#pragma explicit_zero_data on
static const dss::Fix32Vector3 position(0, 0, 0);
static short fov = 10;
static short angleY = 0;
static short dir_offset = 0x5b0;
static dss::Vector3<short> default_angle(angleX, angleY, angleZ);
static dss::Fix32 distance(dq6::TOWN_CAMERA_DISTANCE);
namespace {
    short angleX = (short)0xde94;
}
static dss::Fix32 offset(2L);
#pragma explicit_zero_data reset

inline void dss::DualCamera::setDistance(Fix32 distance)
{
    m_camera0.setDistance(distance);
    m_camera1.setDistance(distance);
}

inline void dss::DualCamera::setAngle(Vector3<short> angle)
{
    m_camera0.setAngle(angle);
}

inline void dss::DualCamera::setOffset(Fix32 offset)
{
    m_offset = offset;
}

inline void dss::DualCamera::setFOV2(int fovy)
{
    m_camera0.setFOV2(fovy);
    m_camera1.setFOV2(fovy);
}

inline void dss::DualCamera::setScaleW(Fix32 scaleW)
{
    m_camera0.setScaleW(Fix32(scaleW));
    m_camera1.setScaleW(Fix32(scaleW));
}

inline int ceremony::CeremonyStage::getCameraNo(int idx)
{
    return stage_.m_fld.m_camera_no[idx];
}

inline VecFx32* ceremony::CeremonyStage::getCameraPosFX32(int idx)
{
    return &stage_.m_fld.m_x32_camera_pos[idx];
}

inline VecFx32* ceremony::CeremonyStage::getCameraCentFX32(int idx)
{
    return &stage_.m_fld.m_x32_camera_tag[idx];
}

inline VecFx32* ceremony::CeremonyStage::getCameraUpFX32(int idx)
{
    return &stage_.m_fld.m_x32_camera_vec[idx];
}

#pragma thumb on

ceremony::CeremonyCamera::CeremonyCamera()
{
}

ceremony::CeremonyCamera::~CeremonyCamera()
{
}

ceremony::CeremonyCamera* ceremony::CeremonyCamera::getSingleton()
{
    static CeremonyCamera camera_;
    return &camera_;
}

#pragma explicit_zero_data on
namespace {
    short angleZ = 0;
}
#pragma explicit_zero_data reset

void ceremony::CeremonyCamera::initialize()
{
    camera_.setup();
    camera_.setTarget(position, 0);
    camera_.setDistance(distance);
    camera_.setAngle(default_angle);
    camera_.setOffset(offset);
    camera_.m_dirOffset = dir_offset;
    camera_.m_cameraNo = 1;
    camera_.setFOV2(fov);
    camera_.setScaleW(dss::Fix32(0x100));
}

void ceremony::CeremonyCamera::terminate()
{
}

void ceremony::CeremonyCamera::draw()
{
    int no[2];
    no[0] = CeremonyStage::getSingleton()->getCameraNo(0);
    no[1] = CeremonyStage::getSingleton()->getCameraNo(1);
    if (no[0] == 0 && no[1] == 0) {
        camera_.applyCamera();
        return;
    }
    dss::Camera* camera = (getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1;
    int screen = getDisplayFrame() & 1;
    camera->m_pos.vx.value = CeremonyStage::getSingleton()->getCameraPosFX32(screen)->x;
    camera->m_pos.vy.value = CeremonyStage::getSingleton()->getCameraPosFX32(screen)->y;
    camera->m_pos.vz.value = CeremonyStage::getSingleton()->getCameraPosFX32(screen)->z;
    camera->m_up.vx.value = CeremonyStage::getSingleton()->getCameraUpFX32(screen)->x;
    camera->m_up.vy.value = CeremonyStage::getSingleton()->getCameraUpFX32(screen)->y;
    camera->m_up.vz.value = CeremonyStage::getSingleton()->getCameraUpFX32(screen)->z;
    camera->m_target_pos.vx.value = CeremonyStage::getSingleton()->getCameraCentFX32(screen)->x;
    camera->m_target_pos.vy.value = CeremonyStage::getSingleton()->getCameraCentFX32(screen)->y;
    camera->m_target_pos.vz.value = CeremonyStage::getSingleton()->getCameraCentFX32(screen)->z;
    camera_.applyG3d();
    bool sub = !(getDisplayFrame() & 1);
    BillboardCharacter::setCamera(!sub ? &camera_.m_camera0 : &camera_.m_camera1);
}
