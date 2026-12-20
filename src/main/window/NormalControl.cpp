#include "main/window/NormalControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

inline bool TownCamera::isLimitRotate()
{
    int ret = limitL == dss::Fix32(-1L) && limitR == dss::Fix32(-1L);
    return ret;
}

window::NormalControl window::gNormalControl;

#pragma thumb on

void window::NormalControl::execute()
{
    if (g_Global.shiftPartyMessage_ == 1) {
        return;
    }
    if (utl::PartUtility::isTownPart() == true) {
        twn::TownPlayerManager::getSingleton().inputClear();
    } else if (utl::PartUtility::isFieldPart() == true) {
        fld::FieldPlayerManager::getSingleton().inputClear();
    }
    if (cmn::GameManager::getSingleton().playerManager_->isLock() == false) {
        checkCamera();
        if (dss::g_Pad.pad() & 0xf0) {
            if (utl::PartUtility::isTownPart() == true) {
                twn::TownPlayerManager::getSingleton().inputPad(dss::g_Pad.padDir());
            } else if (utl::PartUtility::isFieldPart() == true) {
                fld::FieldPlayerManager::getSingleton().inputPad(dss::g_Pad.padDir());
            }
        }
    }
}

void window::NormalControl::checkCamera()
{
    if (utl::PartUtility::isTownPart()) {
        bool limit = TownCamera::getSingleton()->isLimitRotate();
        int type = 0;
        switch ((dss::g_Pad.pad() & 0x100) | (dss::g_Pad.pad() & 0x200)) {
        case 0x300:
            if (limit == false) {
                type = 3;
            }
            break;
        case 0x100:
            if (limit == false) {
                type = 1;
            }
            break;
        case 0x200:
            if (limit == false) {
                type = 2;
            }
            break;
        }
        if (type == 3) {
            twn::TownPlayerManager::getSingleton().setCameraRotToNorth();
        } else {
            twn::TownPlayerManager::getSingleton().setCameraRotType(type);
        }
    }
}

window::NormalControl::~NormalControl()
{
}
