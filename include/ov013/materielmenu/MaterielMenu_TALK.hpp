#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI (ov013): talk window opened by the scripts (g_MenuStatusWork.message_/messageCount_), with an optional
// yes/no question that sets or removes a flag
struct MaterielMenu_TALK : menu::MenuBase {
    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setFlag(bool flag);
};

extern MaterielMenu_TALK gMaterielMenu_TALK;
