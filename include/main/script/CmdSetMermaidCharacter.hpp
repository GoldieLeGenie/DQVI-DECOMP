#pragma once
#include <globaldefs.h>
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI (iOS script::CmdSetMermaidCharacter): a map character that follows the party's ship as a mermaid
struct CmdSetMermaidCharacter : ScriptCommand {
    int mermaid_;                       // 0x04 the mermaid is in the party (player index 0x10)
    int fade_;                          // 0x08
    int moveType_;                      // 0x0C the player's move type at the last frame
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
    void townExecute();
    void fieldExecute();
};

bool cmdSetCharacterAction(void* param);
bool cmdSetPartyFrame(void* param);

extern CmdSetMermaidCharacter gCmdSetMermaidCharacter;
