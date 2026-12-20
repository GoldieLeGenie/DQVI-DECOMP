#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the dream (tag mode) commands; names after iOS (script::Cmd*) when DQ V has none

struct SurechigaiRoot : ScriptCommand {
    unsigned int connectType_;          // 0x04
    unsigned int connectIndex_;         // 0x08
    unsigned int makeType_;             // 0x0C
    unsigned int makeIndex_;            // 0x10
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct CmdMakeDream : ScriptCommand {
    unsigned int type_;                 // 0x04
    unsigned int index_;                // 0x08
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdSurechigaiFirstMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdSurechigaiSecondMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct MakeTaishi : ScriptCommand {
    int unused_04;                         // 0x04 DQ VI: not used
    int unused_08;                         // 0x08
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct SurechigaiTaishiMessage : ScriptCommand {
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct SurechigaiTaishiInfo : ScriptCommand {
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

struct CmdMessageDreamAdmission : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdMessageNewDreamJudge : ScriptCommand {
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
};

void setFlagByType(unsigned int type, unsigned int index, unsigned int flag);
bool cmdStartSurechigaiPart();
bool cmdCheckDreamCount(void* param);
bool cmdCheckMapchangeType(void* param);
bool cmdReturnSurechigaiMenu();
bool cmdOpenDreamBook();
bool cmdSetSurechigaiCharacter();
bool cmdSetDreamCamera(void* param);
bool cmdDreamPlaceLink();
bool cmdSetMacroDreamStageX(void* param);
bool cmdRedrawSurechigaiTaishi();
bool cmdSetMacroCumlativeTotal();
bool cmdSetMacroRemainder();
bool cmdSetMacroOldDenominator();
bool cmdSetMacroOldNumerator();

extern SurechigaiRoot gSurechigaiRoot;
extern CmdMakeDream gCmdMakeDream;
extern CmdSurechigaiFirstMessage gCmdSurechigaiFirstMessage;
extern CmdSurechigaiSecondMessage gCmdSurechigaiSecondMessage;
extern MakeTaishi gMakeTaishi;
extern SurechigaiTaishiMessage gSurechigaiTaishiMessage;
extern SurechigaiTaishiInfo gSurechigaiTaishiInfo;
extern CmdMessageDreamAdmission gCmdMessageDreamAdmission;
extern CmdMessageNewDreamJudge gCmdMessageNewDreamJudge;
