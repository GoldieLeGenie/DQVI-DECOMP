#pragma once
#include <globaldefs.h>

namespace utl {
    // which part of the game is running (GlobalSystem::isCurrentPart)
    struct PartUtility {
        static int isTownPart();                    // parts 5 and 12 (DQ VI: int, the callers compare it)
        static bool isFieldPart();                  // part 7
        static bool isBattlePart();                 // parts 6 and 13
    };
}
