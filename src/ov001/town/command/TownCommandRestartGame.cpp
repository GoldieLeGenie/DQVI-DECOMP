#include "ov001/town/command/TownCommandRestartGame.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/ChurchMessage.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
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

twn::TownCommandRestartGame::TownCommandRestartGame()
{
    wait_ = defaultWait;
}

twn::TownCommandRestartGame::~TownCommandRestartGame()
{
}

int twn::TownCommandRestartGame::isExec()
{
    if (status::g_StageAttribute.timestop_) {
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
            if (talk == true) {
                TownWindowSystem& window = TownWindowSystem::getSingleton();
                dq6::level::ChurchMessage* message = dq6::level::ChurchMessage::getRecord(0x2a);
                int se = 0x30;
                dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(status::g_StageInfo.loadChurchData_);
                int mess1;
                int mess2;
                if (church->getChurchman() == 0) {
                    if (message->getVocalSound()) {
                        se = 0x32;
                    }
                    mess1 = message->message1;
                    mess2 = dq6::level::ChurchMessage::getRecord(0x2b)->message1;
                } else {
                    if (message->getVocalSound()) {
                        if (g_Global.nextMapNameId == 0x443) {
                            se = 0x32;
                        } else {
                            se = 0x31;
                        }
                    }
                    mess1 = message->message2;
                    mess2 = dq6::level::ChurchMessage::getRecord(0x2b)->message2;
                }
                ui_MsgSndSet(se);
                window.openMessage(mess1, 1);
                window.addCommonMessage(mess2);
            }
            status::g_StageAttribute.timestop_ = 0;
            wait_ = defaultWait;
            dq6::level::ChurchMessage::cleanup();
            dq6::level::MapChurch::cleanup();
        } else {
            wait_--;
        }
        return true;
    }
    return false;
}

int twn::TownCommandRestartGame::isEnd()
{
    return true;
}

void twn::TownCommandRestartGame::exec()
{
    CommandObjectDefineTownSystem::setLoseReturn();
}
