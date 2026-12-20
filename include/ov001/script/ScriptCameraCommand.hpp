#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the camera commands are in main (iOS script::Cmd*Camera*)

// iOS CmdSetCameraTargetCharaFrame
struct Cmd_set_camera_target_chara_frame : ScriptCommand {
    int objNo_;                         // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS CmdFieldmapCameraGaze): moves the field camera to the player
struct CmdFieldmapCameraGaze : ScriptCommand {
    unsigned int count_;                // 0x04
    unsigned int frame_;                // 0x08
    int moveX_;                         // 0x0C step * 10
    int moveY_;                         // 0x10
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// DQ VI (iOS CmdFieldmapCameraPosition): moves the field camera to a position
struct CmdFieldmapCameraPosition : ScriptCommand {
    int posX_;                          // 0x04
    int posY_;                          // 0x08
    int moveX_;                         // 0x0C step * 10
    int moveY_;                         // 0x10
    unsigned int count_;                // 0x14
    unsigned int frame_;                // 0x18
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// DQ VI (iOS CmdSetEventCamera): moves both town cameras to the first keys of a camera animation
struct CmdSetEventCamera : ScriptCommand {
    dss::Fix32Vector3 startPos_;        // 0x04 camera 0
    dss::Fix32Vector3 startDir_;        // 0x10
    dss::Fix32Vector3 endPos_;          // 0x1C
    dss::Fix32Vector3 endDir_;          // 0x28
    dss::Fix32Vector3 startPos1_;       // 0x34 camera 1
    dss::Fix32Vector3 startDir1_;       // 0x40
    dss::Fix32Vector3 endPos1_;         // 0x4C
    dss::Fix32Vector3 endDir1_;         // 0x58
    int frame_;                         // 0x64
    int count_;                         // 0x68
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// DQ VI (iOS CmdPlayEventCameraEnd)
struct CmdPlayEventCameraEnd : ScriptCommand {
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// DQ VI (iOS CmdPlayEventCameraFrame)
struct CmdPlayEventCameraFrame : ScriptCommand {
    int frame_;                         // 0x04
    int count_;                         // 0x08
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

bool cmdCameraActionSet(void* param);
bool cmdSetEventEffectCamera();
bool cmdIsMapEventCameraRun(void* param);
bool cmdMapEventCameraRun(void* param);
bool cmdBattleCameraAnimeForTown(void* param);

extern Cmd_set_camera_target_chara_frame gCmd_set_camera_target_chara_frame;
extern CmdFieldmapCameraGaze gCmdFieldmapCameraGaze;
extern CmdFieldmapCameraPosition gCmdFieldmapCameraPosition;
extern CmdSetEventCamera gCmdSetEventCamera;
extern CmdPlayEventCameraEnd gCmdPlayEventCameraEnd;
extern CmdPlayEventCameraFrame gCmdPlayEventCameraFrame;
