#pragma once
#include <globaldefs.h>
#include "main/dss/GameSystemManager.hpp"

namespace ceremony {
    // Opening/ending ceremony (DQ VI: in main, 0x0208943c..)
    struct CeremonySystem {
        args::GameSystem* system_;              // 0x00

        CeremonySystem();
        ~CeremonySystem();
        static CeremonySystem* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
    };
}
