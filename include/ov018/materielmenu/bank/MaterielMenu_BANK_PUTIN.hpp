#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// bank: deposit money (code in ov018, instance in ov013)
struct MaterielMenu_BANK_PUTIN : menu::MenuBase {
    enum PUTIN_MODE {
        PUTIN_START = 0,
        PUTIN_SELECT = 1,
        PUTIN_MAX = 2,
        PUTIN_END = 3,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    unsigned int bankMoney_;                    // 0x8C
    unsigned int goldMax_;                      // 0x90 gold in thousands: the most that can be deposited
    int putinMoney_;                            // 0x94
    char mode_;                                 // 0x98

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void bankUpdate();
    void bankPutin();
    void cancelPutin();
    void showMessage(int index1, int index2);
    void moneySelect(menu::MenuItem* menuitem, int active, int digit);  // DQ V MenuTemplate_materiel::MATERIEL_MONEY_SELECT
};

extern MaterielMenu_BANK_PUTIN gMaterielMenu_BANK_PUTIN;
