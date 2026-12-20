#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town spell menu: spell list of the caster
// DQ VI: the spell is cast by action::NormalActionFlowManager
struct TownMenu_MAGIC_ROOT : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x01C
    CursorMoveGridLoop navigator_;              // 0x080
    status::UseActionParam useActionParam_;     // 0x08C
    int isUse_;                                 // 0x6EC the action flow runs
    short magicID_;                             // 0x6F0

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void useMagic();
    void useMoveMagic();
    void useMagicNoTarget();
    bool resultMagic();
};

extern TownMenu_MAGIC_ROOT gTownMenu_MAGIC_ROOT;
