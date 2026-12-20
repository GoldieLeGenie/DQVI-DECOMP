#pragma once
#include <globaldefs.h>

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI (iOS status::ActionExecItem)
    struct ActionExecItem {
        static bool checkItemForceE(UseActionParam* useActionParam);
        static int getActionIndexAddAction(int actionIndex, CharacterStatus* actor);
        static bool isYamabikoHatEnable(int actionIndex, CharacterStatus* actor);
    };
} // namespace status
