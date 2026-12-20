#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamDelete.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuTagModeDreamDelete::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    dreamCount_ = status::g_DreamStatus.getDreamCount();
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(6, 2, dreamCount_);
    mode_ = 0;
    open_ = 1;
    MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
}

void MaterielMenuTagModeDreamDelete::menuExecute()
{
    int active = menuItem_.active_;
    gMaterielMenuTagModeDreamActor.actorSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuTagModeDreamDelete::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && open_ == 0) {
        int page = navigator_.getPageNo();
        drawReceivedDreamList(page, navigator_.getPageMaxCount());
        drawReceivedDreamDetail();
        menuItem_.drawActive();
    }
}

void MaterielMenuTagModeDreamDelete::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (open_ == 1) {
                redraw_ = 1;
                open_ = 0;
                return;
            }
            navigator_.setup(6, 2, dreamCount_);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            int index = navigator_.getIndex(menuItem_.active_);
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
            if (result == 2) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                status::DreamBase* dream = &status::g_DreamStatus.dream_[index];
                TextAPI::setUserString(0, dream->author_);
                TextAPI::setMACRO0(0x1f, 0xd0000000, 0);
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x20));
                gTownMenu_MESSAGE.setYesNo(1);
            }
            if (result == 3) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.close();
                close();
                gMaterielMenuTagModeRoot.open();
            }
            redraw_ = 1;
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            selectNo();
            return;
        }
    } else if (open_ == 1) {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x2f));
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
}

void MaterielMenuTagModeDreamDelete::selectYes()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
            status::g_DreamStatus.deleteOthersDream(navigator_.getIndex(menuItem_.active_));
            dreamCount_ = status::g_DreamStatus.getDreamCount();
            TextAPI::setMACRO0(0x1f, 0xd0000000, 0);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x21));
            if (dreamCount_ > 0) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x22));
                gTownMenu_MESSAGE.setYesNo();
                mode_ = 1;
                return;
            }
            mode_ = 2;
            break;
        case 1: {
            int active = menuItem_.active_;
            int index = navigator_.getIndex(active);
            if (index >= status::g_DreamStatus.getDreamCount()) {
                if (--active < 0) {
                    active = 0;
                    navigator_.setPageNo(navigator_.getPageNo() - 1);
                }
                menuItem_.active_ = active;
                int chara = navigator_.getIndex(active);
                MaterielMenuPlayerControl::getSingleton()->activeChara_ = chara;
                navigator_.setup(6, 2, dreamCount_);
            }
            open_ = 1;
            mode_ = 0;
            break;
        }
        case 2:
            close();
            gMaterielMenuTagModeRoot.open();
            break;
    }
}

void MaterielMenuTagModeDreamDelete::selectNo()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x23));
            mode_ = 2;
            break;
        case 1:
            close();
            gMaterielMenuTagModeRoot.open();
            break;
        case 2:
            break;
    }
}

}
