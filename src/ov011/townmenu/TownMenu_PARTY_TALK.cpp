#pragma ipa file
#include "ov019/townmenu/TownMenu_PARTY_TALK.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/PartytalkMonster.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

inline void TownMenu_PARTY_TALK::menuDraw()
{
}

inline void TownMenu_PARTY_TALK::menuExecute()
{
}


void TownMenu_PARTY_TALK::menuSetup()
{
    cmn::g_talkSound.setup();
    for (int i = 0; i < 3; i++) {
        count_[i] = 0;
    }
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setPartyTalkData();
    talk.setPartyTalkMessage();
    MenuStatusInfo::setMode(MenuStatusInfo::DISPLAY_MODE);
    count_[0] = talk.talkData_.mesCount_;
    if (count_[0] == 0) {
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        return;
    }
    int playerCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int count = 0;
    int playerActor = 0;
    int playerList[5] = {-1};
    for (int i = 0; i < 5; i++) {
        playerList[i] = -1;
    }
    for (int i = 0; i < playerCount; i++) {
        int player = MenuStatusInfo::getPlayerIndex(i);
        if (player == 1) {
            continue;
        }
        if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) == true ||
            MenuStatusInfo::isPlayerType(i, (MenuStatusInfo::PLAYER_TYPE)4) == true) {
            if (player != 10 && player != 0x12 && dq6::level::g_LevelDataUtility.isNpcDrawMap(player) == true) {
                playerList[count] = i;
                count++;
            }
        } else if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE) == true) {
            playerList[count] = i;
            count++;
        }
    }
    mode_ = 2;
    if (count != 0) {
        playerActor = DssRand::rand(count);
    }
    if (playerCount > 1) {
        if (playerList[playerActor] != -1) {
            TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(playerList[playerActor]));
        } else {
            TextAPI::setMACRO0(1, 0x50000000, 1);
        }
    }
    int type = talk.talkData_.record_;
    if (type == 5) {
        s_draw->shakeRequest_ = 2;
    }
    if (type == 1) {
        int charaIndex = MenuStatusInfo::getPlayerCharaIndex(playerList[playerActor]);
        cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getPlayerVoice(charaIndex));
        cmn::g_talkSound.setMessageSound(1, -1);
    } else if (type == 2) {
        cmn::g_talkSound.setOrderMessage(talk.talkData_.mesSoundIndex_[0]);
        cmn::g_talkSound.setMessageSound(1, -1);
        dq6::level::PartytalkMonster::setup();
        int monster = ((dq6::level::PartytalkMonster*)dq6::level::PartytalkMonster::binary_.getRecord(talk.talkData_.recordNo_,
            dq6::level::PartytalkMonster::addr_, dq6::level::PartytalkMonster::filename_, dq6::level::PartytalkMonster::loadSwitch_))->monster;
        TextAPI::setMACRO0(0x7e, 0x50000000, monster);
        dq6::level::PartytalkMonster::cleanup();
    } else {
        if (talk.talkData_.record_ == 4) {
            int yes = talk.talkData_.yesnoCount_[0];
            int no = talk.talkData_.yesnoCount_[1];
            int other = talk.talkData_.yesnoCount_[2];
            count_[0] = yes;
            count_[1] = yes + no;
            count_[2] = other + count_[1];
        }
        for (int i = 0; i < count_[0]; i++) {
            cmn::g_talkSound.setOrderMessage(talk.talkData_.mesSoundIndex_[i]);
        }
        cmn::g_talkSound.setMessageSound(count_[0], -1);
        if (g_Global.areaNo_ == 0x6c) {
            TextAPI::setMACRO0(0xdb, 0x50000000, status::g_SlimeArenaData.playerIndex_);
        }
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    for (int i = 0; i < count_[0]; i++) {
        gTownMenu_MESSAGE.addMessage(talk.talkData_.message_[i]);
    }
    if (talk.talkData_.record_ == 4) {
        gTownMenu_MESSAGE.setYesNo();
        mode_ = 1;
    }
}

void TownMenu_PARTY_TALK::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (mode_ == 2) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                return;
            }
            cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
            int start = count_[0];
            int end = count_[1];
            if (talk.talkData_.yesnoCount_[1] == 0) {
                start = end;
                end = count_[2];
            }
            for (int i = start; i < end; i++) {
                cmn::g_talkSound.setOrderMessage(talk.talkData_.mesSoundIndex_[i]);
            }
            cmn::g_talkSound.setMessageSound(end - start, -1);
            gTownMenu_MESSAGE.openMessageForTALK();
            for (int i = start; i < end; i++) {
                gTownMenu_MESSAGE.addMessage(talk.talkData_.message_[i]);
            }
            mode_ = 2;
        } else if (stat == MENUBASE_STAT_CANCEL) {
            cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
            gTownMenu_MESSAGE.close();
            int start = count_[1];
            int end = count_[2];
            if (talk.talkData_.yesnoCount_[2] == 0) {
                start = count_[0];
                end = count_[1];
            }
            for (int i = start; i < end; i++) {
                cmn::g_talkSound.setOrderMessage(talk.talkData_.mesSoundIndex_[i]);
            }
            cmn::g_talkSound.setMessageSound(end - start, -1);
            gTownMenu_MESSAGE.openMessageForTALK();
            for (int i = start; i < end; i++) {
                gTownMenu_MESSAGE.addMessage(talk.talkData_.message_[i]);
            }
            mode_ = 2;
        }
    }
}
