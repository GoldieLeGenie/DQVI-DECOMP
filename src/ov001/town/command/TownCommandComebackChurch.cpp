#include "ov001/town/command/TownCommandComebackChurch.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/ChurchMessage.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/town/TownCommandEncount.hpp"

#pragma thumb on

inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index)
{
    return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::MapChurch::getChurchman()
{
    return byte_1 & 1;
}

inline char dq6::level::ChurchMessage::getVocalSound()
{
    return byte_1 & 1;
}

inline dq6::level::ChurchMessage* dq6::level::ChurchMessage::getRecord(int index)
{
    return (ChurchMessage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

twn::TownCommandComebackChurch::TownCommandComebackChurch()
{
    wait_ = defaultWait;
}

twn::TownCommandComebackChurch::~TownCommandComebackChurch()
{
}

int twn::TownCommandComebackChurch::isExec()
{
    if (status::g_BattleResult.playerDemolitionMessage_ != 2) {
    if (wait_ == defaultWait) {
        dss::Fix32Vector3 pos(status::g_StageInfo.overviewPosition_);
        status::g_StageInfo.overviewTempPosition_ = pos;
        reorderParty();
        TownPlayerManager::getSingleton().setLock(true);
        TownCamera::getSingleton()->resetAngle();
    }
    if (wait_ <= 0) {
        g_Global.nextFieldType_ = status::g_StageInfo.getStageType(g_Global.nextMapNameId, g_Global.ceremonyMapName_);
        g_Global.initFieldType();
        dq6::level::MapChurch::setup();
        dq6::level::ChurchMessage::setup();
        int talk = true;
        if ((g_Global.getFieldType() == 1 && !status::g_Story.isHeroVisible()) ||
            (g_Global.nextMapNameId == 0x259 && !status::g_Story.isChurchTalkInMap259())) {
            talk = false;
        }
        dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(status::g_StageInfo.returnChurchData_);
        if (talk == true) {
            dq6::level::ChurchMessage* message = dq6::level::ChurchMessage::getRecord(0x2b);
            int se = 0x30;
            int mess;
            if (church->getChurchman() == 0) {
                if (message->getVocalSound()) {
                    se = 0x32;
                }
                mess = message->message1;
            } else {
                if (message->getVocalSound()) {
                    if (g_Global.nextMapNameId == 0x443) {
                        se = 0x32;
                    } else {
                        se = 0x31;
                    }
                }
                mess = message->message2;
            }
            ui_MsgSndSet(se);
            TownWindowSystem::getSingleton().openMessage(mess, 1);
        }
        TownPlayerManager::getSingleton().setLock(false);
        status::g_BattleResult.playerDemolitionMessage_ = 2;
        wait_ = defaultWait;
        int location;
        if (!status::g_Story.isChurchLocationStep1()) {
            location = church->ruraLocation[0];
        } else if (!status::g_Story.isChurchLocationStep2()) {
            location = church->ruraLocation[1];
        } else if (!status::g_Story.isChurchLocationStep3()) {
            location = church->ruraLocation[2];
        } else {
            location = church->ruraLocation[3];
        }
        g_Vehicle.setRuraLocation(location);
        dq6::level::ChurchMessage::cleanup();
        dq6::level::MapChurch::cleanup();
    } else {
        wait_--;
    }
    return true;
    }
    return false;
}

int twn::TownCommandComebackChurch::isEnd()
{
    return true;
}

void twn::TownCommandComebackChurch::exec()
{
    CommandObjectDefineTownSystem::setLoadReturn();
}

// DQ VI: the hero first, then the members of the wagon order
void twn::TownCommandComebackChurch::reorderParty()
{
    status::g_Party.setBattleModeAndCarriage();
    int hero = status::g_Party.getSortIndex(1);
    int count = status::g_Party.getCount();
    int outCount = status::g_Party.getCarriageOutCount();
    int index = 0;
    int n = 1;
    int order[9] = { -1 };
    for (int i = 0; i < 9; i++) {
        order[i] = -1;
    }
    order[0] = hero;
    for (int i = 0; i < count; i++) {
        if (index != hero && n < outCount) {
            order[n] = index;
            n++;
        }
        index++;
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton().resetParty();
}
