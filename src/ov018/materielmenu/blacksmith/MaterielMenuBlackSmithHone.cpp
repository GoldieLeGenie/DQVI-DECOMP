#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithHone.hpp"
#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/leveldata/BlacksmithItemList.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuBlackSmithHone::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int fukuro = control->activeFukuro_;
    int active = control->activeItem_;
    int page = control->activeItemPage_;
    if (fukuro == 1) {
        item_ = MenuStatusInfo::getFukuroItemID(active, page);
    } else {
        active += page * 6;
        item_ = MenuStatusInfo::getPlayerItemID(control->activeChara_, active);
    }
    smithItem_ = status::UseItem::getBlacksmithItem(item_);
    mode_ = 0;
    timer_ = 0;
    showMoney_ = 0;
    int mes[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        mes[i] = 0;
    }
    mes[0] = 7;
    if (item_ == 0x41) {
        mes[1] = 8;
        mes[2] = 9;
        mes[3] = 0xd;
        showMoney_ = 1;
    } else if (isTemperedItem() == 1) {
        mes[1] = 0xa;
        mes[2] = 0x15;
        mode_ = 1;
    } else if (smithItem_ == 0) {
        mes[1] = 0xb;
        mes[2] = 0x15;
        mode_ = 1;
    } else if (status::UseItem::getEquipValueCool(item_) < 0x14) {
        mes[1] = 0xc;
        mes[2] = 0xd;
        showMoney_ = 1;
    } else {
        mes[1] = 0xd;
        showMoney_ = 1;
    }
    TextAPI::setMACRO0(10, 0x40000000, item_);
    TextAPI::setMACRO0(0x10f, 0xf0000000, status::UseItem::getBlacksmithPrice(item_));
    openMessage(mes[0], mes[1], mes[2], mes[3], 0, 0);
    gTownMenu_MESSAGE.setYesNo();
}

void MaterielMenuBlackSmithHone::menuDraw()
{
    if (showMoney_ == 1) {
        drawMoneyWindow(-1, -1, 0);
    }
}

