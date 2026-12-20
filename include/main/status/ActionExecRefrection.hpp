#pragma once
#include <globaldefs.h>

namespace status
{
    struct UseActionParam;

    // DQ VI (iOS status::ActionExecRefrection)
    struct ActionExecRefrection {
        static int execActionEffect(UseActionParam* useActionParam);
        static int checkActionEffect(UseActionParam* useActionParam);
    };
} // namespace status
