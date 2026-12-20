#include "ov019/townmenu/town_item/TownMenuItemSelectCommand.hpp"
#include "ov019/townmenu/town_item/TownMenuItemMove.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectCommandUse.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectTargetChara.hpp"
#include "ov019/townmenu/town_item/TownMenu_ITEM_USE.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"
#include "main/util/PartUtility.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline short TownMenuPlayerControl::getActiveItem()
{
    return activeItem_;
}

inline char TownMenuPlayerControl::getActiveItemPage()
{
    return activeItemPage_;
}

inline short TownMenuPlayerControl::getTargetChara()
{
    return targetChara_;
}

void TownMenuItemSelectCommand::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = playerControl->getActiveCommand();
    activeChara_ = 0;
    if (playerControl->activeFukuro_ == 1) {
        itemID_ = MenuStatusInfo::getFukuroItemID(playerControl->activeItem_, playerControl->activeItemPage_);
    } else {
        activeChara_ = playerControl->activeChara_;
        itemID_ = MenuStatusInfo::getPlayerItemID(activeChara_, playerControl->getActiveItemIndexToAll());
    }
    navigator_.setupBase();
    throwType_ = 3;
    curseSound_ = 0;
    cmn::g_cmnSoundManager.initialize();
}

void TownMenuItemSelectCommand::menuExecute()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (playerControl->activeFukuro_ == 1) {
        commandFlag_ = MenuStatusInfo::getFukuroItemCommandFlag();
    } else {
        commandFlag_ = MenuStatusInfo::getPlayerItemCommandFlag(activeChara_, playerControl->getActiveItemIndexToAll());
    }
    townMenuItemCommand(&menuItem_, commandFlag_, menuItem_.active_);
}

void TownMenuItemSelectCommand::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    if (!open) {
        open = curseSound_;
    }
    drawItemCommandScreen(open);
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenuItemSelectCommand::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (curseSound_ == 1) {
        if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
            cmn::g_cmnSoundManager.execSound();
            return;
        }
        gTownMenu_MESSAGE.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        if (MenuStatusInfo::isPlayerCondition(activeChara_, MenuStatusInfo::CONDITION_DEATH) == true) {
            gTownMenu_MESSAGE.addMessage(0xc40f3);
        } else {
            gTownMenu_MESSAGE.addMessage(0xc40f1);
        }
        TownMenuPlayerControl::getSingleton()->setActiveCommand(0);
        menuItem_.active_ = 0;
        curseSound_ = 0;
        return;
    }
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            switch (throwType_) {
                case 0:
                    if (playerControl->activeFukuro_ == 1) {
                        int activeItem = playerControl->getActiveItem();
                        int page = playerControl->getActiveItemPage();
                        MenuStatusInfo::throwFukuroItem(activeItem, page);
                        playerControl->setFukuroActiveItemByChangeMax();
                        if (MenuStatusInfo::getFukuroItemCount() == 0) {
                            close();
                            gTownMenuItemCharaSelect.open();
                        }
                    } else {
                        MenuStatusInfo::throwPlayerItem(activeChara_, playerControl->getActiveItemIndexToAll());
                        playerControl->setPlayerActiveItemByChangeMax();
                        if (MenuStatusInfo::getPlayerItemCount(activeChara_) == 0) {
                            close();
                            gTownMenuItemCharaSelect.open();
                        }
                    }
                    gTownMenu_MESSAGE.openMessageForMENU();
                    TextAPI::setMACRO0(10, 0x40000000, itemID_);
                    gTownMenu_MESSAGE.addMessage(0xc4104);
                    playerControl->setActiveCommand(0);
                    throwType_ = 3;
                    break;
                case 1:
                    gTownMenu_MESSAGE.openMessageForMENU();
                    TextAPI::setMACRO0(10, 0x40000000, itemID_);
                    gTownMenu_MESSAGE.addMessage(0xc4106);
                    gTownMenu_MESSAGE.setYesNo();
                    throwType_ = 0;
                    break;
                case 2:
                    gTownMenu_MESSAGE.close();
                    throwType_ = 3;
                    break;
                default:
                    closeMenuCheck();
                    break;
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            throwType_ = 3;
        }
        return;
    }
    navigator_.setup(3, 2, getCommandCount());
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        playerControl->setActiveCommand(menuItem_.active_);
        if (result == 3) {
            close();
            gTownMenuItemSelectChara.open();
        }
        if (result == 2) {
            unsigned char activeCommand = playerControl->activeCommand_;
            if (activeCommand != playerControl->prevCommand_) {
                playerControl->targetChara_ = 0;
                playerControl->targetCharaPage_ = 0;
            }
            playerControl->prevCommand_ = activeCommand;
            switch (activeCommand) {
                case 0:
                    judgeUseItem();
                    break;
                case 1:
                    close();
                    gTownMenuItemSelectTargetChara.open();
                    break;
                case 2:
                    judgeThrowItem();
                    break;
                case 3:
                    judgeEquipItem();
                    break;
                case 4:
                    setItemShowAction();
                    break;
                case 5:
                    close();
                    gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                    break;
            }
            return;
        }
        redraw_ = 1;
    }
}

