#include "ov001/town/command/TownCommandTravelDoor.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/status/StageInfo.hpp"
#include "main/window/ScreenEffectManager.hpp"

#pragma thumb on

twn::TownCommandRiremito::TownCommandRiremito()
{
    phase_ = 0;
}

int twn::TownCommandRiremito::isExec()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 4) {
        window::gScreenEffect.effectStart(window::ScreenEffectManager::PLAY_BACK_RIREMITO);
        cmn::g_cmnPartyInfo.rideOnType_ = 0;
        cmn::g_cmnPartyInfo.menuAction_ = 0;
        phase_ = 1;
        return true;
    }
    if (phase_ == 1) {
        dss::Fix32Vector3 pos(0, 0, 0);
        if (status::g_StageInfo.magicMoveAttr_ != -1) {
            int map = status::g_StageInfo.magicMoveMap_;
            int attr = status::g_StageInfo.magicMoveAttr_;
            if (attr >= 0x709 && attr <= 0x70c) {
                cmn::g_BasicMapLink.setDirectFieldSymbol(map, pos);
            } else {
                cmn::g_BasicMapLink.setDirectLinkTownSurface(attr, map);
            }
            status::g_StageInfo.magicMoveAttr_ = -1;
            status::g_StageInfo.magicMoveMap_ = -1;
        } else {
            unsigned short symbol = 0;
            int area = g_Global.areaNo_;
            if (area == 0x4b) {
                cmn::g_BasicMapLink.setDirectLinkTownSurface(0x268, 0x1006b);
                phase_ = 0;
                return true;
            }
            if (area == 0xa) {
                cmn::g_BasicMapLink.setDirectLinkTownSurface(0x549, 0x10070);
                phase_ = 0;
                return true;
            }
            if (area == 0x4f) {
                symbol = 0x33;
            } else {
                if (status::g_StageInfo.unknown1E0_[1] != -1) {
                    if (util::StageLink::searchLink(status::g_StageInfo.unknown1E0_[2], status::g_StageInfo.unknown1E0_[1]) == 0x270f) {
                        symbol = util::StageLink::getLinkTarget();
                    }
                }
                if (symbol == 0) {
                    symbol = util::StageLink::getStageTypeByMapId(g_Global.nextMapNameId);
                    if (symbol == 0) {
                        symbol = 0x33;
                    }
                }
                if (area == 0x98) {
                    cmn::g_cmnPartyInfo.rideOnType_ = 2;
                }
            }
            cmn::g_BasicMapLink.setDirectFieldSymbol(symbol, pos);
        }
        phase_ = 0;
        return true;
    }
    return false;
}

int twn::TownCommandRiremito::isEnd()
{
    return true;
}

void twn::TownCommandRiremito::exec()
{
    CommandObjectDefineTownSystem::setRiremito();
}
