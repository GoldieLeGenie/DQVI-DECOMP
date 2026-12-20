#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/leveldata/PlayerData1.hpp"
#pragma always_inline off

// HaveAction::execLevelup (0x02059cf4), between HaveAction.cpp and HaveAction_rest.cpp (the ROM TU is one file).
// The flag is an int (BOOL) in DS, as in add(): with bool its spill store comes out one slot early.

template <> inline int dss::max<int>(int a, int b)
{
    return (a > b) ? a : b;
}

template <> inline int dss::min<int>(int a, int b)
{
    return (a < b) ? a : b;
}

template <> inline int dss::clamp<int>(int a, int b, int c)
{
    return min(max(a, b), c);
}

THUMB void status::HaveAction::execLevelup(int level, int flag)
{
    if (level <= level_) {
        level_ = level;
        return;
    }
    int tempLevel = dss::clamp<int>(level_ + 1, 1, 99);
    do {
        dq6::level::PlayerData1* levelData = HaveStatus::getLevelupData(kind_, tempLevel);
        if (levelData->battleAction[0] != ACTION_NONE || levelData->normalAction[0] != ACTION_NONE) {
            level_ = tempLevel;
            add(levelData->battleAction[0], levelData->normalAction[0], flag);
            if (levelData->battleAction[1] != ACTION_NONE || levelData->normalAction[1] != ACTION_NONE) {
                add(levelData->battleAction[1], levelData->normalAction[1], flag);
            }
            if (levelData->battleAction[2] != ACTION_NONE || levelData->normalAction[2] != ACTION_NONE) {
                add(levelData->battleAction[2], levelData->normalAction[2], flag);
            }
            if (levelData->battleAction[3] != ACTION_NONE || levelData->normalAction[3] != ACTION_NONE) {
                add(levelData->battleAction[3], levelData->normalAction[3], flag);
            }
        }
        tempLevel++;
    } while (tempLevel <= level);
}
