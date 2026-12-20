#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace menu {
    struct MenuDataCommon {
        enum STATUS_INDEX {
            ATTACK = 0,
            DEFENCE = 1,
            STRENGTH = 2,
            AGILITY = 3,
            PROTECTION = 4,
            WISDOM = 5,
            LUCK = 6,
            NOWHP = 7,
            MAXHP = 8,
            NOWMP = 9,
            MAXMP = 10,
            LEVEL = 11,
            EXP = 12,
        };

        // DQ VI (iOS order)
        static int getTacticsName(int tactics);
        static int getEquipKind(int index);
        static int getAbilityKind(STATUS_INDEX index);
        static int getStatus(int activeChara, STATUS_INDEX index, int noEquip);
        static int getItemTypeMessageNo(int itemID);
        static int getItemCommentType(int itemID);
        static int getCareerParam(int activeChara);
        static int getPlayerJobParam(int playerIndex, DQ6_PLAYER_JOB job);
        static int getPlayerJobLevelParam(int playerIndex, DQ6_PLAYER_JOB job, int level);
        static int getPlayerCondition(int activeChara);
        static int getStatusIndex(int itemID);
        static bool isRuraEnable(int index);
        static int getRuraCount();
        static void splitString3Line(char* line1, char* line2, char* line3, char* src);
    };
}
