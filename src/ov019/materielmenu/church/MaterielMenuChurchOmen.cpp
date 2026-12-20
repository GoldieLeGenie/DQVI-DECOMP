#include "ov019/materielmenu/church/MaterielMenuChurchOmen.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline bool status::HaveStatus::isPlayer() const
{
    int flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline int status::HaveStatus::getPlayerKindIndex() const
{
    return playerKindIndex_;
}

inline int status::HaveStatus::getLevel() const
{
    return level_;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned char dq6::level::CharacterInitData::getMostLv()
{
    return mostLv;
}

namespace menu {

void MaterielMenuChurchOmen::menuSetup()
{
    status::g_Party.setBattleMode();
    MaterielMenuPlayerControl::getSingleton()->initialize();
    expMessageCount_ = 0;
    firstFlag_ = 1;
    MaterielMenuChurchRoot::setTalkSound();
}

void MaterielMenuChurchOmen::menuExecute()
{
}

void MaterielMenuChurchOmen::menuDraw()
{
    drawChurchScreen(0, 0);
}

void MaterielMenuChurchOmen::menuUpdate()
{
    rootUpdate();
}

bool MaterielMenuChurchOmen::rootUpdate()
{
    int stat = gTownMenu_MESSAGE.stat_;
    if (MenuAPI::isMessageWaitTrigger() && expMessageCount_ != status::g_Party.getCount()) {
        gTownMenu_MESSAGE.setMessageLastCursor(true);
    }
    if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.restartMessage(1);
        gTownMenu_MESSAGE.setMessageCursor(0);
        gTownMenu_MESSAGE.setMessageLastCursor(false);
        selectNextExp();
        redraw_ = 1;
        return false;
    }
    if (gTownMenu_MESSAGE.isOpen() == false) {
        selectNextExp();
        redraw_ = 1;
        return false;
    }
    return true;
}

void MaterielMenuChurchOmen::selectNextExp()
{
    status::g_Party.setPlayerMode();
    if (firstFlag_) {
        oneMessage(0x10);
        firstFlag_ = 0;
        return;
    }
    int count = expMessageCount_;
    if (count >= status::g_Party.getCount()) {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x26));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        close();
        gMaterielMenuChurchRoot.open();
        gMaterielMenuChurchRoot.menuItem_.active_ = 0;
        gMaterielMenuChurchRoot.firstFlag_ = 0;
        return;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(count).haveStatusInfo_;
    int exp = statusInfo.getLevelupExp();
    if (statusInfo.haveStatus_.isPlayer() == false) {
        expMessageCount_++;
        selectNextExp();
        return;
    }
    int maxLevel = dq6::level::CharacterInitData::getRecord(statusInfo.haveStatus_.getPlayerKindIndex())->getMostLv();
    if (maxLevel == statusInfo.haveStatus_.getLevel()) {
        TextAPI::setMACRO0(6, 0x50000000, statusInfo.getPlayerIndex());
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x11));
    } else {
        TextAPI::setMACRO0(6, 0x50000000, statusInfo.getPlayerIndex());
        TextAPI::setMACRO0(8, 0xf0000000, exp);
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x12));
    }
    expMessageCount_++;
}

void MaterielMenuChurchOmen::oneMessage(int mes)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes));
}

}
