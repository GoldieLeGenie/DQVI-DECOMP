#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/script/ScriptBaseCommand.hpp"

// DQ VI: the common script commands (fades, music) followed by the battle commands of DQ V's ScriptBattleCommand
// that stayed in main (iOS CmdFadein ... cmdSetBtlMap)

// DQ VI (iOS CmdFadein): DQ V's FadeIn, FadeOut, FadeIn2 and FadeOut2 merged into one command
struct CmdFadein : ScriptCommand {
    short count_;                       // 0x04
    short countFrame_;                  // 0x06
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

struct Music_volume : ScriptCommand {
    int endVolume_;                     // 0x04
    dss::Fix32 add_;                    // 0x08
    int frame_;                         // 0x0C
    int counter_;                       // 0x10
    int start_;                         // 0x14
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

// DQ VI: waits for the jingle to end instead of counting frames
struct PlayMusic : ScriptCommand {
    int musicNo_;                       // 0x04
    int playEnd_;                       // 0x08
    int started_;                       // 0x0C
    int flag_;                          // 0x10 keep the music (do not restart the map's)
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

bool cmd_set_music(void* scriptParam);
bool cmd_music_pause(void* scriptParam);
bool cmd_play_music_now_map();
bool cmd_not_play_normal_sound();
bool cmdChangeField(void* scriptParam);
bool cmd_check_smallmedal();
bool cmdSearchMapObj2(void* scriptParam);
bool cmd_set_encount_disable(void* scriptParam);
bool cmd_set_encount_stage_disable(void* scriptParam);
bool cmd_disable_demolition();
bool cmdEncount(void* scriptParam);
bool cmd_encount_set_flag(void* scriptParam);
bool cmd_is_battle_turn(void* scriptParam);
bool cmd_battle_end_flag_set(void* scriptParam);
bool cmdBattleSlimeArena();
bool cmdSetBtlMap(void* scriptParam);

extern CmdFadein gCmdFadein;
extern Music_volume gMusic_volume;
extern PlayMusic gPlayMusic;
