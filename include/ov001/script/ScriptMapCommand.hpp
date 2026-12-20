#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

namespace twn {
    struct MapObjGridMove;
}

// DQ VI: the commands use ScriptCommand's execute/terminate unless noted
struct MapAnimationB : ScriptCommand {
    int target;                         // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FurnitureMove : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FurnitureMove2 : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FurnitureRotate : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FurnitureGroupMove : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FurnitureGroupRotate : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CofferProcess : ScriptCommand {
    int uid_;                           // 0x04
    int search_;                        // 0x08 DQ VI: opened from the menu search
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS script::CmdSetSpotLight): DQ V's SpotLightON and SpotLightOFF in one command
struct CmdSetSpotLight : ScriptCommand {
    int close_;                         // 0x04 0: open the light, else close it
    unsigned int r;                     // 0x08
    unsigned int r2;                    // 0x0C
    dss::Fix32Vector3 vec;              // 0x10
    int maxCount;                       // 0x1C
    int count;                          // 0x20
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct MapObjGimmickMove : ScriptCommand {
    twn::MapObjGridMove* move_[2];      // 0x04
    int count_;                         // 0x0C
    int execNo_;                        // 0x10
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
    void clear();
    void regist(int uid, int flag, dss::Fix32 length);
};

// DQ VI (iOS script::CmdEffectLoop): endless effect sprites, up to 32 slots
struct CmdEffectLoop : ScriptCommand {
    int index_[32];                     // 0x04
    CmdEffectLoop();
    virtual void initialize(char* param);
    virtual int isEnd();
};

bool cmdMapAnimationA(void* param);
bool cmdSetMapCollision(void* param);
bool cmdSetEventDoor(void* param);
bool cmdSetFloorMapObject(void* param);
bool cmdFurnitureMoveRequest(void* param);
bool cmdIsMapTreasure(void* param);
bool cmdSetFurniturePosition(void* param);
bool cmdFurnitureFadeout(void* param);
bool cmd_set_particle_draw(void* param);
bool cmd_set_particle_max(void* param);
bool cmd_set_furniture_gaze(void* param);
bool cmdSetSurfaceOnOff(void* param);
bool cmdCheckHitMapUid(void* param);
bool cmdCheckSurface(void* param);
bool cmd_setup_gimmick_move(void* param);
bool cmdFurnitureCollMove(void* param);
bool cmdSetCharaPosToMapObj(void* param);
bool cmdSetIkadaArea();
bool cmdDelScriptMapObject(void* param);
bool cmdSetShipInfo(void* param);
bool cmdSetRockRelocation(void* param);
bool cmdSetRockSave(void* param);
bool cmdSetMirrorCharacter(void* param);
bool cmdIsInMirror(void* param);
bool cmdAddMirrorCharacter(void* param);
bool cmdIsTilePuzzle();
bool cmdSetupGimmick(void* param);
bool cmdSetShopListFlag(void* param);
bool cmdCheckComeback();

extern MapAnimationB g_MapAnimationB;
extern FurnitureMove g_FurnitureMove;
extern FurnitureMove2 g_FurnitureMove2;
extern FurnitureRotate g_FurnitureRotate;
extern FurnitureGroupMove g_FurnitureGroupMove;
extern FurnitureGroupRotate g_FurnitureGroupRotate;
extern CofferProcess g_CofferProcess;
extern CmdSetSpotLight g_CmdSetSpotLight;
extern MapObjGimmickMove g_MapObjGimmickMove;
extern CmdEffectLoop g_CmdEffectLoop;
