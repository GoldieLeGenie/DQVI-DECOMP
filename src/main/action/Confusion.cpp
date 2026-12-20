#pragma ipa file
#include "main/status/CharacterStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StatusChange.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/ArrayWarning.hpp"
#include "main/dss/RandomGenerator.hpp"

// status::confusion: the action a confused character does at random
namespace status {
namespace confusion {
    int getActionIndex(CharacterType type, int event, CharacterStatus* actor);
    int getActionListForEvent(int* src, int* dst, int event);
    int getActionListForEnable(int* src, int* dst);
    int getActionListForPlayer(int* src, int* dst);
    bool isActionForPlayer(int action);
    int getActionListForMonster(int* src, int* dst);
    bool isActionForMonster(int action);
    void setDebugActionIndex(int index);
    extern int s_actionList[19];

}
}

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

#pragma thumb on

namespace status {
namespace confusion {

static int s_debugActionIndex;
static CharacterStatus* s_actor;
// dss array index check
static inline void checkArrayIndex(int index, int size)
{
    if (index >= size) {
        reportArrayError(index, size);
    }
    if (index < 0) {
        reportArrayError(index, size);
    }
}

static inline int actionIndex(int index)
{
    return 0x187 + index;
}

int s_actionList[19] = {
    actionIndex(0), actionIndex(1), actionIndex(2), actionIndex(3), actionIndex(4),
    actionIndex(5), actionIndex(6), actionIndex(7), actionIndex(8), actionIndex(9),
    actionIndex(10), actionIndex(11), actionIndex(12), actionIndex(13), actionIndex(14),
    actionIndex(15), actionIndex(16), actionIndex(17), actionIndex(18),
};
static int s_actionForPlayer[8] = {
    actionIndex(2), actionIndex(3), actionIndex(4), actionIndex(5),
    actionIndex(6), actionIndex(7), actionIndex(8), actionIndex(9),
};
// unreferenced (dead-stripped by the linker): gives the .bss order of the tables
char unusedConfusion[4];
static int s_actionForMonster[8] = {
    actionIndex(11), actionIndex(12), actionIndex(13), actionIndex(14),
    actionIndex(15), actionIndex(16), actionIndex(17), actionIndex(18),
};

int getActionIndex(CharacterType type, int event, CharacterStatus* actor)
{
    s_actor = actor;
    if (s_debugActionIndex != 0) {
        return s_debugActionIndex;
    }
    int eventList[19] = {0};
    for (int i = 0; i < 19; i++) {
        eventList[i] = 0;
    }
    getActionListForEvent(s_actionList, eventList, event);
    int enableList[19] = {0};
    for (int i = 0; i < 19; i++) {
        enableList[i] = 0;
    }
    getActionListForEnable(eventList, enableList);
    int list[19] = {0};
    for (int i = 0; i < 19; i++) {
        list[i] = 0;
    }
    int count;
    if (type == PLAYER) {
        count = getActionListForPlayer(enableList, list);
    } else {
        count = getActionListForMonster(enableList, list);
    }
    int action = 0;
    if (type == PLAYER) {
        if (DssRand::rand(2) == 0) {
            action = 0x187;
        } else if (DssRand::rand(2) == 0) {
            action = 0x188;
        } else {
            action = list[DssRand::rand(count)];
        }
        if (g_SlimeArenaData.arenaBattle_ != 0) {
            action = list[DssRand::rand(count)];
        }
    }
    if (type == MONSTER) {
        if (DssRand::rand(4) != 3) {
            return 0x191;
        }
        action = list[DssRand::rand(count)];
    }
    return action;
}

int getActionListForEvent(int* src, int* dst, int event)
{
    int count = 0;
    if (event) {
        for (int i = 0; i < 19; i++) {
            int action = src[i];
            if ((char)((ActionParam::getRecord(action)->byte_4B & 0x40) >> 6)) {
                *dst++ = action;
                count++;
            }
        }
    } else {
        for (int i = 0; i < 19; i++) {
            *dst++ = src[i];
            count++;
        }
    }
    return count;
}

int getActionListForEnable(int* src, int* dst)
{
    int count = 0;
    for (int i = 0; i < 19; i++) {
        int action = src[i];
        if (action == 0x189) {
            if (g_StageAttribute.isCarriageEnable() && !g_StageAttribute.isCarriageEnter()) {
                continue;
            }
            if (StatusChange::statusCloseDoor_.isEnable()) {
                continue;
            }
            if (g_Party.getCarriageOutCount() == 1) {
                continue;
            }
            if (s_actor != 0) {
                char type = s_actor->haveStatusInfo_.haveStatus_.playerType_;
                if (type == 6 || type == 3 || type == 6) {
                    continue;
                }
            }
        }
        if (g_SlimeArenaData.arenaBattle_ == 0 || (char)((ActionParam::getRecord(action)->byte_4B & 0x8) >> 3)) {
            *dst++ = action;
            count++;
        }
    }
    return count;
}

int getActionListForPlayer(int* src, int* dst)
{
    int count = 0;
    for (int i = 0; i < 19; i++) {
        int action = src[i];
        if (isActionForPlayer(action) && action != 0) {
            *dst++ = action;
            count++;
        }
    }
    return count;
}

bool isActionForPlayer(int action)
{
    int* table = s_actionForPlayer;
    for (int i = 0; i < 8; i++, table++) {
        checkArrayIndex(i, 8);
        if (action == *table) {
            return true;
        }
    }
    return false;
}

int getActionListForMonster(int* src, int* dst)
{
    int count = 0;
    for (int i = 0; i < 19; i++) {
        int action = src[i];
        if (isActionForMonster(action) && action != 0) {
            *dst++ = action;
            count++;
        }
    }
    return count;
}

bool isActionForMonster(int action)
{
    int* table = s_actionForMonster;
    for (int i = 0; i < 8; i++, table++) {
        checkArrayIndex(i, 8);
        if (action == *table) {
            return true;
        }
    }
    return false;
}

void setDebugActionIndex(int index)
{
    s_debugActionIndex = index;
}

} // namespace confusion
} // namespace status
