#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the classes keep ScriptCommand's execute and terminate unless noted (iOS script::Cmd* classes)

struct CmdMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdMessage2 : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdMessageWaitClosing : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdMessage2WaitClosing : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct MenuYesNo : ScriptCommand {
    unsigned int type_;                 // 0x04
    unsigned int index_;                // 0x08
    unsigned int position_;             // 0x0C
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct Menu_save : ScriptCommand {
    int type_;                          // 0x04
    int unused_08;                         // 0x08
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS CmdRandomMessage2): DQ V's cmd_random_message as a command
struct RandomMessage2 : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct MessageWithSound : ScriptCommand {
    int musicNo_;                       // 0x04
    int preMusicNo_;                    // 0x08
    int lastMessage_;                   // 0x0C
    int playStart_;                     // 0x10
    int playEnd_;                       // 0x14
    int flag_;                          // 0x18 1: do not restore the previous music
    int wait_;                          // 0x1C
    int restart_;                       // 0x20 play the music with playRestart
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct Message1SelfClosing : ScriptCommand {
    unsigned int count_;                // 0x04
    unsigned int frame_;                // 0x08
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct ShakeMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct DelayMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct NarrationMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct NarrationMessage2 : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS CmdSpecialMenu): the save menu or one of two ov001 menus
struct SpecialMenu : ScriptCommand {
    unsigned char type_;                // 0x04
    virtual void initialize(char* param);
    virtual int isEnd();
};

bool cmd_set_macro_actor();
bool cmd_set_macro_target();
bool cmd_set_macro_target_index(void* param);
bool cmdSetMacroTargetWithDeath(void* param);
bool cmdSetMacroMName(void* param);
bool cmdSetMacroSpell(void* param);
bool cmd_set_macro_i_name(void* param);
bool cmdSetMacroMedalPrize();
bool cmd_set_message_sound(void* param);
bool cmdSetMacroFare();
bool cmdSetMacroEntryRank();
bool cmdSetMacroChallenger();
bool cmdSetMacroXWins();
bool cmdSetMacroNextBattle();
bool cmdSetMacroGInnBill(void* param);

extern CmdMessage gCmdMessage;
extern CmdMessage2 gCmdMessage2;
extern CmdMessageWaitClosing gCmdMessageWaitClosing;
extern CmdMessage2WaitClosing gCmdMessage2WaitClosing;
extern MenuYesNo g_MenuYesNo;
extern Menu_save gMenu_save;
extern RandomMessage2 gRandomMessage2;
extern MessageWithSound g_MessageWithSound;
extern Message1SelfClosing gMessage1SelfClosing;
extern ShakeMessage gShakeMessage;
extern DelayMessage gDelayMessage;
extern NarrationMessage g_NarrationMessage;
extern NarrationMessage2 g_NarrationMessage2;
extern SpecialMenu gSpecialMenu;
