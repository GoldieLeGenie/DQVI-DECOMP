#pragma once
#include <globaldefs.h>

namespace status {
    struct CharacterStatus;
    struct MonsterStatus;

    struct UseActionMacro {
        static void setBeforeMacro(CharacterStatus* actor, int actionIndex);
        static void setExecMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex);
        static void setResultMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex);
        static void setSpecialMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex);
        static void setAddMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex);
        static void setStatusChangeMacro(int actionIndex, CharacterStatus* actor);     // DQ VI: the action of UseActionFlag::workParam_[0]
        static void setMacroExecMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target);
        static void setMacroResultMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target);
        static void setMacroSpecialMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target);
        static void setMacroTarget2(CharacterStatus* target);
        static void setMacroTarget3(CharacterStatus* target);
        static void setMacroTarget4(CharacterStatus* target);
    };

    // DQ VI: the monster that setBeforeMacro picks at random (actions 0x190 and 0x1b5)
    extern MonsterStatus* localizeMonster;
}
