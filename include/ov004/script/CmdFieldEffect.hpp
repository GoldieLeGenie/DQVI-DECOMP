#pragma once
#include <globaldefs.h>
#include "main/script/ScriptBaseCommand.hpp"

struct PARAM_EFFECT_WAIT_FIELD {
    int type;
    int posX;
    int posY;
    int wait;
};

// DQ VI (iOS script::CmdPlayEffectPegasus): the pegasus warp animation
struct CmdPlayEffectPegasus : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

// DQ VI (iOS script::CmdEffectWaitField): plays a field effect, waits for its end when asked
struct CmdEffectWaitField : ScriptCommand {
    int index_;                         // 0x04
    int wait_;                          // 0x08

    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

extern CmdPlayEffectPegasus g_CmdPlayEffectPegasus;
extern CmdEffectWaitField g_CmdEffectWaitField;
