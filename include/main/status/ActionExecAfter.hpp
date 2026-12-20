#pragma once
#include <globaldefs.h>

namespace status
{
    struct UseActionParam;

    // DQ VI (iOS status::ActionExecAfter)
    struct ActionExecAfter {
        static bool execAfterOne(UseActionParam* useActionParam);
        static bool execAfter(UseActionParam* useActionParam, int flag);    // DS: int (iOS: bool)
    };
} // namespace status