void TownMenuItemSelectCommand::judgeUseItem()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (playerControl->getTargetChara() >= MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        playerControl->targetChara_ = 0;
    }
    int fukuro = playerControl->activeFukuro_;
    if (fukuro == 0 && MenuStatusInfo::isPlayerCondition(activeChara_, MenuStatusInfo::CONDITION_DEATH) == true) {
        gTownMenu_MESSAGE.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        gTownMenu_MESSAGE.addMessage(0xc4128);
        return;
    }
    if (status::UseItem::getUseArea(itemID_) == status::UseItem::One && status::UseItem::getUseType(itemID_) != status::UseItem::Myself) {
        close();
        gTownMenu_ITEM_USE.open();
        return;
    }
    if (itemID_ == 0xca && fukuro == 1) {
        close();
        gTownMenu_ITEM_USE.open();
        return;
    }
    if (itemID_ == 0xe5) {
        close();
        if (utl::PartUtility::isFieldPart() == true && status::g_BattleResult.getMonsterEncountCount() > 0) {
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            cmn::g_cmnPartyInfo.prevLocation_ = 1;
            g_Global.partChangeFlag_ = 0;
            g_Global.startBook();
        } else {
            gTownMenuItemSelectCommandUse.open();
        }
        return;
    }
    if (itemID_ == 0xd4 || itemID_ == 0xac) {
        if (menu::MenuDataCommon::getRuraCount() == 0) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc4229);
            return;
        }
        close();
        gTownMenuItemMove.open();
        return;
    }
    close();
    gTownMenuItemSelectCommandUse.open();
}

void TownMenuItemSelectCommand::judgeEquipItem()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeItem = playerControl->getActiveItemIndexToAll();
    MenuStatusInfo::setEquipItem(activeChara_, activeItem, status::UseItem::getEquipItemType(itemID_));
    if (status::UseItem::isCurse(itemID_) == true) {
        curseSound_ = 1;
        cmn::g_cmnSoundManager.setPlaySound(0xb);
        return;
    }
    gTownMenu_MESSAGE.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    if (MenuStatusInfo::isPlayerCondition(activeChara_, MenuStatusInfo::CONDITION_DEATH) == true) {
        gTownMenu_MESSAGE.addMessage(0xc40f3);
    } else {
        gTownMenu_MESSAGE.addMessage(0xc40f1);
    }
    playerControl->setActiveCommand(0);
    menuItem_.active_ = 0;
}

void TownMenuItemSelectCommand::setItemShowAction()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (status::UseItem::getJudgeMessageCount(itemID_) == 0) {
        return;
    }
    int itemValue = status::UseItem::getSellPrice(itemID_);
    int equipMemberCount = 0;
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int place = 0xf52fc;
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    TextAPI::setMACRO0(0x4b, 0xf0000000, itemValue);
    if (status::UseItem::getEquipItemType(itemID_) <= 4) {
        gTextHook.resetEQUIPABLE_PC();
        for (int i = 0; i < partyCount; i++) {
            if (MenuStatusInfo::isPlayerEquipEnable(i, itemID_) == true) {
                gTextHook.setEQUIPABLE_PC(MenuStatusInfo::getPlayerIndex(i));
                equipMemberCount++;
            }
        }
    }
    switch (itemID_) {
        case 0xdb:
            place = 0xf52fc;
            break;
        case 0xdc:
            place = 0xf52fd;
            break;
        case 0xdd:
            place = 0xf52ff;
            break;
        case 0xde:
            place = 0xf52fe;
            break;
        case 0xe1:
            place = 0xf5300;
            break;
    }
    TextAPI::setMACRO0(0x17, 0x10000000, place);
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(status::UseItem::getJudgeMessage(itemID_, 0));
    int mes;
    for (int i = 1; i < 5; i++) {
        mes = status::UseItem::getJudgeMessage(itemID_, i);
        if (mes != 0) {
            gTownMenu_MESSAGE.addMessage(mes);
        }
    }
    if (equipMemberCount == 0) {
        mes = status::UseItem::getJudgeMessage(itemID_, 5);
        if (mes != 0) {
            gTownMenu_MESSAGE.addMessage(mes);
        }
    } else if (equipMemberCount == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        mes = status::UseItem::getJudgeMessage(itemID_, 6);
        if (mes != 0) {
            gTownMenu_MESSAGE.addMessage(mes);
        }
    } else {
        mes = status::UseItem::getJudgeMessage(itemID_, 7);
        if (mes != 0) {
            gTownMenu_MESSAGE.addMessage(mes);
        }
    }
    mes = status::UseItem::getJudgeMessage(itemID_, 8);
    if (mes != 0) {
        gTownMenu_MESSAGE.addMessage(mes);
    }
}

void TownMenuItemSelectCommand::judgeThrowItem()
{
    gTownMenu_MESSAGE.openMessageForMENU();
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    switch (status::UseItem::getThrowType(itemID_)) {
        case status::UseItem::THROW_OK:
            gTownMenu_MESSAGE.addMessage(0xc4101);
            gTownMenu_MESSAGE.setYesNo(1);
            throwType_ = 0;
            break;
        case status::UseItem::THROW_NG:
            gTownMenu_MESSAGE.addMessage(0xc4109);
            throwType_ = 3;
            break;
        case status::UseItem::THROW_DIFFICULT:
            gTownMenu_MESSAGE.addMessage(0xc4101);
            gTownMenu_MESSAGE.setYesNo();
            throwType_ = 1;
            break;
    }
}

int TownMenuItemSelectCommand::getCommandCount()
{
    int count = 4;
    switch (commandFlag_) {
        case 1:
        case 2:
            count = 5;
            break;
        case 3:
            count = 6;
            break;
    }
    return count;
}

void TownMenuItemSelectCommand::closeMenuCheck()
{
    int count = MenuStatusInfo::getFukuroItemCount();
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 0) {
        count = MenuStatusInfo::getPlayerItemCount(activeChara_);
    }
    close();
    if (count == 0) {
        gTownMenuItemCharaSelect.open();
    } else {
        gTownMenuItemSelectChara.open();
    }
}
