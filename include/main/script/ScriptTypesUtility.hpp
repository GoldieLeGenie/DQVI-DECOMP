#pragma once
#include <globaldefs.h>

namespace script {
    struct ScriptTypesUtility {
        static int scriptDirToProgramDir(int dir);  // script direction (0-7) to an angle
        static int typeToDirection(int type);
        static int scriptMoveTypeToProgramMoveType(int type);
        static int speedTableToSpeedValue(int speed); // script speed index to a Fix32 speed
        static int getScriptVoice(int voice);       // script voice to a message sound
    };
}
