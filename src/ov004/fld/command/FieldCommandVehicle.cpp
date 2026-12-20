#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldWindowSystem.hpp"
#include "nitro/pad.h"
#include "ov004/fld/FieldPlayerInfo.hpp"


int fld::FieldCommandVehicle::isExec()
{
    if (fld::g_FieldPlayerInfo.rideType_ != 0) {
        if (status::g_MenuStatusWork.kuchibueEncount_ == 1) {
            return false;
        }
        if (dss::g_Pad.edge() & PAD_BUTTON_A) {
            if (fadeEffector.isFadeEnd() == false) {
                return false;
            }
            return keyActionA();
        }
        if (dss::g_Pad.edge() & PAD_BUTTON_B) {
            if (fadeEffector.isFadeEnd() == false) {
                return false;
            }
            return keyActionB();
        }
        if (dss::g_Pad.edge() & PAD_BUTTON_X) {
            if (fadeEffector.isFadeEnd() == false) {
                return false;
            }
            return keyActionX();
        }
    }
    return false;
}

int fld::FieldCommandVehicle::isEnd()
{
    return true;
}

void fld::FieldCommandVehicle::exec()
{
    CommandObjectDefineFieldSystem::setfieldVehicle();
}

int fld::FieldCommandVehicle::keyActionA()
{
    switch (fld::g_FieldPlayerInfo.rideType_) {
    case 2: {
        dss::Fix32Vector3 pos;
        pos.vx = 0L;
        pos.vy = 2L;
        pos.vz = 4L;
        cmn::g_BasicMapLink.setDirectLinkTownPosition(0x43d, pos, 0);
        return true;
    }
    case 4:
    case 5:
    case 6:
        return getOffVehicle();
    case 3:
        if (FieldPlayerManager::getSingleton().isGoToFieldDown() == true) {
            cmn::g_cmnPartyInfo.menuAction_ = 0x13;
            return true;
        }
        FieldWindowSystem::getSingleton()->openMessage(0xc40c5, 1);
        break;
    }
    return false;
}

int fld::FieldCommandVehicle::keyActionB()
{
    switch (fld::g_FieldPlayerInfo.rideType_) {
    case 4:
    case 5:
        return getOffVehicle();
    }
    return false;
}

int fld::FieldCommandVehicle::keyActionX()
{
    switch (fld::g_FieldPlayerInfo.rideType_) {
    case 4:
    case 5:
        return getOffVehicle();
    case 6:
        if (g_AreaFlag.check(0x270) == true) {
            cmn::g_cmnPartyInfo.menuAction_ = 0x14;
        }
        return true;
    }
    return false;
}

int fld::FieldCommandVehicle::getOffVehicle()
{
    if (FieldPlayerManager::getSingleton().isGetOffVehicle() == true) {
        cmn::g_cmnPartyInfo.menuAction_ = 0x16;
    } else {
        FieldWindowSystem::getSingleton()->openMessage(0xc40c3, 1);
    }
    return true;
}
