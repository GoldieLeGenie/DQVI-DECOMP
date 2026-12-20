#include "ov006/book/BookCamera.hpp"

#pragma thumb on

static dss::Fix32 s_distance((fx32)0x10000);

book::BookCamera::BookCamera()
{
}

book::BookCamera::~BookCamera()
{
}

book::BookCamera& book::BookCamera::getSingleton()
{
    static BookCamera m_singleton;
    return m_singleton;
}

void book::BookCamera::initialize()
{
    camera_.setup();
    camera_.setFOV(0x6c3, 0xe80);
    camera_.setFar(0x400000);
    camera_.setFOV2(0x32);
    camera_.m_noUpdate = 1;
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    camera_.setScaleW(dss::Fix32(scaleW));
    dss::Fix32Vector3 pos;
    dss::Vector3<short> angle;
    pos.vx.value = 0;
    pos.vy.value = 0x4c00;
    pos.vz.value = 0x27d00;
    angle.vx = -0x80;
    camera_.setPosition(pos);
    camera_.setAngle(angle);
    camera_.setDistance(s_distance);
}

void book::BookCamera::terminate()
{
}

void book::BookCamera::draw()
{
    camera_.applyCamera();
}
