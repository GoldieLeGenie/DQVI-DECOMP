#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the script system commands (iOS script::cmd* order); DQ V names are kept where the command exists there

struct Cmd_key_wait_typeB : ScriptCommand {
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

// iOS CmdSystemWait
struct GameWait : ScriptCommand {
    int count_;                         // 0x04
    int countFrame_;                    // 0x08
    virtual void initialize(char* param);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

// DQ VI (iOS CmdMiniGame)
struct CmdMiniGame : ScriptCommand {
    virtual void initialize(char* param);
    virtual int isEnd();
};

struct CmdRiseupPlayerEquip : ScriptCommand {
    int ctrlID_;                        // 0x04
    virtual void initialize(char* param);
    virtual void execute() {}
    virtual int isEnd();
};

// DQ VI (iOS CmdGetItemWithMessage): a jingle with the "you got" message, then where the item went
struct CmdGetItemWithMessage : ScriptCommand {
    int ended_;                         // 0x04
    int nextMessage_;                   // 0x08
    int item_;                          // 0x0C
    int playerIndex_;                   // 0x10
    int getItem();
    virtual void initialize(char* param);
    virtual void execute();
    virtual int isEnd();
};

bool cmdSetup(void* param);
bool cmdPlayerLock(void* param);
bool cmdSetItem(void* param);
bool cmdSetGold(void* param);
bool cmdSetCoin(void* param);
bool cmd_set_random2(void* param);
bool cmdSetRulaLook(void* param);
bool cmdCheckMoney(void* param);
bool cmd_set_wait_counter(void* param);
bool isWaitCounter();
bool waitOperation();
bool cmd_set_day_count(void* param);
bool isDayCount(void* param);
bool cmd_set_forward_counter(void* param);
bool cmd_set_chapter(void* param);
bool cmd_set_basha_go_into(void* param);
bool cmd_is_load_init(void* param);
bool cmd_save_last_party();
bool cmd_map_black();
bool cmdIsTimezone(void* param);
bool cmdSetTimezone(void* param);
bool cmdCharcter3DRotate(void* param);
bool cmd_set_sleep_near(void* param);
bool cmd_start_opening(void* param);
bool cmd_the_end();
int cmd_check_the_end();
bool cmd_check_endroll();
bool cmd_map_change_timezone(void* param);
bool cmd_set_lura_message(void* param);
bool cmd_check_event_item2(void* param);
bool cmdCheckUseEventItem(void* param);
bool cmd_check_event_magic(void* param);
bool cmdSetSackItem(void* param);
bool cmdExecRuraLink();
bool cmdCoercionSort(void* param);
bool cmdSetShopList(void* param);
bool cmdChangeShopChapter(void* param);
bool cmdSetMagicMove(void* param);
bool cmdSetFadeDisable();
bool cmdSetOpenMenuFlag(void* param);
bool cmdSubGoldInn(void* param);
bool cmdCheckInnGold(void* param);
bool cmdCheckItemUser(void* param);
bool cmdIsUseEventItem(void* param);
bool cmdSetVehicle(void* param);

extern Cmd_key_wait_typeB gCmd_key_wait_typeB;
extern CmdMiniGame gCmdMiniGame;
extern GameWait g_GameWait;
extern CmdRiseupPlayerEquip g_CmdRiseupPlayerEquip;
extern CmdGetItemWithMessage gCmdGetItemWithMessage;
