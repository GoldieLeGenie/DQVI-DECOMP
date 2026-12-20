#include "ov013/materielmenu/MaterielMenu_TALK.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

using menu::MenuStatusInfo;

#pragma thumb on

void MaterielMenu_TALK::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    signed char count = status::g_MenuStatusWork.messageCount_;
    for (int i = 0; i < count; i++) {
        cmn::g_talkSound.setOrderMessage(status::g_MenuStatusWork.talkVoice_);
    }
    cmn::g_talkSound.setMessageSound(count, -1);
    int party = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int alive = 0;
    int npc = 0;
    for (int i = 0; i < party; i++) {
        if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE) == true) {
            alive++;
        }
        if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) == true
            || MenuStatusInfo::isPlayerType(i, MenuStatusInfo::PLAYER_TYPE(4)) == true) {
            npc++;
        }
    }
    party -= npc;
    TextAPI::setMACRO0(0xd7, 0xf0000000, party * 50);
    TextAPI::setMACRO0(0x33, 0xf0000000, alive * 25);
    gTownMenu_MESSAGE.openMessageForTALK();
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    for (int i = 0; i < count; i++) {
        int message = status::g_MenuStatusWork.message_;
        gTownMenu_MESSAGE.addMessage(i + message);
        talk.setPreMessageNo(i + message);
    }
    if (status::g_MenuStatusWork.yesNo_ == 1) {
        gTownMenu_MESSAGE.setYesNo(status::g_MenuStatusWork.yesNoDefault_);
    }
}

void MaterielMenu_TALK::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() && status::g_MenuStatusWork.hideMoney_ == 0) {
        drawMoneyWindow(-1, -1, 0);
    }
}

void MaterielMenu_TALK::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (status::g_MenuStatusWork.yesNo_ == 1) {
                if (stat == MENUBASE_STAT_OK) {
                    setFlag(true);
                } else {
                    setFlag(false);
                }
            }
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_TALK);
        }
    }
}

void MaterielMenu_TALK::setFlag(bool flag)
{
    int index = status::g_MenuStatusWork.flagIndex_;
    switch (status::g_MenuStatusWork.flagType_) {
    case 0:
        if (flag == true) {
            g_AreaFlag.set(index);
        } else {
            g_AreaFlag.remove(index);
        }
        break;
    case 1:
        if (flag == true) {
            g_LocalFlag.set(index);
        } else {
            g_LocalFlag.remove(index);
        }
        break;
    case 2:
        if (flag == true) {
            g_GlobalFlag.set(index);
        } else {
            g_GlobalFlag.remove(index);
        }
        break;
    }
}

void MaterielMenu_TALK::menuExecute()
{
}
