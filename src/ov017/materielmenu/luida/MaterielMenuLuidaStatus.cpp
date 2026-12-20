#include "ov017/materielmenu/luida/MaterielMenuLuidaStatus.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuLuidaStatus::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    status::g_MenuStatusWork.ruidaMode_ = 1;
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    MaterielMenuPlayerControl::getSingleton()->initialize();
    mode_ = PAGE_STATUS;
    setEnableSE();
}

void MaterielMenuLuidaStatus::menuExecute()
{
    int active = menuItem_.active_;
    MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, active, navigator_.getCountInPage(), -8);
}

void MaterielMenuLuidaStatus::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int pageMax = navigator_.getPageMaxCount() - 1;
        drawMemberStatusFrame(navigator_.getPageNo(), pageMax);
        switch (mode_) {
            case PAGE_STATUS:
                drawMemberStatusPage();
                break;
            case PAGE_JOB:
                drawMemberJobPage();
                break;
            case PAGE_SPELL:
                drawMemberSpellPage(1);
                break;
            case PAGE_SKILL:
                drawMemberSpellPage(0);
                break;
        }
        menuItem_.drawActive();
    }
}

void MaterielMenuLuidaStatus::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == PAGE_STATUS) {
                returnRoot();
                return;
            }
            mode_ = PAGE_STATUS;
            return;
        }
    } else {
        int prevChara = navigator_.getIndex(menuItem_.active_);
        navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        int chara = navigator_.getIndex(menuItem_.active_);
        MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = (unsigned char)chara;
        control->activeCharaPage_ = navigator_.getPageNo();
        int page = control->activeItemPage_;
        int spellCount = MenuStatusInfo::getPlayerActionCount(chara, MenuStatusInfo::USE_TOWN);
        int skillCount = MenuStatusInfo::getPlayerActionCount(chara, MenuStatusInfo::USE_BATTLE);
        if (result == 3) {
            if (mode_ == PAGE_SPELL || mode_ == PAGE_SKILL) {
                page--;
                if (page >= 0) {
                    control->activeItemPage_ = (signed char)page;
                    setEnableSE();
                    redraw_ = 1;
                    return;
                }
            }
            control->activeItemPage_ = 0;
            mode_--;
            if (mode_ == PAGE_SPELL && spellCount == 0) {
                mode_--;
            }
            if (mode_ == PAGE_JOB && status::g_Story.isDamaVisited() == false && status::g_Story.isJobOpened() == false) {
                mode_--;
            }
            if (mode_ < 0) {
                returnRoot();
            }
        }
        if (result == 2) {
            int mode = mode_;
            if (mode == PAGE_SPELL && page < (spellCount - 1) / 24) {
                control->activeItemPage_ = (signed char)page + 1;
                redraw_ = 1;
                setEnableSE();
                return;
            }
            if (mode == PAGE_SKILL && page < (skillCount - 1) / 24) {
                control->activeItemPage_ = (signed char)page + 1;
                redraw_ = 1;
                setEnableSE();
                return;
            }
            mode_++;
            if (mode_ == PAGE_JOB && status::g_Story.isDamaVisited() == false && status::g_Story.isJobOpened() == false) {
                mode_++;
            }
            if (mode_ == PAGE_SPELL) {
                if (spellCount == 0) {
                    mode_++;
                } else {
                    control->activeItemPage_ = 0;
                }
            }
            if (mode_ == PAGE_SKILL) {
                if (skillCount == 0) {
                    mode_++;
                } else {
                    control->activeItemPage_ = 0;
                }
            }
            if (mode_ > PAGE_SKILL) {
                mode_ = PAGE_STATUS;
            }
        }
        if (result == 8 || result == 9) {
            if (mode_ == PAGE_SKILL) {
                spellCount = skillCount;
            }
            if (result == 8) {
                if (page > 0) {
                    page--;
                } else if (page <= 0) {
                    page = (spellCount - 1) / 24;
                }
            } else {
                int max = (spellCount - 1) / 24;
                if (page < max) {
                    page++;
                } else if (page >= max) {
                    page = 0;
                }
            }
            control->activeItemPage_ = (signed char)page;
        }
        if (prevChara != control->activeChara_) {
            mode_ = PAGE_STATUS;
        }
        setEnableSE();
        redraw_ = 1;
    }
}

void MaterielMenuLuidaStatus::setEnableSE()
{
    int flag = 0;
    if (MenuStatusInfo::isPlayerActionEnable(MaterielMenuPlayerControl::getSingleton()->activeChara_) == true) {
        flag = 1;
    }
    if (status::g_Story.isDamaVisited() == true || status::g_Story.isJobOpened() == true) {
        flag = 1;
    }
    menuItem_.enableSE_ = flag;
}

void MaterielMenuLuidaStatus::returnRoot()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    close();
    gMaterielMenuLuidaRoot.active_ = 2;
    gMaterielMenuLuidaRoot.open();
}

}
