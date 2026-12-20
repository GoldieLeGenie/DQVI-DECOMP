#pragma thumb on
#include "ov001/town/camera/ControlNormalEye.hpp"
#include "main/dss/Matrix43.hpp"

static inline void rotate(dss::Matrix43& mtx, dss::Fix32Vector3& vec)
{
    vec = mtx * vec;
}

void twn::ControlNormalEye::setup(int no)
{
    no_ = no;
}

void twn::ControlNormalEye::execute(dss::DualCamera* camera)
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    rotX.setRotX(camera->m_camera0.getAngle().vx);
    rotY.setRotY(camera->m_camera0.getAngle().vy);
    dss::Fix32Vector3 dir(0, 0, 1);
    rotate(rotX, dir);
    rotate(rotY, dir);
    camera->m_camera0.m_direction = dir * -1;
    dir *= camera->m_camera0.getDistance();
    camera->m_camera0.setPosition(camera->m_camera0.getTarget() + dir);
}

void twn::ControlNormalEye::cleanup()
{
    no_ = -1;
}
