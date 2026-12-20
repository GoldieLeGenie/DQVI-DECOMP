#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"

using menu::MenuStatusInfo;

// party status bar shown above the battle menus
THUMB void BattleMenu_STATUSBAR::menuSetup()
{
}

THUMB void BattleMenu_STATUSBAR::menuExecute()
{
}

THUMB void BattleMenu_STATUSBAR::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    drawPartyHpPercents();
}

THUMB void BattleMenu_STATUSBAR::menuUpdate()
{
}
