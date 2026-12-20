#include "main/menu/MenuTemplate.hpp"
#include "main/menu/MenuPartsDraw.hpp"

#pragma thumb on

int g_menuPartsColor[6] = {1, 7, 9, 2, 4, 5};

void drawMenuPartsColorIndex(MenuParts* parts, int* param, int colorIndex)
{
    drawMenuPartsColored(parts, param, g_menuPartsColor[colorIndex]);
}

void drawMenuPartsIndexAt(MenuParts* parts, int* param, int x, int y, int colorIndex)
{
    drawMenuParts(parts, param, x, y, g_menuPartsColor[colorIndex]);
}

void drawMenuPartsDefault(MenuParts* parts, int* param)
{
    drawMenuPartsPlain(parts, param);
}

void drawMenuPartsAtDefault(MenuParts* parts, int* param, int x, int y)
{
    drawMenuPartsAt(parts, param, x, y);
}

void resetMenuDrawOffset()
{
    setMenuDrawOffset(0, 0);
}

void setupItemIcon32Layout2x3(menu::MenuItem* menuitem, int itemMaxCount, int active)
{
    static MENUITEM_DATA menu[] = {
        {1, 2, 0x14, 0x0c, 0x68, 0x18},
        {1, 2, 0x8c, 0x0c, 0x68, 0x18},
        {1, 2, 0x14, 0x2c, 0x68, 0x18},
        {1, 2, 0x8c, 0x2c, 0x68, 0x18},
        {1, 2, 0x14, 0x4c, 0x68, 0x18},
        {1, 2, 0x8c, 0x4c, 0x68, 0x18},
        {0xff, 0xff, 0x00, 0x00, 0x00, 0x00},
    };
    menuitem->setMenuItem(menu, 2, 3, itemMaxCount);
    menuitem->active_ = active;
}
