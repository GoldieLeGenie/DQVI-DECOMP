#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// monster book: list of the monsters, 16 per page (DQ VI: code in ov006, instance in ov013)
struct MaterielMenu_PICTUREBOOK_ROOT : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int onePage_;                               // 0x8C DQ VI: no other page has a known monster
    char m_activeMonster;                       // 0x90
    char m_nowPage;                             // 0x91

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void changePage(bool next, int active);
    bool checkPage();
    void setMenuItem();                         // DQ V: MenuTemplate_materiel::MATERIEL_PICTUREBOOK_SELECT
};

extern MaterielMenu_PICTUREBOOK_ROOT gMaterielMenu_PICTUREBOOK_ROOT;
