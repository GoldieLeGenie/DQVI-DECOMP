#include "main/status/CharacterStatus.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/ArrayWarning.hpp"
#include "main/dss/RandomGenerator.hpp"

// status::parupunte: the action of Hocus Pocus at random
namespace status {
namespace parupunte {
    int getActionIndex(CharacterStatus* actor, int event);
    int getActionListForEvent(int* src, int* dst, int event);
    int getActionListForPlayer(int* src, int* dst);
    bool isEnableActionForPlayer(int action);
    int getActionListForMonster(int* src, int* dst);
    bool isEnableActionForMonster(int action);
}
}

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

#pragma thumb on

namespace status {
namespace parupunte {

static int s_debugActionIndex;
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
    return 0x19f + index;
}

int s_actionList[15] = {
    actionIndex(0), actionIndex(1), actionIndex(2), actionIndex(3), actionIndex(4),
    actionIndex(5), actionIndex(6), actionIndex(7), actionIndex(8), actionIndex(9),
    actionIndex(10), actionIndex(11), actionIndex(12), actionIndex(13), actionIndex(14),
};
static int s_actionForMonster[13] = {
    actionIndex(0), actionIndex(1), actionIndex(2), actionIndex(3), actionIndex(5),
    actionIndex(6), actionIndex(7), actionIndex(9), actionIndex(10), actionIndex(11),
    actionIndex(12), actionIndex(13), actionIndex(14),
};

int getActionIndex(CharacterStatus* actor, int event)
{
    if (s_debugActionIndex != 0) {
        return s_debugActionIndex;
    }
    int eventList[15] = {0};
    for (int i = 0; i < 15; i++) {
        eventList[i] = 0;
    }
    getActionListForEvent(s_actionList, eventList, event);
    int list[15] = {0};
    for (int i = 0; i < 15; i++) {
        list[i] = 0;
    }
    int count;
    if (actor->characterType_ == PLAYER) {
        count = getActionListForPlayer(eventList, list);
    } else {
        count = getActionListForMonster(eventList, list);
    }
    return list[DssRand::rand(count)];
}

int getActionListForEvent(int* src, int* dst, int event)
{
    int count = 0;
    if (event) {
        for (int i = 0; i < 15; i++) {
            int action = src[i];
            if ((char)((ActionParam::getRecord(action)->byte_4B & 0x40) >> 6)) {
                *dst++ = action;
                count++;
            }
        }
    } else {
        for (int i = 0; i < 15; i++) {
            *dst++ = src[i];
            count++;
        }
    }
    return count;
}

int getActionListForPlayer(int* src, int* dst)
{
    int count = 0;
    for (int i = 0; i < 15; i++) {
        int action = src[i];
        if (isEnableActionForPlayer(action) && action != 0) {
            *dst++ = action;
            count++;
        }
    }
    return count;
}

bool isEnableActionForPlayer(int action)
{
    return true;
}

int getActionListForMonster(int* src, int* dst)
{
    int count = 0;
    for (int i = 0; i < 15; i++) {
        int action = src[i];
        if (isEnableActionForMonster(action) && action != 0) {
            *dst++ = action;
            count++;
        }
    }
    return count;
}

bool isEnableActionForMonster(int action)
{
    int* table = s_actionForMonster;
    for (int i = 0; i < 13; i++, table++) {
        checkArrayIndex(i, 13);
        if (action == *table) {
            return true;
        }
    }
    return false;
}

} // namespace parupunte
} // namespace status
