#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"

namespace twn {
    // DQ VI (iOS name): waits for the curse spotlight of the name change and the furniture twinkle
    struct TownCommandCurseSpotLight : args::CommandObject {
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
    };
}
