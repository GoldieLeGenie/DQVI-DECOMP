#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI town character commands (this class order gives the ROM vtable order).
// DQ V names are kept where the command exists in DQ V; the iOS names are given in the comments.

struct CharacterMoveToParty : ScriptCommand {           // iOS CmdCharacterMoveParty
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterMove2ToParty : ScriptCommand {          // iOS CmdCharacterMove2Party
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct Cmd_chara_move_line_to_player : ScriptCommand {  // iOS CmdCharaMoveLineToPlayer
    bool waitMenu_;                     // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterMove2ToPlayer : ScriptCommand {         // iOS CmdCharacterMove2Player
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterMoveToPlayer : ScriptCommand {          // iOS CmdCharacterMovePlayer
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterActionGaze : ScriptCommand {            // iOS CmdCharacterActionGaze
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterActionMiniJump : ScriptCommand {        // iOS CmdCharacterActionJump
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterActionNormalJump : ScriptCommand {      // iOS CmdCharacterNormalJump
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct FadeinCharacter : ScriptCommand {                // iOS CmdFadeinCharacter (fade in and out)
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterRiseup : ScriptCommand {                // iOS CmdCharacterEffectMark
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct Cmd_character_rgb_anim2 : ScriptCommand {        // iOS CmdCharacterRgbAnim2
    int endFlag_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterHueChange : ScriptCommand {             // iOS CmdSetCharacterHue
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CmdSsaSynchroWait : ScriptCommand {
    int counter_;                       // 0x04
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CmdSsaSynchroNull : ScriptCommand {
    int ctrl_;                          // 0x04
    int nullIndex_;                     // 0x08
    int nullNo_;                        // 0x0C
    int frame_;                         // 0x10
    int target_;                        // 0x14
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CmdSsaAs2d : ScriptCommand {
    int ctrl_;                          // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CharacterMoveTo : ScriptCommand {                // iOS CmdCharacterMoveTo
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterMove2To : ScriptCommand {               // iOS CmdCharacterMove2To
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterWait : ScriptCommand {                  // iOS CmdCharacterWait
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharacterTremble : ScriptCommand {               // iOS CmdCharacterActionTremble
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct CharaRot : ScriptCommand {                       // iOS CmdSetCharaRot
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct Cmd_chara_line_move : ScriptCommand {            // iOS CmdCharacterLineMove
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct Cmd_chara_line_move2 : ScriptCommand {           // iOS CmdCharacterLineMove2
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

bool cmd_set_chara_coll(void* param);                   // iOS cmdSetPassiveCharaColl
bool cmdCharacterActionDisplay(void* param);
bool cmdSetCharacterCollision(void* param);
bool cmd_character_move_random(void* param);            // iOS cmdCharacterMoveRandom
bool cmd_character_move_passive();                      // iOS cmdCharacterMovePassive
bool cmd_set_chara_motion2(void* param);                // iOS cmdSetCharaMotion2
bool cmd_set_chara_synchro(void* param);                // iOS cmdSetCharaSynchronizedMove
bool cmd_set_chara_mortion_lock(void* param);           // iOS cmdSetCharaMortionLock
bool cmd_chara_alpha(void* param);                      // iOS cmdCharaAlpha
bool cmd_copy_party_chara(void* param);                 // iOS cmdCopyPartyChara
bool cmdSetCharacterScale(void* param);
bool cmdBtlReturnProcess(void* param);
bool cmdSetCharacterFrame(void* param);
bool cmdMoveUpdownCharacter(void* param);
bool cmdRotationCharacter(void* param);
bool cmdStopUpdownCharacter(void* param);
bool cmdCharacterBoxtest(void* param);
bool cmdSetCharacterNearDisplay(void* param);
bool cmdSetCharacterHueInit(void* param);
bool cmd_is_talked_at_shop(void* param);                // iOS cmdIsSpeaked
bool cmd_character_swing_round(void* param);            // iOS cmdCharacterSwingRound
bool cmdCharacterMoveRoam(void* param);
bool cmdSetCharacterPosition(void* param);
bool cmdSetCharacterDirection(void* param);
bool Cmd_chara_start_action(void* param);               // iOS cmdCharaStartAction
bool cmd_character_set_coll_stage(void* param);         // iOS cmdCharacterSetCollStage
bool cmd_character_pose_change(void* param);            // iOS cmdCharacterPoseChange
bool cmd_is_character_direction(void* param);           // iOS cmdIsCharacterDirection
bool cmd_is_character_front(void* param);               // iOS cmdIsCharacterFront
bool cmd_is_trigger_distance(void* param);              // iOS cmdIsTriggerDistance
bool cmd_chara_voice(void* param);                      // iOS cmdCharaVoice
bool cmdCopyStandbyPartyForArena(void* param);
bool cmdPartyCheckWall();
bool cmdIsCharacterFrontView(void* param);

extern CharacterMoveToParty g_CharacterMoveToParty;
extern CharacterMove2ToParty g_CharacterMove2ToParty;
extern CharacterMove2ToPlayer g_CharacterMove2ToPlayer;
extern CharacterMoveToPlayer g_CharacterMoveToPlayer;
extern Cmd_chara_move_line_to_player gCmd_chara_move_line_to_player;
extern CharacterActionGaze g_CharacterActionGaze;
extern CharacterActionMiniJump gCharacterActionMiniJump;
extern CharacterActionNormalJump gCharacterActionNormalJump;
extern FadeinCharacter gFadeinCharacter;
extern CharacterRiseup g_CharacterRiseup;
extern Cmd_character_rgb_anim2 gCmd_character_rgb_anim2;
extern CharacterHueChange g_CharacterHueChange;
extern CmdSsaSynchroWait gCmdSsaSynchroWait;
extern CmdSsaSynchroNull gCmdSsaSynchroNull;
extern CmdSsaAs2d gCmdSsaAs2d;
extern CharacterMoveTo g_CharacterMoveTo;
extern CharacterMove2To g_CharacterMove2To;
extern CharacterWait g_CharacterWait;
extern CharacterTremble g_CharacterTremble;
extern CharaRot gCharaRot;
extern Cmd_chara_line_move gCmd_chara_line_move;
extern Cmd_chara_line_move2 gCmd_chara_line_move2;
