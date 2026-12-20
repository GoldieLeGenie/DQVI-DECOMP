#pragma once
#include <globaldefs.h>

namespace fld
{
    // DQ VI: symbol search of the "zoom" style spells and the field symbol messages
    struct FieldSymbolManager {
        int index_;                             // 0x000 record of the last checked symbol
        char unused_004[0x480];                    // 0x004
        int walkX_;                             // 0x484 last searched symbol, relative to the player
        int walkY_;                             // 0x488
        int resetFlag_;                         // 0x48C search again

        FieldSymbolManager();
        ~FieldSymbolManager();
        static FieldSymbolManager& getSingleton();
        void initialize();
        void terminate();
        bool checkSymbol(int uid, int flag);
        void setResetFlag(bool flag);
        void nothingMessage(int index);
        int searchSymbol(int& x, int& y);
    };
} // namespace fld
