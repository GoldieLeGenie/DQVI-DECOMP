#pragma once
#include <globaldefs.h>

namespace status {
    struct UseActionParam;
}

namespace btl {
    // DQ VI (iOS btl::BattleSelectSpecialTarget): the targets chosen by the action itself
    struct BattleSelectSpecialTarget {
        static void setTargetSpecial(status::UseActionParam* useActionParam);
        static void setTargetSpecialToPlayer(status::UseActionParam* useActionParam);
        static void setTargetSpecialToMonster(status::UseActionParam* useActionParam);
        static int setTargetSpecialToMonsterNoAstoron(int targetCount);
        static int setTargetSpecialToMonsterNoSleep(int targetCount);
        static int setTargetSpecialToMonsterNoSpazz2(int targetCount);
        static int setTargetSpecialToMonsterNoConfusion2(int targetCount);
        static int setTargetSpecialToMonsterNearDeath2(int targetCount);
        static int setTargetSpecialToMonsterHpMin2(int targetCount);
        static void setTargetSpecialToParam2(status::UseActionParam* useActionParam);
        static bool setTargetCrossFire(status::UseActionParam* useActionParam);
    };
} // namespace btl
