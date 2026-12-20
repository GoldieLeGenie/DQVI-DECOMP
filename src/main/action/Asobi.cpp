#include "main/status/PlayerStatus.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/PlayAction.hpp"
#include "main/dss/RandomGenerator.hpp"

// status::asobi: the action of a character who plays around (jester/"asobinin")
namespace status {
namespace asobi {
    int getActionIndex(PlayerStatus* player, int event);
    int getActionIndexForPlayer(int index, int level, int event);
    void setDebugActionIndex(int index);
    int getDebugActionIndex();
}
}

using dq6::level::ActionParam;
using dq6::level::PlayAction;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline PlayAction* PlayAction::getRecord(int index)
{
    return (PlayAction*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

// record of dq6ds_play_action.dat: the 8 actions of one character
struct PlayActionRecord {
    unsigned short action_[8];
};

static inline PlayActionRecord* getPlayAction(int index)
{
    return (PlayActionRecord*)PlayAction::getRecord(index);
}

#pragma thumb on

namespace status {
namespace asobi {

static int s_debugActionIndex;

int getActionIndex(PlayerStatus* player, int event)
{
    return getActionIndexForPlayer(player->haveStatusInfo_.haveStatus_.playerIndex_,
                                   player->haveStatusInfo_.haveJob_.getJobLevel((DQ6_PLAYER_JOB)9), event);
}

int getActionIndexForPlayer(int index, int level, int event)
{
    int list[8] = {0};
    for (int i = 0; i < 8; i++) {
        list[i] = 0;
    }
    int record = 0;
    switch (index) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        record = index;
        break;
    case 23:
        record = 10;
        break;
    case 24:
        record = 11;
        break;
    case 25:
        record = 12;
        break;
    case 26:
        record = 13;
        break;
    case 27:
        record = 14;
        break;
    case 28:
        record = 15;
        break;
    case 29:
        record = 16;
        break;
    }
    list[0] = getPlayAction(record)->action_[0];
    list[1] = getPlayAction(record)->action_[1];
    list[2] = getPlayAction(record)->action_[2];
    list[3] = getPlayAction(record)->action_[3];
    list[4] = getPlayAction(record)->action_[4];
    list[5] = getPlayAction(record)->action_[5];
    list[6] = getPlayAction(record)->action_[6];
    list[7] = getPlayAction(record)->action_[7];
    record = list[DssRand::rand(level)];
    if (event) {
        while (true) {
            if ((char)((ActionParam::getRecord(record)->byte_4B & 0x40) >> 6)) {
                break;
            }
            record = list[DssRand::rand(level)];
        }
    }
    return record;

}

void setDebugActionIndex(int index)
{
    s_debugActionIndex = index;
}

int getDebugActionIndex()
{
    return s_debugActionIndex;
}

} // namespace asobi
} // namespace status
