#pragma once
#include <globaldefs.h>

namespace status
{
    struct UseActionParam;

    // DQ VI (iOS ActionExecAdd): the actions added after an action (counter attacks, extra turns, rings...)
    struct ActionExecAdd {
        static bool isTargetAction(UseActionParam* useActionParam);
        static bool isManeManeExecAction(UseActionParam* useActionParam);
        static bool isAddAction(UseActionParam* useActionParam);
        static bool isDoubleAction(UseActionParam* useActionParam);
        static bool isMultipleAction(UseActionParam* useActionParam);
        static bool isMonsterMultipleAction(UseActionParam* useActionParam);
        static bool isManeManeAction(UseActionParam* useActionParam);
        static bool isVenomAction(UseActionParam* useActionParam);
        static bool isAddActionType00(UseActionParam* useActionParam);
        static bool isAddActionType01(UseActionParam* useActionParam);
        static bool isAddActionType02(UseActionParam* useActionParam);
        static bool isAddActionType02Saseru(UseActionParam* useActionParam);
        static bool isAddActionType02Omake(UseActionParam* useActionParam);
        static bool isAddActionType03(UseActionParam* useActionParam);
        static bool isAddActionType04(UseActionParam* useActionParam);
        static bool isAddActionType04a(UseActionParam* useActionParam);
        static bool isAddActionType04b(UseActionParam* useActionParam);
        static bool isAddActionType05(UseActionParam* useActionParam);
        static bool isAddActionType06(UseActionParam* useActionParam);
        static bool isAddActionType07(UseActionParam* useActionParam);
        static bool isAddActionType08(UseActionParam* useActionParam);
        static bool isAddActionType09(UseActionParam* useActionParam);
        static bool isAddActionType10(UseActionParam* useActionParam);
        static bool isAddActionType10a(UseActionParam* useActionParam);
        static bool isAddActionType11(UseActionParam* useActionParam);
        static bool isAddActionType12(UseActionParam* useActionParam);
        static bool isAddActionType13(UseActionParam* useActionParam);
        static bool isAddActionType13a(UseActionParam* useActionParam);
        static bool isAddActionType14(UseActionParam* useActionParam);
        static bool isAddActionType15(UseActionParam* useActionParam);
        static bool isAddActionType16(UseActionParam* useActionParam);
        static bool isAddActionType17(UseActionParam* useActionParam);
    };
} // namespace status
