#include "ov006/materielmenu/MaterielMenu_PICTUREBOOK_DETAIL.hpp"
#include "ov006/book/BookMonsterDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"

#pragma thumb on

static MENUITEM_DATA s_menu[2] = {
    {1, 2, 10, 0x2a, 0x80, 0x80},
    {-1, -1, 0, 0, 0, 0},
};

void MaterielMenu_PICTUREBOOK_DETAIL::menuSetup()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.enableSE_ = 0;
    activeMonster_ = status::g_MenuStatusWork.bookItem_ + (status::g_MenuStatusWork.bookPage_ << 4);
    monsterIndex_ = status::g_BattleResult.getMonsterIndex(activeMonster_);
    navigator_.setupBase();
    navigator_.setup(1, 1, 0xc5);
    navigator_.setPageNo(activeMonster_);
}

void MaterielMenu_PICTUREBOOK_DETAIL::menuExecute()
{
    setMenuItem();
}

void MaterielMenu_PICTUREBOOK_DETAIL::menuDraw()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    drawMonsterBookDetailScreen(activeMonster_);
    menuItem_.drawActive();
}

void MaterielMenu_PICTUREBOOK_DETAIL::menuUpdate()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    navigator_.setup(1, 1, 0xc5);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        status::g_MenuStatusWork.bookItem_ = activeMonster_ % 16;
        status::g_MenuStatusWork.bookPage_ = activeMonster_ / 16;
        close();
        isOpen_ = 0;
        window::gMenuStateControl.setupMaterielMenu(0x18);
        window::gMenuStateControl.setup();
    }
    if (result == 7) {
        activeMonster_ = navigator_.getIndex(0);
        checkPage(true);
        book::BookMonsterDraw::getSingleton().setup(monsterIndex_);
    }
    if (result == 6) {
        activeMonster_ = navigator_.getIndex(0);
        checkPage(false);
        book::BookMonsterDraw::getSingleton().setup(monsterIndex_);
    }
    redraw_ = 1;
}

void MaterielMenu_PICTUREBOOK_DETAIL::checkPage(bool next)
{
    while (!status::g_BattleResult.isMonsterEncount(activeMonster_)) {
        if (next) {
            activeMonster_++;
            if (activeMonster_ > 0xc5) {
                activeMonster_ = 0;
            }
        } else {
            activeMonster_--;
            if (activeMonster_ < 0) {
                activeMonster_ = 0xc5;
            }
        }
    }
    navigator_.setPageNo(activeMonster_);
    monsterIndex_ = status::g_BattleResult.getMonsterIndex(activeMonster_);
}

void MaterielMenu_PICTUREBOOK_DETAIL::setMenuItem()
{
    menuItem_.setMenuItem(s_menu, 1, 1, 1);
    menuItem_.active_ = 0;
}
