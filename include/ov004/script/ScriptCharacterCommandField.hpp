#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI field character script commands (iOS script::), they move the placement character

struct PARAM_FIELD_CHARA_MOVE_PARTY {
    int frame;
    int mode;                           // 0: x then y, 1: y then x, 2: straight
};

struct PARAM_FIELD_CHARACTER_MOVE_TO {
    int x;
    int y;
    int value;                          // frame (MoveTo) or speed index (Move2To)
    int relative;
};

struct PARAM_SET_FIELD_CHARACTER_POSITION {
    int x;
    int y;
};

struct CmdFieldCharaMoveParty : ScriptCommand {
    int mode_;                          // 0x04
    dss::Fix32Vector3 posX_;            // 0x08 first move along x
    dss::Fix32 frameX_;                 // 0x14
    dss::Fix32Vector3 posY_;            // 0x18 first move along y
    dss::Fix32 frameY_;                 // 0x24
    dss::Fix32Vector3 target_;          // 0x28 the party member position

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdFieldCharacterMoveTo : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdFieldCharacterMove2To : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

bool cmdSetFieldCharacterPosition(void* scriptParam);

extern CmdFieldCharaMoveParty gCmdFieldCharaMoveParty;
extern CmdFieldCharacterMoveTo gCmdFieldCharacterMoveTo;
extern CmdFieldCharacterMove2To gCmdFieldCharacterMove2To;
