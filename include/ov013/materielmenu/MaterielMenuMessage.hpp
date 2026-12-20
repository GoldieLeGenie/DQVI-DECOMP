#pragma once
#include <globaldefs.h>

namespace menu {
    // DQ VI (iOS name): the message of the opened materiel menu window (MaterielMenu_WINDOW_MANAGER type)
    struct MaterielMenuMessage {
        static int getMessageNo(int index);
        static int getChurchMessageNo(int index);
    };
}
