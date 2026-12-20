#pragma once
#include "main/menu/MenuBase.hpp"

struct CommonMenu_YESNO : menu::MenuBase {
    menu::MenuItem menuItem_;   /* 0x1C */
    int wait_;                  /* 0x80 */
    int superCancel_;           /* 0x84 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    void setYesNo(int cursor);
    void setPosition(int x, int y);
    void setSuperCancel(int flag);
};

extern CommonMenu_YESNO gCommonMenuYesNo;

// DQ VI: menu that shows queued messages, each cut in up to 4 lines (vtable 0x020a17d4)
struct CommonMenu_MESSAGE : menu::MenuBase {
    int queue_[8];              /* 0x01C messages waiting */
    int unused_3c;                 /* 0x03C */
    int message_;               /* 0x040 message shown */
    char line_[4][0x200];       /* 0x044 */
    int lineCount_;             /* 0x844 */
    int displayLine_;                /* 0x848 */
    int displayCounter_;                /* 0x84C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();

    void nextMessage();
};
