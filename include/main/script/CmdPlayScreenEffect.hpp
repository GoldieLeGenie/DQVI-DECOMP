#pragma once
#include <globaldefs.h>
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI (iOS script::CmdPlayScreenEffect): plays a screen effect, then fades to black and back
struct CmdPlayScreenEffect : ScriptCommand {
    int type_;                          // 0x04 0: travel door (the vram is reloaded), 1: riremito
    int fadeStarted_;                   // 0x08
    int ended_;                         // 0x0C
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
    void reloadVRAM();
};

bool cmdFadeNullify(void* param);

extern CmdPlayScreenEffect gCmdPlayScreenEffect;
