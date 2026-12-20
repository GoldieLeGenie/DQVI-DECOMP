#pragma once
#include <globaldefs.h>
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI best dresser contest script commands (iOS script::cmdSetupContestCharacter ... CmdRandomJudgeMessage)

struct PARAM_SETUP_CONTEST_CHARACTER {
    unsigned int entry;
};

struct PARAM_CHANGE_CONTEST_CHARACTER {
    unsigned int chara;
    unsigned int index;
};

struct PARAM_CHECK_WINNER {
    unsigned int index;
};

struct PARAM_IS_OTHERS_CONTEST {
    unsigned int contest;
};

struct PARAM_CONTEST_CHARACTER_MESSAGE {
    unsigned int index;
};

struct PARAM_CONTEST_MENU {
    unsigned int flag[6];               // type/index pairs set by the result of the menu
};

struct CmdContestCharacterMessage : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CmdContestMenu : ScriptCommand {
    unsigned int flag_[6];              // 0x04
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CmdAdjudicatorMessage : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

struct CmdRandomJudgeMessage : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

bool cmdSetupContestCharacter(void* param);
bool cmdChangeContestCharacter(void* param);
bool cmdCheckWinner(void* param);
bool cmdSetupAdjudicator();
bool cmdSetupOtherContest();
bool cmdGetContestPrize();
bool cmdSetMacroContestRank();
bool cmdSetMacroLimitation();
bool cmdSetMacroCPoints();
bool cmdSetMacroNumberOfWinner();
bool cmdSetMacroWinner();
bool cmdSetMacroEntryNumber();
bool cmdSetMacroJudge();
bool cmdSetMacroOtherContest();
bool cmdSetMacroContestIName();
bool cmdChangeRandomJudgeCg();
bool cmdIsOthersContest(void* param);

extern CmdContestCharacterMessage gCmdContestCharacterMessage;
extern CmdContestMenu gCmdContestMenu;
extern CmdAdjudicatorMessage gCmdAdjudicatorMessage;
extern CmdRandomJudgeMessage gCmdRandomJudgeMessage;
