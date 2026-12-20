#pragma ipa file
#include "ov018/menu/BattleMenu.hpp"
#include "main/menu/MenuPartsDraw.hpp"

// DQ VI: the table starts 4 bytes aligned (2 bytes after the menu)
static MenuParts s_parts[] __attribute__((aligned(4))) = {
    { 0x01, 0x00, (short)0xf000, 0, 0x00, 0x98, 0xe0, 0x28 },
    { 0x13, 0x00, 0, 0, 0x0a, 0x0a, 0, 0 },
    { 0x13, 0x00, 0, 1, 0x0a, 0x0a, 0, 0 },
    { 0x0c, 0xf4, 0, 0, 0x00, 0x98, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 1, 0x78, 0x98, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 2, 0x98, 0x98, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 3, 0xb8, 0x98, 0x18, 0x18 },
    { 0x0d, 0x09, (short)0xf100, 4, 0x20, 0xa7, 0x50, 0x18 },
    { 0xff, 0, 0, 0, 0, 0, 0, 0 },
};
static int s_param[32];

THUMB void BattleMenu_TEST::menuSetup()
{
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_DOWN);
}

THUMB void BattleMenu_TEST::menuExecute()
{
    static MENUITEM_DATA menu[] = {
        {1, 2, 0x06, 0x9e, 0x74, 0x1c},
        {1, 2, 0x7e, 0x9e, 0x1c, 0x1c},
        {1, 2, 0x9e, 0x9e, 0x1c, 0x1c},
        {1, 2, 0xbe, 0x9e, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(menu, 4, 1, 4);
    if (menuItem_.result_ != 0) {
        redraw_ = 1;
    }
}

// DQ VI: the parameter pointer stays in r1 for the call (not reloaded as in DQ V)
#pragma opt_propagation off
THUMB void BattleMenu_TEST::menuDraw()
{
    int* param = s_param;
    param[0] = 9;
    param[1] = 0xb;
    param[2] = 0;
    param[3] = 0xa;
    // "@テストです" ("this is a test")
    param[4] = (int)"@\x83\x65\x83\x58\x83\x67\x82\xc5\x82\xb7";
    drawMenuPartsPlain(s_parts, param);
    menuItem_.drawActive();
}

#pragma opt_propagation reset

THUMB void BattleMenu_TEST::menuUpdate()
{
    menuItem_.execInput();
}
