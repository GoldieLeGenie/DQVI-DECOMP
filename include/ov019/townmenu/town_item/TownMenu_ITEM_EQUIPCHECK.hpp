#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// town item menu: proposes to equip an item that was just given
struct TownMenu_ITEM_EQUIPCHECK : menu::MenuBase {
    int curseSound_;                            // 0x1C DQ VI: 1 while the jingle of a cursed equipment plays
    short itemID_;                              // 0x20
    short targetItem_;                          // 0x22
    unsigned char mode_;                        // 0x24
    unsigned char target_;                      // 0x25

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void equipItem();
    void openItemRoot();
    void showEquipMessage();
};

extern TownMenu_ITEM_EQUIPCHECK gTownMenu_ITEM_EQUIPCHECK;
