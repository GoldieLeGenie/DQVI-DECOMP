#pragma ipa file
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

#pragma thumb on

namespace menu {

// not in the ROM (unreferenced, dead-stripped): only shapes mwcc's .data/.bss object order
char s_unusedLayout[32];

static MENUITEM_DATA s_DIARY_MENU_menu3[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_RUIDA_MEMBER_menu[6] = {
        {1, 2, 20, 128, 32, 24},
        {1, 2, 60, 128, 32, 24},
        {1, 2, 100, 128, 32, 24},
        {1, 2, 140, 128, 32, 24},
        {1, 2, 180, 128, 32, 24},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SCRIPT_CHOICE_TYPE2_menu[4] = {
        {1, 2, 16, 8, 216, 16},
        {1, 2, 16, 32, 216, 16},
        {1, 2, 16, 56, 216, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SCRIPT_CHOICE_TYPE1_menu[5] = {
        {1, 2, 188, 8, 56, 16},
        {1, 2, 188, 32, 56, 16},
        {1, 2, 188, 56, 56, 16},
        {1, 2, 188, 80, 56, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_COMMAND3_menu[4] = {
        {1, 2, 140, 8, 84, 16},
        {1, 2, 140, 32, 84, 16},
        {1, 2, 140, 56, 84, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_DIARY_SELECT_menu[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_DIARY_RESUME_menu[2] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };

static int s_KEYBOARD_JAP_keyX[11] = {21, 37, 53, 69, 85, 109, 125, 141, 157, 173, 197};

static int s_KEYBOARD_JAP_keyY[6] = {85, 97, 109, 121, 133, 145};

static int s_KEYBOARD_JAP_MESSAGE_keyX[11] = {21, 37, 53, 69, 85, 109, 125, 141, 157, 173, 197};

static int s_KEYBOARD_JAP_MESSAGE_keyY[6] = {109, 121, 133, 145, 157, 169};

static MENUITEM_DATA s_CELECT_BUY_menu[7] __attribute__((aligned(4))) = {
        {1, 2, 16, 12, 232, 16},
        {1, 2, 16, 36, 232, 16},
        {1, 2, 16, 60, 232, 16},
        {1, 2, 16, 84, 232, 16},
        {1, 2, 16, 108, 232, 16},
        {1, 2, 16, 132, 232, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_ICON32_5x2_menu[11] __attribute__((aligned(4))) = {
        {1, 2, 20, 84, 32, 24},
        {1, 2, 60, 84, 32, 24},
        {1, 2, 100, 84, 32, 24},
        {1, 2, 140, 84, 32, 24},
        {1, 2, 180, 84, 32, 24},
        {1, 2, 20, 124, 32, 24},
        {1, 2, 60, 124, 32, 24},
        {1, 2, 100, 124, 32, 24},
        {1, 2, 140, 124, 32, 24},
        {1, 2, 180, 124, 32, 24},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_ARENA_RANK_menu[9] __attribute__((aligned(4))) = {
        {1, 2, 11, 8, 88, 13},
        {1, 2, 11, 21, 88, 13},
        {1, 2, 11, 34, 88, 13},
        {1, 2, 11, 47, 88, 13},
        {1, 2, 11, 60, 88, 13},
        {1, 2, 11, 73, 88, 13},
        {1, 2, 11, 86, 88, 13},
        {1, 2, 11, 99, 88, 13},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SHOP_ROOT_menu[4] = {
        {1, 2, 164, 8, 88, 16},
        {1, 2, 164, 32, 88, 16},
        {1, 2, 164, 56, 88, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_DIARY_MENU_menu4[5] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_DIARY_LOAD_menu[4] = {
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {1, 2, 0, 0, 0x100, 0xc0},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SCRIPT_CHOICE_TYPE5_menu[4] = {
        {1, 2, 148, 8, 88, 16},
        {1, 2, 148, 32, 88, 16},
        {1, 2, 148, 56, 88, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SCRIPT_CHOICE_TYPE6_menu[4] = {
        {1, 2, 172, 8, 80, 16},
        {1, 2, 172, 32, 80, 16},
        {1, 2, 172, 56, 80, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_SCRIPT_CHOICE_TYPE8_menu[5] = {
        {1, 2, 156, 8, 64, 16},
        {1, 2, 156, 32, 64, 16},
        {1, 2, 156, 56, 64, 16},
        {1, 2, 156, 80, 64, 16},
        {-1, -1, 0, 0, 0, 0},
    };

static MENUITEM_DATA s_CHURCH_ROOT_menu[6] = {
        {1, 2, 124, 14, 80, 16},
        {1, 2, 124, 34, 80, 16},
        {1, 2, 124, 54, 80, 16},
        {1, 2, 124, 74, 80, 16},
        {1, 2, 124, 94, 80, 16},
        {-1, -1, 0, 0, 0, 0},
    };

void MenuTemplate_materiel::MATERIEL_SHOP_ROOT(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SHOP_ROOT_menu, 1, 3, 3);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(menu::MenuItem* menuitem, int maxCommand, int active)
{
    menuitem->setMenuItem(s_CHURCH_ROOT_menu, 1, 5, maxCommand);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_DIARY_MENU(menu::MenuItem* menuitem, int num)
{
    if (num == 3) {
        for (int i = 0; i < 3; i++) {
            s_DIARY_MENU_menu3[i].x = 18;
            s_DIARY_MENU_menu3[i].y = 16 + i * 14;
            s_DIARY_MENU_menu3[i].w = 140;
            s_DIARY_MENU_menu3[i].h = 12;
        }
        menuitem->setMenuItem(s_DIARY_MENU_menu3, 1, 3, 3);
    }
    if (num == 4) {
        for (int i = 0; i < 4; i++) {
            s_DIARY_MENU_menu4[i].x = 18;
            s_DIARY_MENU_menu4[i].y = 16 + i * 14;
            s_DIARY_MENU_menu4[i].w = 140;
            s_DIARY_MENU_menu4[i].h = 12;
        }
        menuitem->setMenuItem(s_DIARY_MENU_menu4, 1, 4, 4);
    }
}

void MenuTemplate_materiel::MATERIEL_DIARY_SELECT(menu::MenuItem* menuitem)
{
    for (int i = 0; i < 3; i++) {
        s_DIARY_SELECT_menu[i].x = 18;
        s_DIARY_SELECT_menu[i].y = 34 + i * 26;
        s_DIARY_SELECT_menu[i].w = 224;
        s_DIARY_SELECT_menu[i].h = 12;
    }
    menuitem->setMenuItem(s_DIARY_SELECT_menu, 1, 3, 3);
}

void MenuTemplate_materiel::MATERIEL_DIARY_LOAD(menu::MenuItem* menuitem)
{
    for (int i = 0; i < 3; i++) {
        s_DIARY_LOAD_menu[i].x = 18;
        s_DIARY_LOAD_menu[i].y = 90 + i * 26;
        s_DIARY_LOAD_menu[i].w = 224;
        s_DIARY_LOAD_menu[i].h = 12;
    }
    menuitem->setMenuItem(s_DIARY_LOAD_menu, 1, 3, 3);
}

void MenuTemplate_materiel::MATERIEL_DIARY_RESUME(menu::MenuItem* menuitem)
{
    s_DIARY_RESUME_menu[0].x = 18;
    s_DIARY_RESUME_menu[0].y = 90;
    s_DIARY_RESUME_menu[0].w = 224;
    s_DIARY_RESUME_menu[0].h = 12;
    menuitem->setMenuItem(s_DIARY_RESUME_menu, 1, 1, 1);
}


void MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP(menu::MenuItem* menuitem)
{
    static union {
        MENUITEM_DATA items[67];
        int align;
    } menu = {{
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[0] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[1] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[2] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[3] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[4] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[5] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[6] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[7] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[8] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[9] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_keyX[10] - 2, s_KEYBOARD_JAP_keyY[5] - 1, 14, 12},
        {-1, -1, 0, 0, 0, 0},
    }};
    menuitem->setMenuItem(menu.items, 11, 6, 66);
}

void MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP_MESSAGE(menu::MenuItem* menuitem)
{
    static union {
        MENUITEM_DATA items[67];
        int align;
    } menu = {{
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[0] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[1] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[2] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[3] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[4] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[0] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[1] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[2] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[3] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[4] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[5] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[6] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[7] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[8] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[9] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {1, 2, s_KEYBOARD_JAP_MESSAGE_keyX[10] - 2, s_KEYBOARD_JAP_MESSAGE_keyY[5] - 1, 14, 12},
        {-1, -1, 0, 0, 0, 0},
    }};
    menuitem->setMenuItem(menu.items, 11, 6, 66);
}

void MenuTemplate_materiel::MATERIEL_CELECT_BUY(menu::MenuItem* menuitem, int active, int max)
{
    menuitem->setMenuItem(s_CELECT_BUY_menu, 1, 6, max);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_ICON32_5x2(menu::MenuItem* menuitem, int active, int max)
{
    menuitem->setMenuItem(s_ICON32_5x2_menu, 5, 2, max);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_ARENA_RANK(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_ARENA_RANK_menu, 1, 8, 8);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_COMMAND3(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_COMMAND3_menu, 1, 3, 3);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE1(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SCRIPT_CHOICE_TYPE1_menu, 1, 4, 4);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE2(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SCRIPT_CHOICE_TYPE2_menu, 1, 3, 3);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE5(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SCRIPT_CHOICE_TYPE5_menu, 1, 3, 3);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE6(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SCRIPT_CHOICE_TYPE6_menu, 1, 3, 3);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE7(menu::MenuItem* menuitem, int active)
{
    MATERIEL_SCRIPT_CHOICE_TYPE1(menuitem, active);
}

void MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE8(menu::MenuItem* menuitem, int active)
{
    menuitem->setMenuItem(s_SCRIPT_CHOICE_TYPE8_menu, 1, 4, 4);
    menuitem->active_ = active;
}

void MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(menu::MenuItem* menuitem, int active, int max, int flag)
{
    if (flag != 0) {
        s_RUIDA_MEMBER_menu[0].x = flag + 20;
        s_RUIDA_MEMBER_menu[1].x = flag + 60;
        s_RUIDA_MEMBER_menu[2].x = flag + 100;
        s_RUIDA_MEMBER_menu[3].x = flag + 140;
        s_RUIDA_MEMBER_menu[4].x = flag + 180;
    }
    menuitem->setMenuItem(s_RUIDA_MEMBER_menu, 5, 1, max);
    menuitem->active_ = active;
}

}  // namespace menu
