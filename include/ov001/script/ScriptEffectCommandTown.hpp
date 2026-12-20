#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

struct Riseup_move : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// DQ VI (iOS script::CmdSetEffectCharacter): an effect sprite moving from a character's position
struct CmdSetEffectCharacter : ScriptCommand {
    int index_;                         // 0x04
    int wait_;                          // 0x08
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

// DQ VI (iOS script::CmdSetEffectLine): an effect sprite moving from a party member's position
struct CmdSetEffectLine : ScriptCommand {
    int index_;                         // 0x04
    int wait_;                          // 0x08
    int valid_;                         // 0x0C
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

// DQ VI (iOS script::CmdEffectFadeLoop): endless fading effect sprites, up to 32 slots
struct CmdEffectFadeLoop : ScriptCommand {
    int index_[32];                     // 0x04
    CmdEffectFadeLoop();
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

bool cmdEffectFadeByPlayerIndex(void* param);
bool cmdEffectFadeByPartyIndex(void* param);
bool cmdEffectFadeByCharacter(void* param);
bool cmdIsMapAnimationEnd(void* param);
bool cmdEventDisplayMask(void* param);
bool cmdSetMapBlendColorInstant(void* param);

extern Riseup_move gRiseup_move;
extern CmdSetEffectCharacter gCmdSetEffectCharacter;
extern CmdSetEffectLine gCmdSetEffectLine;
extern CmdEffectFadeLoop gCmdEffectFadeLoop;
