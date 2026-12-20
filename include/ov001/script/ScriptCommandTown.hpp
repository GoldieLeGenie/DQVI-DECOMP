#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI town script commands (iOS script::CmdEffectWait ... cmdDeleteFurnitureItem). The DQ V names are kept;
// DQ VI merged DQ V's *Init / *Abs variants into one command with a mode parameter, and the commands without
// an execute use ScriptCommand's execute/terminate. The class order gives the ROM vtable order.

// iOS CmdEffectWait
struct LocationEffect : ScriptCommand {
    int index;                          // 0x04
    int wait_;                          // 0x08
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdEffectMove
struct LocationEffectMove : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdEffectFade
struct LocationEffectFade : ScriptCommand {
    int index;                          // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdMapFlash
struct MapFlash : ScriptCommand {
    int count_;                         // 0x04
    int countFrame_;                    // 0x08
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdMapSetBackColor (mode 1 = DQ V's MapBackGroundColorInit)
struct MapBackGroundColor : ScriptCommand {
    int current_;                       // 0x04
    int index_;                         // 0x08
    int count_;                         // 0x0C
    int countFrame_;                    // 0x10
    int mode_;                          // 0x14
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdMapBlendColor (mode 1 runs g_MapBlendColorInit)
struct MapBlendColor : ScriptCommand {
    dss::Fix32Vector3 rate_;            // 0x04
    int count_;                         // 0x10
    int countFrame_;                    // 0x14
    int mode_;                          // 0x18
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdMapBlendInit
struct MapBlendColorInit : ScriptCommand {
    dss::Fix32Vector3 rate_;            // 0x04
    int count_;                         // 0x10
    int countFrame_;                    // 0x14
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdOpenGlobalMap
struct GlobalMapOpen : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdCloseGlobalMap
struct GlobalMapClose : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdMapCameraPosition (with DQ V's MapCameraPositionAbs as a flag)
struct MapCameraPosition : ScriptCommand {
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdMapCameraAngle
struct MapCameraAngle : ScriptCommand {
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdMapCameraGaze
struct MapCameraGaze : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdCameraChangeDistance
struct CameraChangeDistance : ScriptCommand {
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdCameraMovePov
struct CameraMovePov : ScriptCommand {
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdCameraResetDistance
struct CameraResetDistance : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdCameraMoveToPlayer
struct CameraMoveToPlayer : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdMapEventCamera
struct MapEventCamera : ScriptCommand {
    int count_;                         // 0x04
    int countFrame_;                    // 0x08
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdSetCameraAngleAbs
struct Cmd_set_camera_angle_abs : ScriptCommand {
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// iOS CmdDoorAction
struct Cmd_door_action : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};


bool cmdIsTrigger2(void* param);
bool cmd_is_trigger2_character(void* param);
bool cmdSetOverviewPosition(void* param);
bool cmdSetOverviewChurchPosition(void* param);
bool cmdSetGlobalMapPosition(void* param);
bool cmd_map_animation(void* param);
bool cmd_map_shake(void* param);
bool cmd_effect_blur(void* param);
bool cmn_camera_lock_pov(void* param);
bool cmdEffectModel(void* param);
bool cmd_camera_lock_target_player(void* param);
bool cmd_camera_clip_distance(void* param);
bool cmd_camera_near(void* param);
bool cmd_is_trigger3(void* param);
bool cmd_is_open_door(void* param);
bool cmd_set_door_close();
bool cmd_map_camera_default_angle(void* param);
bool cmd_set_camera_limit(void* param);
bool cmd_delete_furniture_item(void* param);

extern LocationEffect g_LocationEffect;
extern LocationEffectMove g_LocationEffectMove;
extern LocationEffectFade g_LocationEffectFade;
extern MapFlash g_MapFlash;
extern MapBackGroundColor gMapBackGroundColor;
extern MapBlendColor g_MapBlendColor;
extern MapBlendColorInit g_MapBlendColorInit;
extern GlobalMapOpen g_GlobalMapOpen;
extern GlobalMapClose g_GlobalMapClose;
extern MapCameraPosition gMapCameraPosition;
extern MapCameraAngle gMapCameraAngle;
extern MapCameraGaze gMapCameraGaze;
extern MapEventCamera gMapEventCamera;
extern CameraChangeDistance gCameraChangeDistance;
extern CameraResetDistance gCameraResetDistance;
extern CameraMovePov gCameraMovePov;
extern CameraMoveToPlayer gCameraMoveToPlayer;
extern Cmd_set_camera_angle_abs gCmd_set_camera_angle_abs;
extern Cmd_door_action gCmd_door_action;
