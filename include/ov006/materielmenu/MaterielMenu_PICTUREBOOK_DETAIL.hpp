#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// monster book: page of one monster (DQ VI: code in ov006, instance in ov013)
struct MaterielMenu_PICTUREBOOK_DETAIL : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int isOpen_;                                // 0x8C
    short activeMonster_;                       // 0x90 book index
    short monsterIndex_;                        // 0x92

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void checkPage(bool next);
    void setMenuItem();                         // DQ V: MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME
};

extern MaterielMenu_PICTUREBOOK_DETAIL gMaterielMenu_PICTUREBOOK_DETAIL;
