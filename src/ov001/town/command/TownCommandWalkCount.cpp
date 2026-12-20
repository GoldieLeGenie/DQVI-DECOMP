#include "ov001/town/command/TownCommandWalkCount.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/text/TextAPI.hpp"
#include "main/town/TownCommandEncount.hpp"

#pragma thumb on

int twn::TownCommandWalkCount::isExec()
{
    status::g_Party.setBattleMode();
    status::PlayerStatus& player = status::g_Party.getPlayerStatus(0);
    status::StatusChange& statusChange = player.haveStatusInfo_.statusChange_;
    int mess[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 4; i++) {
        mess[i] = 0;
    }
    int count = 0;
    if (statusChange.isRelease(dq6::level::ActionParam::ACTIONTYPE(0x30))) {
        switch (statusChange.getActionIndex(dq6::level::ActionParam::ACTIONTYPE(0x30))) {
            case 0x158:
                TextAPI::setMACRO0(10, 0x40000000, 0xd3);
                mess[0] = statusChange.getReleaseMessage(dq6::level::ActionParam::ACTIONTYPE(0x30));
                count++;
                break;
            case 0xb7:
                mess[0] = statusChange.getReleaseMessage(dq6::level::ActionParam::ACTIONTYPE(0x30));
                count++;
                break;
        }
        ui_MsgSndSet(0x30);
        statusChange.cleanup(dq6::level::ActionParam::ACTIONTYPE(0x30));
    }
    if (statusChange.isRelease(dq6::level::ActionParam::ACTIONTYPE(0x31))) {
        mess[count] = statusChange.getReleaseMessage(dq6::level::ActionParam::ACTIONTYPE(0x31));
        count++;
        ui_MsgSndSet(0x30);
        statusChange.cleanup(dq6::level::ActionParam::ACTIONTYPE(0x31));
    }
    if (count != 0) {
        if (mess[0] != 0) {
            TownWindowSystem::getSingleton().openMessage(mess[0], 1);
        }
        if (mess[1] != 0) {
            TownWindowSystem::getSingleton().addCommonMessage(mess[1]);
        }
        if (mess[2] != 0) {
            TownWindowSystem::getSingleton().addCommonMessage(mess[1]);   // DQ VI shows mess[1] again
        }
        if (mess[3] != 0) {
            TownWindowSystem::getSingleton().addCommonMessage(mess[1]);
        }
        TownDamageFloor::getSingleton().checkDamageFloor(cmn::g_cmnPartyInfo.position_, cmn::g_cmnPartyInfo.position_);
        return true;
    }
    return false;
}

int twn::TownCommandWalkCount::isEnd()
{
    return true;
}

void twn::TownCommandWalkCount::exec()
{
    CommandObjectDefineTownSystem::setWalkCount();
}
