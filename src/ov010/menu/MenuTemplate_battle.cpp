#pragma ipa file
#include "ov018/menu/MenuTemplate_battle.hpp"
#include "ov018/menu/BattleMenu.hpp"

// touch areas of the battle menus

static MENUITEM_DATA s_FightCancel_menu[] = {
        {1, 2, 0xde, 0x86, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_Cancel_menu[] = {
        {2, 0xff, 0xde, 0x9e, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_MenuIcon2x2_menuB[] = {
        {1, 2, 0x40, 0x80, 0x48, 0x20},
        {1, 2, 0x88, 0x80, 0x48, 0x20},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_ArrayChangeTo4x1_menu[] = {
        {1, 2, 0x14, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x3c, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x64, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x8c, 0x7a, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_Magic2x4_menu[] __attribute__((aligned(4))) = {
        {1, 2, 0x14, 0x0c, 0x68, 0x18},
        {1, 2, 0x8c, 0x0c, 0x68, 0x18},
        {1, 2, 0x14, 0x24, 0x68, 0x18},
        {1, 2, 0x8c, 0x24, 0x68, 0x18},
        {1, 2, 0x14, 0x3c, 0x68, 0x18},
        {1, 2, 0x8c, 0x3c, 0x68, 0x18},
        {1, 2, 0x14, 0x54, 0x68, 0x18},
        {1, 2, 0x8c, 0x54, 0x68, 0x18},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_Tactics3x2_menu[] __attribute__((aligned(4))) = {
        {1, 2, 0x24, 0x60, 0x36, 0x18},
        {1, 2, 0x64, 0x60, 0x36, 0x18},
        {1, 2, 0xa4, 0x60, 0x36, 0x18},
        {1, 2, 0x24, 0x80, 0x36, 0x18},
        {1, 2, 0x64, 0x80, 0x36, 0x18},
        {1, 2, 0xa4, 0x80, 0x36, 0x18},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_Party2x2_menu[] = {
        {1, 2, 0x0c, 0x14, 0x70, 0x38},
        {1, 2, 0x84, 0x14, 0x70, 0x38},
        {1, 2, 0x0c, 0x54, 0x70, 0x38},
        {1, 2, 0x84, 0x54, 0x70, 0x38},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_ArrayMenu2x1_menu[] = {
        {1, 2, 0x26, 0x86, 0x4e, 0x0e},
        {1, 2, 0x86, 0x86, 0x4e, 0x0e},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_TacticsChange5x1_menu[] = {
        {1, 2, 0x24, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x4c, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x74, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x9c, 0x7a, 0x1c, 0x1c},
        {1, 2, 0xc4, 0x7a, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_ArrayChange4x1_menu[] = {
        {1, 2, 0x34, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x5c, 0x7a, 0x1c, 0x1c},
        {1, 2, 0x84, 0x7a, 0x1c, 0x1c},
        {1, 2, 0xac, 0x7a, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_MenuIcon2x2_menuA[] = {
        {1, 2, 0x40, 0x80, 0x48, 0x20},
        {1, 2, 0x88, 0x80, 0x48, 0x20},
        {1, 2, 0x40, 0xa0, 0x48, 0x20},
        {1, 2, 0x88, 0xa0, 0x48, 0x20},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_ArrayAll5x2_menu[] __attribute__((aligned(4))) = {
        {1, 2, 0x14, 0x72, 0x1c, 0x1c},
        {1, 2, 0x3c, 0x72, 0x1c, 0x1c},
        {1, 2, 0x64, 0x72, 0x1c, 0x1c},
        {1, 2, 0x8c, 0x72, 0x1c, 0x1c},
        {1, 2, 0xb4, 0x72, 0x1c, 0x1c},
        {1, 2, 0x14, 0x9a, 0x1c, 0x1c},
        {1, 2, 0x3c, 0x9a, 0x1c, 0x1c},
        {1, 2, 0x64, 0x9a, 0x1c, 0x1c},
        {1, 2, 0x8c, 0x9a, 0x1c, 0x1c},
        {1, 2, 0xb4, 0x9a, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};


static MENUITEM_DATA s_EnemyRect_menu[] = {
        {1, 2, 0, 0, 0, 0},
        {0xff, 0xff, 0, 0, 0, 0},
};

static MENUITEM_DATA s_PageArrow_menu[] = {
        {1, 2, 6, 6, 0x1c, 0x1c},
        {0xff, 0xff, 0, 0, 0, 0},
};

THUMB void setupBattleCancel(menu::MenuItem* menuItem)
{
    menuItem->setMenuItem(s_Cancel_menu, 1, 1, 1);
}

THUMB void setupBattleFightCancel(menu::MenuItem* menuItem)
{
    menuItem->setMenuItem(s_FightCancel_menu, 1, 1, 1);
}

THUMB void setupBattleMenuIcon2x2(menu::MenuItem* menuItem, int max, int active)
{
    if (max < 4) {
        menuItem->setMenuItem(s_MenuIcon2x2_menuB, 2, 2, max);
    } else {
        menuItem->setMenuItem(s_MenuIcon2x2_menuA, 2, 2, 4);
    }
    menuItem->active_ = active;
}

THUMB void setupBattleMagic2x4(menu::MenuItem* menuItem, int max)
{
    menuItem->setMenuItem(s_Magic2x4_menu, 2, 4, max);
}

THUMB void setupBattleTactics3x2(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_Tactics3x2_menu, 3, 2, 6);
    menuItem->active_ = active;
}

THUMB void setupBattleParty2x2(menu::MenuItem* menuItem, int max)
{
    menuItem->setMenuItem(s_Party2x2_menu, 2, 2, max);
}

THUMB void setupBattleArrayMenu2x1(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_ArrayMenu2x1_menu, 2, 1, 2);
    menuItem->active_ = active;
}

THUMB void setupBattleTacticsChange5x1(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_TacticsChange5x1_menu, 5, 1, max);
    menuItem->active_ = active;
}

THUMB void setupBattleArrayChange4x1(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_ArrayChange4x1_menu, 4, 1, max);
    menuItem->active_ = active;
}

THUMB void setupBattleArrayChangeTo4x1(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_ArrayChangeTo4x1_menu, 4, 1, max);
    menuItem->active_ = active;
}

THUMB void setupBattleArrayAll5x2(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_ArrayAll5x2_menu, 5, 2, max);
    menuItem->active_ = active;
}

THUMB void setupBattleEnemyIcons(menu::MenuItem* menuItem, int active, menu::TOUCHRECT* rect, int count)
{
    static MENUITEM_DATA menu[] __attribute__((aligned(4))) = {
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {1, 2, 0, 0, 0, 0},
        {0xff, 0xff, 0, 0, 0, 0},
    };
    int i = 0;
    if (count > 0) {
        MENUITEM_DATA* data = menu;
        do {
            if (i < count) {
                data->x = rect->x;
                data->y = rect->y;
                data->w = rect->width;
                data->h = rect->height;
            }
            i++;
            rect++;
            data++;
        } while (i < count);
    }
    menuItem->setMenuItem(menu, 12, 1, count);
    menuItem->active_ = active;
}

THUMB void setupBattleEnemyRect(menu::MenuItem* menuItem)
{
    s_EnemyRect_menu[0].x = 0;
    s_EnemyRect_menu[0].y = 0x20;
    s_EnemyRect_menu[0].w = 0x100;
    s_EnemyRect_menu[0].h = 0x60;
    menuItem->setMenuItem(s_EnemyRect_menu, 1, 1, 1);
}

THUMB void setupBattlePageArrow(menu::MenuItem* menuItem, int active, int max, int x, int y)
{
    menuItem->setMenuItem(s_PageArrow_menu, 1, 1, 1);
    if (max == 0) {
        menuItem->setMenuItem(s_PageArrow_menu, 1, 1, 0);
        return;
    }
    menuItem->active_ = active;
    menuItem->setBaseXY(x, y);
}

