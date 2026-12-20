#pragma ipa file
#include "ov001/town/riseup/TownRiseupBase.hpp"

#pragma thumb on

twn::TownRiseupBase::TownRiseupBase()
{
    enable_ = false;
}

twn::TownRiseupBase::~TownRiseupBase()
{
}

void twn::TownRiseupBase::setup(int index)
{
    enable_ = true;
    index_ = index;
}

void twn::TownRiseupBase::setType(int type)
{
}

void twn::TownRiseupBase::cleanup()
{
    enable_ = false;
}

void twn::TownRiseupBase::execute()
{
}

void twn::TownRiseupBase::setPosition(dss::Fix32Vector3 pos)
{
    position_ = pos;
}

void twn::TownRiseupBase::setCamera(dss::Camera* camera)
{
    camera_ = camera;
}

dss::Camera* twn::TownRiseupBase::getCamera()
{
    return camera_;
}

void twn::TownRiseupBase::calcNearPos(dss::Fix32Vector3& pos, dss::Fix32 scale)
{
    dss::Fix32Vector3 camPos = getCamera()->getPosition();
    dss::Fix32Vector3 nearPos = pos;
    dss::Fix32Vector3 dir = camPos - nearPos;
    dss::Fix32 length = dir.length();
    dir.normalize();
    nearPos += dir;
    dss::Fix32 sub = length - dss::Fix32(1L);
    scale = scale * sub / length;
    pos = nearPos;
}

void twn::TownRiseupBase::setScriptData(dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int type)
{
}

void twn::TownRiseupBase::setScriptFade(dss::Fix32Vector3 pos, int frame, int flag)
{
}

void twn::TownRiseupBase::setScriptEndless()
{
}

void twn::TownRiseupBase::setupNear(int flag)
{
}

void twn::TownRiseupBase::setAlpha(unsigned char alpha)
{
}

void twn::TownRiseupBase::setStartFrame(int frame)
{
}

void twn::TownRiseupBase::setEndFrame(int frame)
{
}

void twn::TownRiseupBase::setFadeFlag(bool flag)
{
}

void twn::TownRiseupBase::startFadeOut(int frame)
{
}

dss::Camera* twn::TownRiseupBase::camera_;
twn::TownRiseupBase::RiseupParam twn::TownRiseupBase::defaultParam[5] = {
    {0x1a00, 0x200, 0x10, 0x20, 0x146, 0xc, 1},
    {0x1a00, 0x200, 0x10, 0x20, 0x144, 0xc, 1},
    {0x1a00, 0x200, 0x10, 0x20, 0x145, 0xc, 1},
    {0x1a00, 0x200, 0x10, 0x20, 0x145, 0xc, 1},
    {0x1a00, 0x200, 0x10, 0xb4, 0x146, 0xc, 1},
};

bool twn::TownRiseupBase::isFinish()
{
    return !enable_;
}
