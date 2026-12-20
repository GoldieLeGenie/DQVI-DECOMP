#pragma ipa file
#include "ov019/townmenu/MenuTemplate_town.hpp"

#pragma thumb on

// touch areas of the town menus (DQ VI)
// file-scope statics: the tables of 0x40 bytes or more are 4-aligned in the ROM (aligned is ignored on local statics)

static MENUITEM_DATA s_removeEquip[] = {
    {1, 2, 0x14, 0x6c, 0x68, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_tacticsBoxUp[] = {
    {1, 2, 0x10, 0x88, 0x56, 0x10},
    {1, 2, 0x70, 0x88, 0x56, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_itemCommandNone[] = {
    {1, 2, 0x10, 0x70, 0x40, 0x10},
    {1, 2, 0x60, 0x70, 0x40, 0x10},
    {1, 2, 0xb0, 0x70, 0x40, 0x10},
    {1, 2, 0x10, 0x88, 0x40, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_pageTargetChara[] = {
    {1, 2, 0xc, 0xc, 0x70, 0x38},
    {1, 2, 0x84, 0xc, 0x70, 0x38},
    {1, 2, 0xc, 0x4c, 0x70, 0x38},
    {1, 2, 0x84, 0x4c, 0x70, 0x38},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_selectHalfChara[] = {
    {1, 2, 0x14, 0x80, 0x20, 0x18},
    {1, 2, 0x3c, 0x80, 0x20, 0x18},
    {1, 2, 0x64, 0x80, 0x20, 0x18},
    {1, 2, 0x8c, 0x80, 0x20, 0x18},
    {1, 2, 0xb4, 0x80, 0x20, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_effectVolume[] = {
    {1, 2, 0x58, 0x42, 0x10, 0x10},
    {1, 2, 0x78, 0x42, 0x10, 0x10},
    {1, 2, 0x98, 0x42, 0x10, 0x10},
    {1, 2, 0xb8, 0x42, 0x10, 0x10},
    {1, 2, 0xd8, 0x42, 0x10, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_battleSpeed[] = {
    {1, 2, 0x58, 0x8a, 0x10, 0x10},
    {1, 2, 0x78, 0x8a, 0x10, 0x10},
    {1, 2, 0x98, 0x8a, 0x10, 0x10},
    {1, 2, 0xb8, 0x8a, 0x10, 0x10},
    {1, 2, 0xd8, 0x8a, 0x10, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_bgmVolume[] = {
    {1, 2, 0x58, 0x2a, 0x10, 0x10},
    {1, 2, 0x78, 0x2a, 0x10, 0x10},
    {1, 2, 0x98, 0x2a, 0x10, 0x10},
    {1, 2, 0xb8, 0x2a, 0x10, 0x10},
    {1, 2, 0xd8, 0x2a, 0x10, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_itemCommandOnlyEquip[] = {
    {1, 2, 0x10, 0x70, 0x40, 0x10},
    {1, 2, 0x60, 0x70, 0x40, 0x10},
    {1, 2, 0xb0, 0x70, 0x40, 0x10},
    {1, 2, 0x10, 0x88, 0x40, 0x10},
    {1, 2, 0x60, 0x88, 0x40, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_itemCommandOnlyShow[] = {
    {1, 2, 0x10, 0x70, 0x40, 0x10},
    {1, 2, 0x60, 0x70, 0x40, 0x10},
    {1, 2, 0xb0, 0x70, 0x40, 0x10},
    {1, 2, 0x10, 0x88, 0x40, 0x10},
    {1, 2, 0x60, 0x88, 0x40, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_statusChara[] = {
    {1, 2, 0x14, 0x80, 0x20, 0x18},
    {1, 2, 0x3c, 0x80, 0x20, 0x18},
    {1, 2, 0x64, 0x80, 0x20, 0x18},
    {1, 2, 0x8c, 0x80, 0x20, 0x18},
    {1, 2, 0xb4, 0x80, 0x20, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_rootIcon[] __attribute__((aligned(4))) = {
    {1, 2, 0x40, 0x60, 0x48, 0x20},
    {1, 2, 0x88, 0x60, 0x48, 0x20},
    {1, 2, 0x40, 0x80, 0x48, 0x20},
    {1, 2, 0x88, 0x80, 0x48, 0x20},
    {1, 2, 0x40, 0xa0, 0x48, 0x20},
    {1, 2, 0x88, 0xa0, 0x48, 0x20},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_itemCommandAll[] __attribute__((aligned(4))) = {
    {1, 2, 0x10, 0x70, 0x40, 0x10},
    {1, 2, 0x60, 0x70, 0x40, 0x10},
    {1, 2, 0xb0, 0x70, 0x40, 0x10},
    {1, 2, 0x10, 0x88, 0x40, 0x10},
    {1, 2, 0x60, 0x88, 0x40, 0x10},
    {1, 2, 0xb0, 0x88, 0x40, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_tactics[] __attribute__((aligned(4))) = {
    {1, 2, 0x1c, 0x8, 0x38, 0x18},
    {1, 2, 0x5c, 0x8, 0x38, 0x18},
    {1, 2, 0x9c, 0x8, 0x38, 0x18},
    {1, 2, 0x1c, 0x28, 0x38, 0x18},
    {1, 2, 0x5c, 0x28, 0x38, 0x18},
    {1, 2, 0x9c, 0x28, 0x38, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_selectMagic[] __attribute__((aligned(4))) = {
    {1, 2, 0x14, 0xc, 0x60, 0x10},
    {1, 2, 0x8c, 0xc, 0x60, 0x10},
    {1, 2, 0x14, 0x24, 0x60, 0x10},
    {1, 2, 0x8c, 0x24, 0x60, 0x10},
    {1, 2, 0x14, 0x3c, 0x60, 0x10},
    {1, 2, 0x8c, 0x3c, 0x60, 0x10},
    {1, 2, 0x14, 0x54, 0x60, 0x10},
    {1, 2, 0x8c, 0x54, 0x60, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_operation[] __attribute__((aligned(4))) = {
    {1, 2, 0x20, 0x3c, 0x56, 0x10},
    {1, 2, 0x80, 0x3c, 0x56, 0x10},
    {1, 2, 0x20, 0x54, 0x56, 0x10},
    {1, 2, 0x80, 0x54, 0x56, 0x10},
    {1, 2, 0x20, 0x6c, 0x56, 0x10},
    {1, 2, 0x80, 0x6c, 0x56, 0x10},
    {1, 2, 0x20, 0x84, 0x56, 0x10},
    {1, 2, 0x80, 0x84, 0x56, 0x10},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_icon32Grid[] __attribute__((aligned(4))) = {
    {1, 2, 0x14, 0x74, 0x20, 0x18},
    {1, 2, 0x3c, 0x74, 0x20, 0x18},
    {1, 2, 0x64, 0x74, 0x20, 0x18},
    {1, 2, 0x8c, 0x74, 0x20, 0x18},
    {1, 2, 0xb4, 0x74, 0x20, 0x18},
    {1, 2, 0x14, 0x9c, 0x20, 0x18},
    {1, 2, 0x3c, 0x9c, 0x20, 0x18},
    {1, 2, 0x64, 0x9c, 0x20, 0x18},
    {1, 2, 0x8c, 0x9c, 0x20, 0x18},
    {1, 2, 0xb4, 0x9c, 0x20, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

static MENUITEM_DATA s_selectChara[] __attribute__((aligned(4))) = {
    {1, 2, 0x14, 0x58, 0x20, 0x18},
    {1, 2, 0x3c, 0x58, 0x20, 0x18},
    {1, 2, 0x64, 0x58, 0x20, 0x18},
    {1, 2, 0x8c, 0x58, 0x20, 0x18},
    {1, 2, 0xb4, 0x58, 0x20, 0x18},
    {1, 2, 0x14, 0x80, 0x20, 0x18},
    {1, 2, 0x3c, 0x80, 0x20, 0x18},
    {1, 2, 0x64, 0x80, 0x20, 0x18},
    {1, 2, 0x8c, 0x80, 0x20, 0x18},
    {1, 2, 0xb4, 0x80, 0x20, 0x18},
    {-1, -1, 0, 0, 0, 0},
};

void townMenuOperation(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_operation, 2, 4, max);
    menuItem->active_ = active;
}

void townMenuIcon32Grid(menu::MenuItem* menuItem, int active, int max)
{
    menuItem->setMenuItem(s_icon32Grid, 5, 2, max);
    menuItem->active_ = active;
}

void townMenuBgmVolume(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_bgmVolume, 5, 1, 5);
    menuItem->active_ = active;
}

void townMenuEffectVolume(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_effectVolume, 5, 1, 5);
    menuItem->active_ = active;
}

void townMenuBattleSpeed(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_battleSpeed, 5, 1, 5);
    menuItem->active_ = active;
}

void townMenuRoot(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_rootIcon, 2, 3, 6);
    menuItem->active_ = active;
}

void townMenuItemCommand(menu::MenuItem* menuItem, int commandFlag, int active)
{
    int count = 0;
    MENUITEM_DATA* data = 0;
    switch (commandFlag) {
        case 0:
            count = 4;
            data = s_itemCommandNone;
            break;
        case 1:
            count = 5;
            data = s_itemCommandOnlyEquip;
            break;
        case 2:
            count = 5;
            data = s_itemCommandOnlyShow;
            break;
        case 3:
            data = s_itemCommandAll;
            count = 6;
            break;
    }
    menuItem->setMenuItem(data, 3, 2, count);
    menuItem->active_ = active;
}

void townMenuItemSelectChara(menu::MenuItem* menuItem, int max, int active)
{
    menuItem->setMenuItem(s_selectChara, 5, 2, max);
    menuItem->active_ = active;
}

void townMenuItemSelectHalfChara(menu::MenuItem* menuItem, int max, int active)
{
    menuItem->setMenuItem(s_selectHalfChara, 5, 1, max);
    menuItem->active_ = active;
}

void townMenuTacticsSelectTC(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_tactics, 3, 2, 6);
    menuItem->active_ = active;
}

void townMenuPageTargetChara(menu::MenuItem* menuItem, int max, int active)
{
    menuItem->setMenuItem(s_pageTargetChara, 2, 2, max);
    menuItem->active_ = active;
}

void townMenuTacticsBoxUp(menu::MenuItem* menuItem, int active)
{
    menuItem->setMenuItem(s_tacticsBoxUp, 2, 1, 2);
    menuItem->active_ = active;
}

void townMenuRemoveEquip(menu::MenuItem* menuItem)
{
    menuItem->setMenuItem(s_removeEquip, 1, 1, 1);
}

void townMenuSelectMagic(menu::MenuItem* menuItem, int max, int active)
{
    menuItem->setMenuItem(s_selectMagic, 2, 4, max);
    menuItem->active_ = active;
}

void townMenuStatusChara(menu::MenuItem* menuItem, int max, int active)
{
    menuItem->setMenuItem(s_statusChara, 5, 1, max);
    menuItem->active_ = active;
}
