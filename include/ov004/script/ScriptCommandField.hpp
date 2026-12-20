#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "ov004/fld/FieldSymbolAnimation.hpp"

// DQ VI field script commands (iOS script::, DQ V ScriptCommandField.cpp)

struct PARAM_SET_FIELD_PLAYER_POS {
    int posX;
    int posY;
    int posZ;
};

struct PARAM_FIELD_PLAYER_MOVE_TO {
    int endX;
    int endY;
    int endZ;
    int speed;
    unsigned int absFlag;
};

struct PARAM_FIELD_MOVE_LINE {
    int direction;
    int target;
};

struct PARAM_FIELD_TRRIGER {
    int startX;
    int startY;
    int endX;
    int endY;
    unsigned int flag;
};

struct PARAM_FIELD_PARTY_MOVE2_FORMATION {
    int frmDir;
    int charaDir;
};

struct PARAM_MOVE_VEHICLE_FIELD {
    int type;                           // + 2: cmn::VehicleManager type
    int x;
    int y;
    int mode;                           // 0: absolute, 1: relative to the vehicle
    int value;                          // frame or speed index
};

struct PARAM_SET_FIELD_COLLISION {
    int type;                           // 2, 3, 5: fixed field type, else the current one
    int x;
    int y;
    int erase;
};

struct PARAM_AVOID_LINKS {
    int symbol[8];
};

struct CmdFieldPlayerMoveTo : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdFieldMoveLine : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdMoveVehicleFieldFrame : ScriptCommand {
    int type_;                          // 0x04
    cmn::MoveBase move_;                // 0x08

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdMoveVehicleFieldSpeed : ScriptCommand {
    int type_;                          // 0x04
    cmn::MoveBase move_;                // 0x08

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

struct CmdFieldSymbolAnim : ScriptCommand {
    fld::FieldSymbolAnimation anim_;    // 0x04

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

bool cmdSetFieldPlayerPos(void* scriptParam);
bool cmd_field_trriger(void* scriptParam);
bool cmdFieldPartyMove2Formation(void* scriptParam);
bool cmdSetFieldCollision(void* scriptParam);
bool cmdAvoidLinks(void* scriptParam);

extern CmdFieldPlayerMoveTo gCmdFieldPlayerMoveTo;
extern CmdFieldMoveLine gCmdFieldMoveLine;
extern CmdFieldSymbolAnim gCmdFieldSymbolAnim;
extern CmdMoveVehicleFieldFrame gCmdMoveVehicleFieldFrame;
extern CmdMoveVehicleFieldSpeed gCmdMoveVehicleFieldSpeed;
