#include "main/status/StageTemporary.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

#pragma explicit_zero_data on
static short s_defaultCameraAngle[4] = { 0, 0, 0, 0 };
#pragma explicit_zero_data reset

status::StageTemporary g_StageTemporary;

THUMB void status::StageTemporary::initialize()
{
    battleReturnFlag_ = 0;
    unused_14 = 0;
    dreamCameraFlag_ = 0;
    idoLinkEnterFlag_ = 0;
    idoLinkInFlag_ = 0;
    idoLinkOutFlag_ = 0;
    playExitSE_ = 0;
    exitSEEnable_ = 0;
    fallFlag_ = 0;
    flagMapChange_ = 0;
    oneFloorGimmick_ = 0;
    returnGame_ = 0;
    ruraTownID_ = 0;
    encountMapUid_ = 0;
    iceKanbGimmikValue_ = 0;
    iceKanbGimmikFlag_.clear();
    idoLinkDir_ = 0;
    idoLinkPos_.set(0, 0, 0);
    cameraAngle_.vx = s_defaultCameraAngle[1];
    cameraAngle_.vy = s_defaultCameraAngle[2];
    cameraAngle_.vz = s_defaultCameraAngle[0];
    sepiaFlag_ = 0;
    pokerReturnFlag_ = 0;
    unused_fc = 0;
}

THUMB void status::StageTemporary::setRuraTownID(int id)
{
    ruraTownID_ = id;
}

THUMB int status::StageTemporary::getRuraTownID()
{
    return ruraTownID_;
}

THUMB void status::StageTemporary::setFallFlag(bool flag)
{
    fallFlag_ = flag;
}

THUMB int status::StageTemporary::getFallFlag()
{
    return fallFlag_;
}

THUMB void status::StageTemporary::playerFlagClear()
{
    idoLinkOutFlag_ = 0;
    idoLinkInFlag_ = 0;
    battleReturnFlag_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    cmn::g_cmnPartyInfo.prevLocation_ = 0;
}

THUMB void status::StageTemporary::pushCameraAngle(dss::Vector3<short> angle)
{
    cameraAngle_ = angle;
}

THUMB dss::Vector3<short>& status::StageTemporary::popCameraAngle()
{
    return cameraAngle_;
}

THUMB void status::StageTemporary::saveIceKanbGimmikInfo(GameFlag& flag, int value)
{
    iceKanbGimmikFlag_ = flag;
    iceKanbGimmikValue_ = value;
}

THUMB void status::StageTemporary::roadIceKanbGimmikInfo(GameFlag& flag, int& value)
{
    flag = iceKanbGimmikFlag_;
    value = iceKanbGimmikValue_;
}

THUMB void status::StageTemporary::clearOneFloorGimmick()
{
    if (oneFloorGimmick_ == 1) {
        iceKanbGimmikFlag_.clear();
        iceKanbGimmikValue_ = 0;
    }
    oneFloorGimmick_ = 0;
}

THUMB status::StageTemporary::StageTemporary()
{
}

THUMB status::StageTemporary::~StageTemporary()
{
}

// not original: the static initializer calls the constructor
#pragma dont_inline on
