#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the commands use ScriptCommand's execute/terminate unless noted
struct CmdSpeakToPlayer : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdSpeakToPlayer2 : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdSpeakToPlayerWaitClosing : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdSpeakToPlayer2WaitClosing : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct MenuShop : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct Speak_to_player_self_closing : ScriptCommand {
    unsigned int frame_;                // 0x04
    unsigned int count_;                // 0x08
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct EventInn : ScriptCommand {
    unsigned int type_;                 // 0x04
    unsigned int index_;                // 0x08
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct FriendMonsterAzuke : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS script::CmdSelectMenu): the script choice menu
struct CmdSelectMenu : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

// DQ VI (iOS script::CmdBasicMenu): the script talk menu
struct CmdBasicMenu : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

bool cmd_not_use_load_message();
bool cmdBookingMacroPanther(void* param);
bool cmdDecisionMacroPanther();
bool cmdSetMacroPanther();
bool cmdSetMacroKeywords1(void* param);
bool cmdSetMacroKeywords2(void* param);
bool cmdSetMacroKeywords3(void* param);

extern Speak_to_player_self_closing gSpeak_to_player_self_closing;
extern CmdSpeakToPlayer gCmdSpeakToPlayer;
extern CmdSpeakToPlayer2 gCmdSpeakToPlayer2;
extern CmdSpeakToPlayerWaitClosing gCmdSpeakToPlayerWaitClosing;
extern CmdSpeakToPlayer2WaitClosing gCmdSpeakToPlayer2WaitClosing;
extern MenuShop g_MenuShop;
extern EventInn gEventInn;
extern FriendMonsterAzuke g_FriendMonsterAzuke;
extern CmdSelectMenu gCmdSelectMenu;
extern CmdBasicMenu gCmdBasicMenu;
