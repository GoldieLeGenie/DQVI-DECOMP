#pragma once
#include <globaldefs.h>
#include "main/debug/DebugDisplay.hpp"
#include "main/status/GameFlag.hpp"

// Debug info page: position, flags, message IDs, play time, curling stone and dss array warnings
// (DQ VI layout, 0x59C bytes)
struct DebugInfo : DebugDisplay {
    // vtable                                   // 0x000
    int drawMode_;                                 // 0x004 2
    int unused_08;                                 // 0x008
    int showPosition_;                          // 0x00C
    int showWorldTime_;                         // 0x010
    int showPlayTime_;                          // 0x014
    int showMessageID_;                         // 0x018
    int showFlag_;                              // 0x01C
    int showArrayWarning_;                      // 0x020
    int showLog_;                               // 0x024
    int logEnabled_;                                 // 0x028 1
    int unused_2c;                                 // 0x02C
    int unused_30;                                 // 0x030
    int showCurlingStone_;                      // 0x034 DQ VI (curling part only)
    int showCurlingMagic_;                      // 0x038 DQ VI (curling part only)
    int areaFlagTop_;                           // 0x03C first flag shown
    int globalFlagTop_;                         // 0x040
    int localFlagTop_;                          // 0x044
    status::GameFlag areaFlag_;                 // 0x048 flags compared with the current ones
    status::GameFlag localFlag_;                // 0x0C8
    status::GameFlag globalFlag_;               // 0x148
    short dir_;                                 // 0x1C8
    int posX_;                                  // 0x1CC
    int posY_;                                  // 0x1D0
    int posZ_;                                  // 0x1D4
    char dirText_[0x20];                        // 0x1D8
    char posXText_[0x20];                       // 0x1F8
    char posYText_[0x20];                       // 0x218
    char posZText_[0x20];                       // 0x238
    int messageID_[16];                         // 0x258
    int logIndex_;                              // 0x298
    char log_[24][0x20];                        // 0x29C

    DebugInfo();
    virtual void initialize();
    virtual void draw();
    void drawArrayWarnings(int x, int y);       // array warnings
    void drawCurlingMagic(int x, int y);        // DQ VI: magic of the curling stone
    void drawCurlingStone(int x, int y);        // DQ VI: position, momentum and speed of the curling stone
    void drawPosition(int x, int y);            // position, map name, walk count
    void clearMessageIDs();                     // clear the message IDs
    void drawMessageIDs(int x, int y);          // the 16 message IDs
    void drawFlags(int x, int y);               // area, local and global flags
    void drawFlagTable(int x, int y, char kind, status::GameFlag* flag, int top, int lines, status::GameFlag* prevFlag);
    void drawWorldTime(int x, int y);           // DQ VI: empty
    void drawPlayTime(int x, int y);            // play time
    void clearLog();                            // clear the log
    void drawLog(int x, int y);                 // log
};

extern DebugInfo gDebugInfo;
