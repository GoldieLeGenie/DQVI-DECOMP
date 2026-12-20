#include "ov019/materielmenu/medalking/MaterielMenuMedalKing.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/leveldata/MedalPrize.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/GameFlag.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline dq6::level::MedalPrize* dq6::level::MedalPrize::getRecord(int index)
{
    return (MedalPrize*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace menu {

void MaterielMenuMedalKing::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = MODE_JUDGE;
    rewardIndex_ = 0;
    medal_ = MenuStatusInfo::getMedal();
    playerMedal_ = MenuStatusInfo::getPlayerMedal();
    soundFlag_ = 0;
    rewardGiven_ = 0;
    MenuStatusInfo::setPlayerMedal(0);
    MenuStatusInfo::setMedal(medal_ + playerMedal_);
    int count = dq6::level::MedalPrize::binary_.record_;
    for (int i = 1; i < count; i++) {
        if (medal_ < dq6::level::MedalPrize::getRecord(i)->medal) {
            rewardIndex_ = i;
            break;
        }
    }
    selectMessage();
    cmn::g_cmnSoundManager.initialize();
}

void MaterielMenuMedalKing::menuUpdate()
{
    if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    if (soundFlag_ == 1) {
        soundFlag_ = 0;
        gTownMenu_MESSAGE.clearMessageWAITPROG();
        gTownMenu_MESSAGE.close();
        kingJudge();
        return;
    }
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
            cmn::g_cmnSoundManager.setPlaySound(10);
            soundFlag_ = 1;
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (rewardGiven_ == 1) {
                TextAPI::setMACRO0(10, 0x40000000, dq6::level::MedalPrize::getRecord(rewardIndex_)->item);
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(6));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                ui_MsgSndSet(0x32);
                rewardGiven_ = 0;
                if (medal_ >= 100 && rewardIndex_ > 9) {
                    mode_ = MODE_ALL_REWARD;
                }
                rewardIndex_++;
                return;
            }
            kingJudge();
        }
    }
}

void MaterielMenuMedalKing::selectMessage()
{
    int haveMedal = 0;
    int medal = medal_;
    if (medal != 0) {
        haveMedal = 1;
    }
    if (medal >= 100) {
        haveAllReward();
        return;
    }
    if (haveMedal == 0 && playerMedal_ == 0) {
        openMessage(1, 0xc, 0, 0);
        mode_ = MODE_END;
        return;
    }
    if (haveMedal == 0 && playerMedal_ > 0) {
        TextAPI::setMACRO0(0x3a, 0xf0000000, playerMedal_);
        openMessage(1, 2, 3, 4);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_JUDGE;
        return;
    }
    if (haveMedal == 1 && playerMedal_ == 0) {
        unsigned int coins = MenuStatusInfo::getMedal();
        TextAPI::setMACRO0(0x39, 0xf0000000, coins);
        TextAPI::setMACRO0(0x3c, 0xf0000000, dq6::level::MedalPrize::getRecord(rewardIndex_)->medal);
        TextAPI::setMACRO0(10, 0x40000000, dq6::level::MedalPrize::getRecord(rewardIndex_)->item);
        openMessage(7, 10, coins >= 90 ? 0x11 : 0xb, 0);
        mode_ = MODE_END;
        return;
    }
    if (haveMedal == 1 && playerMedal_ > 0) {
        TextAPI::setMACRO0(0x39, 0xf0000000, medal + playerMedal_);
        openMessage(7, 8, 9, 0);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_JUDGE;
    }
}

void MaterielMenuMedalKing::kingJudge()
{
    switch (mode_) {
        case MODE_JUDGE: {
            if (judgeReward() == true) {
                getReward();
                return;
            }
            unsigned int coins = MenuStatusInfo::getMedal();
            TextAPI::setMACRO0(0x39, 0xf0000000, coins);
            TextAPI::setMACRO0(0x3c, 0xf0000000, dq6::level::MedalPrize::getRecord(rewardIndex_)->medal);
            TextAPI::setMACRO0(10, 0x40000000, dq6::level::MedalPrize::getRecord(rewardIndex_)->item);
            openMessage(10, coins >= 90 ? 0x11 : 0xb, 0, 0);
            mode_ = MODE_END;
            break;
        }
        case MODE_ALL_REWARD:
            haveAllReward();
            break;
        case MODE_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuMedalKing);
            break;
    }
}

void MaterielMenuMedalKing::getReward()
{
    int found = 0;
    int item = dq6::level::MedalPrize::getRecord(rewardIndex_)->item;
    int medal = dq6::level::MedalPrize::getRecord(rewardIndex_)->medal;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::getPlayerItemCount(i) < 12) {
            MenuStatusInfo::addPlayerItem(i, item);
            found = 1;
            break;
        }
    }
    if (found == 0) {
        MenuStatusInfo::addFukuroItem(item, 1);
    }
    TextAPI::setMACRO0(0x3b, 0xf0000000, medal);
    openMessage(5, 0, 0, 0);
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    rewardGiven_ = 1;
}

void MaterielMenuMedalKing::haveAllReward()
{
    openMessage(0xd, 0xe, 0xf, 0x10);
    mode_ = MODE_END;
    g_AreaFlag.set(0x1e5);
    g_GlobalFlag.set(0x320);
}

bool MaterielMenuMedalKing::judgeReward()
{
    medal_ = medal_ + playerMedal_;
    playerMedal_ = 0;
    if (medal_ >= dq6::level::MedalPrize::getRecord(rewardIndex_)->medal) {
        return true;
    }
    return false;
}

void MaterielMenuMedalKing::openMessage(int index1, int index2, int index3, int index4)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    index3 = MaterielMenuMessage::getMessageNo(index3);
    index4 = MaterielMenuMessage::getMessageNo(index4);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (index3 != 0) {
        gTownMenu_MESSAGE.addMessage(index3);
    }
    if (index4 != 0) {
        gTownMenu_MESSAGE.addMessage(index4);
    }
}

}
