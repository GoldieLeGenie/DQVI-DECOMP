#pragma ipa file
#include "ov006/materielmenu/MaterielMenu_PICTUREBOOK_ROOT.hpp"
#include "ov006/materielmenu/MaterielMenu_PICTUREBOOK_DETAIL.hpp"
#include "ov006/book/BookMonsterDraw.hpp"
#include "ov006/book/BookSystem.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"

#pragma thumb on

void MaterielMenu_PICTUREBOOK_ROOT::menuSetup()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    m_activeMonster = status::g_MenuStatusWork.bookItem_;
    m_nowPage = status::g_MenuStatusWork.bookPage_;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = m_activeMonster;
    navigator_.setupBase();
    navigator_.setup(2, 8, 0xc5);
    gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_ = 0;
    if (m_activeMonster == 0 && m_nowPage == 0) {
        for (unsigned int i = 0; i < 0xc5; i++) {
            if (status::g_BattleResult.isMonsterEncount(i) == true) {
                m_nowPage = i >> 4;
                m_activeMonster = i & 0xf;
                menuItem_.active_ = m_activeMonster;
                break;
            }
        }
    }
    onePage_ = 1;
    char page = m_nowPage;
    m_nowPage = 0;
    for (int i = 0; i < 13; i++) {
        if (i != page && checkPage() == true) {
            onePage_ = 0;
            break;
        }
        m_nowPage++;
    }
    m_nowPage = page;
    navigator_.setPageNo(m_nowPage);
    status::g_MenuStatusWork.bookItem_ = m_activeMonster;
    status::g_MenuStatusWork.bookPage_ = m_nowPage;
}

void MaterielMenu_PICTUREBOOK_ROOT::menuExecute()
{
    setMenuItem();
}

void MaterielMenu_PICTUREBOOK_ROOT::menuDraw()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    drawMonsterBookScreen(onePage_);
    menuItem_.drawActive();
}

void MaterielMenu_PICTUREBOOK_ROOT::menuUpdate()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    int active = menuItem_.active_;
    navigator_.setup(2, 8, 0xc5);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        m_activeMonster = menuItem_.active_;
        status::g_MenuStatusWork.bookItem_ = m_activeMonster;
        if (m_nowPage != navigator_.getPageNo()) {
            m_nowPage = navigator_.getPageNo();
            status::g_MenuStatusWork.bookPage_ = m_nowPage;
        }
        if (result == 2) {
            int index = navigator_.getIndex(m_activeMonster);
            if (status::g_BattleResult.isMonsterEncount(index) == true) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_PICTUREBOOK_ROOT);
                book::BookSystem::getSingleton()->openMenu_ = 1;
                int monster = status::g_BattleResult.getMonsterIndex(index);
                book::BookMonsterDraw::getSingleton().setup(monster);
            }
        }
        if (result == 3) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_PICTUREBOOK_ROOT);
            cmn::g_BasicMapLink.setMonstarBookLink();
            g_StageTemporary.returnBookFlag_ = 1;
        }
        if (result == 7) {
            changePage(true, active);
        }
        if (result == 6) {
            changePage(false, active);
        }
        redraw_ = 1;
    }
}

void MaterielMenu_PICTUREBOOK_ROOT::changePage(bool next, int active)
{
    while (!checkPage()) {
        if (next == true) {
            m_activeMonster = navigator_.pageNext(m_activeMonster);
        } else {
            m_activeMonster = navigator_.pageBack(m_activeMonster);
        }
        m_nowPage = navigator_.getPageNo();
    }
    if (m_nowPage != 12) {
        if (next == true) {
            if (active % 2 == 0) {
                m_activeMonster = active + 1;
            } else {
                m_activeMonster = active - 1;
            }
        } else {
            m_activeMonster = active + 1;
        }
    }
    status::g_MenuStatusWork.bookItem_ = m_activeMonster;
    status::g_MenuStatusWork.bookPage_ = m_nowPage;
    menuItem_.active_ = m_activeMonster;
}

bool MaterielMenu_PICTUREBOOK_ROOT::checkPage()
{
    for (int i = 0; i < 16; i++) {
        if (status::g_BattleResult.isMonsterEncount(i + (m_nowPage << 4)) == true) {
            return true;
        }
    }
    return false;
}


void MaterielMenu_PICTUREBOOK_ROOT::setMenuItem()
{
    static MENUITEM_DATA s_menu[17] = {
        {1, 2, 0x18, 0x1d, 0x50, 0xc},
        {1, 2, 0x88, 0x1d, 0x50, 0xc},
        {1, 2, 0x18, 0x2d, 0x50, 0xc},
        {1, 2, 0x88, 0x2d, 0x50, 0xc},
        {1, 2, 0x18, 0x3d, 0x50, 0xc},
        {1, 2, 0x88, 0x3d, 0x50, 0xc},
        {1, 2, 0x18, 0x4d, 0x50, 0xc},
        {1, 2, 0x88, 0x4d, 0x50, 0xc},
        {1, 2, 0x18, 0x5d, 0x50, 0xc},
        {1, 2, 0x88, 0x5d, 0x50, 0xc},
        {1, 2, 0x18, 0x6d, 0x50, 0xc},
        {1, 2, 0x88, 0x6d, 0x50, 0xc},
        {1, 2, 0x18, 0x7d, 0x50, 0xc},
        {1, 2, 0x88, 0x7d, 0x50, 0xc},
        {1, 2, 0x18, 0x8d, 0x50, 0xc},
        {1, 2, 0x88, 0x8d, 0x50, 0xc},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(s_menu, 2, 8, dss::clamp<int>(0xc5 - m_nowPage * 16, 1, 16));
}
