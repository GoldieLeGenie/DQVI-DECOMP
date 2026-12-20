#include "ov019/townmenu/town_magic/TownMenu_MAGIC_ROOT.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_CHARSELECT.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_MOVE.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_CASTERSELECT.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/ShopPictureDraw.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseAction.hpp"
#include "main/util/PartUtility.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

void TownMenu_MAGIC_ROOT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->activeMagic_;
    navigator_.setupBase();
    magicID_ = 0;
    isUse_ = 0;
}

void TownMenu_MAGIC_ROOT::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int count = MenuStatusInfo::getPlayerActionCount(playerControl->activeChara_, MenuStatusInfo::USE_TOWN);
    townMenuSelectMagic(&menuItem_, dss::clamp<int>(count - playerControl->activeMagicPage_ * 8, 0, 8), menuItem_.active_);
}

void TownMenu_MAGIC_ROOT::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawMagicSpellSelectScreen(open);
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_MAGIC_ROOT::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (isUse_ == 1) {
        if (action::NormalActionFlowManager::getSingleton()->execute() == 1) {
            if (action::NormalMessage::messageExec_ == 1) {
                action::NormalMessage::messageExec_ = 0;
                redraw_ = 1;
            }
            return;
        }
        action::NormalMessage::setOpenMenuOnce(false);
        isUse_ = 0;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (resultMagic() == true) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            }
        }
        return;
    }
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    navigator_.setup(2, 4, MenuStatusInfo::getPlayerActionCount(activeChara, MenuStatusInfo::USE_TOWN));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        playerControl->activeMagic_ = 0;
        close();
        gTownMenu_MAGIC_CASTERSELECT.open();
        return;
    }
    int index = navigator_.getIndex(menuItem_.active_);
    magicID_ = MenuStatusInfo::getPlayerActionID(activeChara, index, MenuStatusInfo::USE_TOWN);
    playerControl->activeMagic_ = index;
    playerControl->activeMagicPage_ = navigator_.getPageNo();
    if (result == 2) {
        useMagic();
    }
    redraw_ = 1;
}

void TownMenu_MAGIC_ROOT::useMagic()
{
    if (magicID_ == 0xb3) {
        useMoveMagic();
        return;
    }
    if (status::g_MenuStatusWork.menuEventMagic_ == magicID_) {
        status::g_MenuStatusWork.menuEventFlag_ = 1;
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        return;
    }
    if (status::UseAction::getUseType(magicID_) == status::UseAction::Friend) {
        if (status::UseAction::getUseArea(magicID_) == status::UseAction::One) {
            close();
            gTownMenu_MAGIC_CHARSELECT.open();
            return;
        }
        useMagicNoTarget();
        return;
    }
    useMagicNoTarget();
}

void TownMenu_MAGIC_ROOT::useMoveMagic()
{
    if (menu::MenuDataCommon::getRuraCount() == 0) {
        gTownMenu_MESSAGE.openMessageForMENU();
        gTownMenu_MESSAGE.addMessage(0xc4229);
    } else {
        close();
        gTownMenu_MAGIC_MOVE.open();
    }
}

void TownMenu_MAGIC_ROOT::useMagicNoTarget()
{
    int actor = TownMenuPlayerControl::getSingleton()->activeChara_;
    int target = actor;
    if ((unsigned short)(short)(magicID_ - 0xae) <= 1) {
        target = -1;
    }
    status::g_MenuStatusWork.actorIndex_ = MenuStatusInfo::getPlayerIndex(actor);
    if (magicID_ == 0xb4 && status::g_StageAttribute.isRulaDisable() == true && status::g_MenuStatusWork.luraMessage_[0] != 0) {
        for (int i = 0; i < 3; i++) {
            cmn::g_talkSound.setOrderMessage(status::g_MenuStatusWork.luraVoice_[i]);
        }
        cmn::g_talkSound.setMessageSound(3, -1);
        gTownMenu_MESSAGE.openMessageForTALK();
        cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
        talk.resetPreMessage();
        for (int i = 0; i < 3; i++) {
            int message = status::g_MenuStatusWork.luraMessage_[i];
            if (message != 0) {
                gTownMenu_MESSAGE.addMessage(message);
                talk.setPreMessageNo(message);
            }
        }
        return;
    }
    int actionIndex = MenuStatusInfo::getPlayerActionIndex(actor, magicID_, MenuStatusInfo::USE_TOWN);
    MenuStatusInfo::useMagic(useActionParam_, actor, target, actionIndex, magicID_);
    isUse_ = 1;
}

bool TownMenu_MAGIC_ROOT::resultMagic()
{
    if (useActionParam_.unknown658_ == 1) {
        switch (magicID_) {
            case 0xb4:
                cmn::g_cmnPartyInfo.menuAction_ = 4;
                cmn::PartyTalk::getSingleton().resetPreMessage();
                cmn::GameManager::getSingleton().playerManager_->setLock(true);
                break;
            case 0xb9:
                if (utl::PartUtility::isTownPart() == true) {
                    twn::TownFurnitureManager::getSingleton()->searchFloorItem();
                }
                break;
            case 0xb6:
                status::StageAttribute::toramana_ = 1;
                break;
            case 0xbd:
                if (status::g_StageAttribute.isOogoe() == true) {
                    switch (status::g_MenuStatusWork.contestAndOogoeShop_[1]) {
                        case 1:
                            status::g_MenuStatusWork.bookingFlag_ = 0xd;
                            break;
                        case 6:
                            status::g_MenuStatusWork.bookingFlag_ = 0xe;
                            break;
                        case 2:
                            status::g_MenuStatusWork.bookingFlag_ = 0xf;
                            break;
                        case 3:
                            status::g_MenuStatusWork.bookingFlag_ = 0x10;
                            break;
                        case 4:
                            status::g_MenuStatusWork.bookingFlag_ = 0x11;
                            break;
                        case 5:
                            status::g_MenuStatusWork.bookingFlag_ = 0x12;
                            break;
                    }
                    if (utl::PartUtility::isTownPart() == true) {
                        int picture = cmn::ShopPictureDraw::DRAW_PICTURE_SHOP;
                        if (status::g_MenuStatusWork.bookingFlag_ == 0xd) {
                            picture = cmn::ShopPictureDraw::DRAW_PICTURE_INN;
                        } else if (status::g_MenuStatusWork.bookingFlag_ == 0xe) {
                            picture = cmn::ShopPictureDraw::DRAW_PICTURE_CHURCH;
                        }
                        cmn::ShopPictureDraw::getSingleton().setup((cmn::ShopPictureDraw::DRAW_PICTURE)picture);
                    } else if (utl::PartUtility::isFieldPart() == true) {
                        fld::FieldSystem::getSingleton()->getImageMap().openShopMap();
                    }
                }
                break;
            case 0xbf:
                status::g_MenuStatusWork.kuchibueEncount_ = 1;
                break;
        }
    }
    if (magicID_ >= 0xb3 && magicID_ <= 0xc0) {
        return true;
    }
    return false;
}
