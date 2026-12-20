#include "main/dss/Camera.hpp"
#include "main/dss/Matrix43.hpp"
#include "nitro/fx/fx_trig.h"

namespace dss {
    template <typename T> T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

#pragma explicit_zero_data on
short g_defaultCameraAngle[4] = { 0, 0, 0, 0 };
#pragma explicit_zero_data reset

// DQ VI: the FOV sin / cos table follows the vtable, in the next unit
extern int g_fovSinCosTable[40][2];


THUMB dss::Camera::Camera()
{
    m_noUpdate = 0;
    m_perspective.m_fovySin = 0x424;
    m_perspective.m_fovyCos = 0xf74;
    m_perspective.m_aspect = 0x1555;
    m_perspective.m_near = 0x400;
    m_perspective.m_far = 0xc8000;
    m_scaleW.value = 0x100;
    m_fov2 = 0xa;
    m_distance = 0x10L;
    m_distanceSq = m_distance * m_distance;
}

THUMB void dss::Camera::setup()
{
    m_target_pos.setFix32(0, 0, 0);
    m_angle.vx = g_defaultCameraAngle[0];
    m_angle.vy = g_defaultCameraAngle[1];
    m_angle.vz = g_defaultCameraAngle[2];
    m_distance = 0x10L;
    m_distanceSq = m_distance * m_distance;
    m_up.setFix32(0, 1, 0);
}

THUMB void dss::Camera::calcPosition()
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    rotX.setRotX(m_angle.vx);
    rotY.setRotY(m_angle.vy);
    m_direction.setFix32(0, 0, 1);
    m_direction *= m_distance;
    m_direction = rotX * m_direction;
    m_direction = rotY * m_direction;
    m_pos = m_target_pos + m_direction;
    m_direction = m_direction * -1;
    m_direction.normalize();
}

THUMB void dss::Camera::calcLookDirection()
{
    m_lookDir.vx.value = m_target_pos.vx.value - m_pos.vx.value;
    m_lookDir.vy.value = m_target_pos.vy.value - m_pos.vy.value;
    m_lookDir.vz.value = m_target_pos.vz.value - m_pos.vz.value;
    VEC_Normalize((VecFx32*)&m_lookDir, (VecFx32*)&m_lookDir);
}

THUMB void dss::Camera::applyCamera()
{
    if (m_noUpdate == 0) {
        update();
    }
    calcPosition();
    MTX_PerspectiveW(m_perspective.m_fovySin, m_perspective.m_fovyCos, m_perspective.m_aspect, m_perspective.m_near, m_perspective.m_far, m_scaleW.value, &data_020a67a0.projMtx);
    data_020a67a0.flag &= ~0x50;
    data_020a67a0.camPos.x = m_pos.vx.value;
    data_020a67a0.camPos.y = m_pos.vy.value;
    data_020a67a0.camPos.z = m_pos.vz.value;
    data_020a67a0.camUp.x = m_up.vx.value;
    data_020a67a0.camUp.y = m_up.vy.value;
    data_020a67a0.camUp.z = m_up.vz.value;
    data_020a67a0.camTarget.x = m_target_pos.vx.value;
    data_020a67a0.camTarget.y = m_target_pos.vy.value;
    data_020a67a0.camTarget.z = m_target_pos.vz.value;
    MTX_LookAt((VecFx32*)&m_pos, (VecFx32*)&m_up, (VecFx32*)&m_target_pos, &data_020a67a0.cameraMtx);
    data_020a67a0.flag &= ~0xe8;
}

THUMB void dss::Camera::update()
{
}

THUMB void dss::Camera::setPosition(const Fix32Vector3& pos)
{
    m_pos = pos;
}

THUMB dss::Fix32Vector3& dss::Camera::getPosition()
{
    return m_pos;
}

THUMB void dss::Camera::setTarget(const Fix32Vector3& target)
{
    m_target_pos = target;
}

THUMB dss::Fix32Vector3& dss::Camera::getTarget()
{
    return m_target_pos;
}

THUMB void dss::Camera::setAngle(const Vector3<short>& angle)
{
    m_angle.vx = angle.vx;
    m_angle.vy = angle.vy;
    m_angle.vz = angle.vz;
}

THUMB dss::Vector3<short>& dss::Camera::getAngle()
{
    return m_angle;
}

THUMB void dss::Camera::setDistance(const Fix32& distance)
{
    m_distance = distance;
    m_distanceSq = m_distance * m_distance;
}

THUMB dss::Fix32& dss::Camera::getDistance()
{
    return m_distance;
}

THUMB dss::Fix32& dss::Camera::getDistanceSq()
{
    return m_distanceSq;
}

THUMB dss::Fix32Vector3& dss::Camera::getDirection()
{
    return m_direction;
}

THUMB void dss::Camera::setFOV(unsigned int sin, unsigned int cos)
{
    m_perspective.m_fovySin = sin;
    m_perspective.m_fovyCos = cos;
}

THUMB void dss::Camera::setFOV2(int fovy)
{
    int index = (int)dss::clamp<int>(fovy, 0, 0x4e) / 2;
    m_fov2 = index;
    setFOV(g_fovSinCosTable[index][0], g_fovSinCosTable[index][1]);
}

THUMB int dss::Camera::getFOV2()
{
    return m_fov2 * 2;
}

THUMB void dss::Camera::setScaleW(Fix32 scaleW)
{
    m_scaleW = scaleW;
}

THUMB void dss::Camera::setNear(int value)
{
    m_perspective.m_near = value;
}

THUMB void dss::Camera::setFar(int value)
{
    m_perspective.m_far = value;
}

// DQ VI: places the target from the position and the three angles (Z rolls the up vector)
THUMB void dss::Camera::calcRotXYZ()
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    dss::Matrix43 rot;
    rotX.setRotX(m_angle.vx);
    rotY.setRotY(m_angle.vy);
    m_up.vx.value = -FX_SinIdx(m_angle.vz + 0x8000);
    m_up.vy.value = -FX_CosIdx(m_angle.vz + 0x8000);
    rot = rotX * rotY;
    m_direction.setFix32(0, 0, -10);
    m_direction = rot * m_direction;
    m_target_pos = m_direction * getDistance() + m_pos;
}