void MaterielMenuBlackSmithHone::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (gTownMenu_MESSAGE.isOpen() != true) {
        return;
    }
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
        if (timer_ == 0) {
            SoundManager::playSe2(0x6f, 0);
        } else if (timer_ > 0x8c) {
            SoundManager::stopSe2(0xf);
            int price = status::UseItem::getBlacksmithPrice(item_);
            MenuStatusInfo::setGold(MenuStatusInfo::getGold() - price);
            int mes[6] = {0, 0, 0, 0, 0, 0};
            for (int i = 0; i < 6; i++) {
                mes[i] = 0;
            }
            int count = 2;
            int voice;
            int itemCount;
            int ctrlID = cmn::g_cmnPartyInfo.ctrlID_;
            voice = 0x32;
            if (ctrlID != -1) {
                voice = cmn::g_talkSound.getCharacterVoice(ctrlID);
            }
            cmn::g_talkSound.setOrderMessage(voice);
            cmn::g_talkSound.setOrderMessage(0x30);
            TextAPI::setMACRO0(10, 0x40000000, item_);
            TextAPI::setMACRO0(0x10e, 0xf0000000, status::UseItem::getEquipValueCool(smithItem_));
            mes[0] = 0xf;
            mes[1] = 0x10;
            MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
            if (control->activeFukuro_ == 1) {
                mes[2] = 0x11;
                count++;
                cmn::g_talkSound.setOrderMessage(voice);
                MenuStatusInfo::throwFukuroItemForID(item_);
                MenuStatusInfo::addFukuroItem(smithItem_, 1);
            } else {
                int chara = control->activeChara_;
                int equipped = MenuStatusInfo::isPlayerEquipItem(chara, item_);
                MenuStatusInfo::throwPlayerItemForID(chara, item_);
                MenuStatusInfo::addPlayerItem(chara, smithItem_);
                TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
                if (MenuStatusInfo::isCarriagePosition(chara, MenuStatusInfo::POSITION_CARRIAGE_IN) == true) {
                    mes[2] = 0x12;
                    count++;
                    cmn::g_talkSound.setOrderMessage(voice);
                } else if (MenuStatusInfo::isPlayerCondition(chara, MenuStatusInfo::CONDITION_DEATH) == 1) {
                    mes[2] = 0x13;
                    count++;
                    cmn::g_talkSound.setOrderMessage(voice);
                }
                if (equipped == 1) {
                    mes[count] = 0x14;
                    count++;
                    cmn::g_talkSound.setOrderMessage(0x30);
                    TextAPI::setMACRO1(0x52, 0xf0000000, MenuStatusInfo::getChangeEquipStatus(chara, item_, true));
                    TextAPI::setMACRO2(0x52, 0xf0000000, MenuStatusInfo::getChangeEquipStatus(chara, smithItem_, true));
                    itemCount = MenuStatusInfo::getPlayerItemCount(chara);
                    for (int i = 0; i < itemCount; i++) {
                        if (smithItem_ == MenuStatusInfo::getPlayerItemID(chara, i)) {
                            MenuStatusInfo::setEquipItem(chara, i, status::UseItem::getItemType(smithItem_));
                            break;
                        }
                    }
                }
            }
            mes[count] = 0x15;
            cmn::g_talkSound.setOrderMessage(voice);
            cmn::g_talkSound.setMessageSound(count + 1, ctrlID);
            openMessage(mes[0], mes[1], mes[2], mes[3], mes[4], mes[5]);
            gTownMenu_MESSAGE.setYesNo();
            ui_MsgSndSet(voice);
            mode_ = 1;
        }
        timer_++;
        return;
    }
    int stat = gTownMenu_MESSAGE.stat_;
    if (stat == MENUBASE_STAT_OK) {
        gTownMenu_MESSAGE.close();
        switch (mode_) {
            case 0:
                smithItem();
                break;
            case 1:
                openMessage(3, 0, 0, 0, 0, 0);
                mode_ = 2;
                break;
            case 2:
                close();
                gMaterielMenuBlackSmithSelectChara.open();
                break;
            case 3:
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuBlackSmithHone);
                break;
        }
    } else if (stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.close();
        openMessage(0x16, 0, 0, 0, 0, 0);
        mode_ = 3;
        showMoney_ = 0;
    }
}

void MaterielMenuBlackSmithHone::openMessage(int index1, int index2, int index3, int index4, int index5, int index6)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    int mes3 = MaterielMenuMessage::getMessageNo(index3);
    int mes4 = MaterielMenuMessage::getMessageNo(index4);
    int mes5 = MaterielMenuMessage::getMessageNo(index5);
    int mes6 = MaterielMenuMessage::getMessageNo(index6);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
    if (mes4 != 0) {
        gTownMenu_MESSAGE.addMessage(mes4);
    }
    if (mes5 != 0) {
        gTownMenu_MESSAGE.addMessage(mes5);
    }
    if (mes6 != 0) {
        gTownMenu_MESSAGE.addMessage(mes6);
    }
}

int MaterielMenuBlackSmithHone::isTemperedItem()
{
    dq6::level::BlacksmithItemList::setup();
    int found = 0;
    int count = dq6::level::BlacksmithItemList::binary_.record_;
    for (int i = 0; i < count; i++) {
        unsigned char* record = (unsigned char*)dq6::level::BlacksmithItemList::binary_.getRecord(i, dq6::level::BlacksmithItemList::addr_,
            dq6::level::BlacksmithItemList::filename_, dq6::level::BlacksmithItemList::loadSwitch_);
        if (item_ == record[0]) {
            found = 1;
            break;
        }
    }
    dq6::level::BlacksmithItemList::cleanup();
    return found;
}

void MaterielMenuBlackSmithHone::smithItem()
{
    int price = status::UseItem::getBlacksmithPrice(item_);
    if ((int)MenuStatusInfo::getGold() < price) {
        openMessage(0x19, 0x15, 0, 0, 0, 0);
        gTownMenu_MESSAGE.setYesNo();
        mode_ = 1;
        return;
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0xe));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    showMoney_ = 0;
}

}
