#pragma ipa file
#pragma thumb on
#include "main/script/ScriptMessageCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/MedalPrize.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/util/PartUtility.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"
#include "ov001/script/SpecialMenuCommand.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "ov004/fld/FieldWindowSystem.hpp"

#pragma always_inline off

extern int g_trialMode;

struct MedalPrizeRecord {
    unsigned short item;                // 0x00
};

inline MedalPrizeRecord* getMedalPrizeRecord(int index)
{
    return (MedalPrizeRecord*)dq6::level::MedalPrize::binary_.getRecord(index, dq6::level::MedalPrize::addr_,
                                                                       dq6::level::MedalPrize::filename_,
                                                                       dq6::level::MedalPrize::loadSwitch_);
}

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline bool fld::FieldWindowSystem::isMessageOpen()
{
    return message_open_;
}

inline cmn::PlayerManager* cmn::GameManager::getPlayerManager()
{
    return playerManager_;
}

inline menu::MenuBase::MENUBASE_STAT menu::MenuBase::getStat()
{
    return stat_;
}

inline void menu::MenuBase::setStat(MENUBASE_STAT s)
{
    stat_ = s;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline bool status::HaveStatus::isPlayer() const
{
    int flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline int SoundManager::getBgmIndex()
{
    return bgmIndex_;
}

inline void cmn::PartyTalk::setOpenYesNo()
{
    openYesNoFlag_ = 1;
}

void CmdMessage::initialize(char* scriptParam)
{
    PARAM_MESSAGE1* param = (PARAM_MESSAGE1*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, ctrl);
    if (utl::PartUtility::isFieldPart()) {
        fld::FieldWindowSystem::getSingleton()->openMessage(param->message, param->count);
    } else {
        twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
        if (window.isMessageStart()) {
            for (int i = 0; i < param->count; i++) {
                window.addCommonMessage(param->message + i);
            }
        } else {
            window.openMessage(param->message, param->count);
        }
    }
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    for (int i = 0; i < param->count; i++) {
        partyTalk.setPreMessageNo(param->message + i);
    }
}

int CmdMessage::isEnd()
{
    return true;
}

CmdMessage gCmdMessage;

void CmdMessage2::initialize(char* scriptParam)
{
    PARAM_MESSAGE2* param = (PARAM_MESSAGE2*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    unsigned int mess[8];
    mess[0] = param->message0;
    mess[1] = param->message1;
    mess[2] = param->message2;
    mess[3] = param->message3;
    mess[4] = param->message4;
    mess[5] = param->message5;
    mess[6] = param->message6;
    mess[7] = param->message7;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (mess[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, ctrl);
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    if (utl::PartUtility::isFieldPart()) {
        fld::FieldWindowSystem* window = fld::FieldWindowSystem::getSingleton();
        window->openCommonMessage();
        for (int i = 0; i < 8; i++) {
            if (mess[i] != 0) {
                window->addCommonMessage(mess[i]);
                partyTalk.setPreMessageNo(mess[i]);
            }
        }
    } else {
        twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
        if (!window.isMessageStart()) {
            window.openCommonMessage();
        }
        for (int i = 0; i < 8; i++) {
            if (mess[i] != 0) {
                window.addCommonMessage(mess[i]);
                partyTalk.setPreMessageNo(mess[i]);
            }
        }
    }
}

int CmdMessage2::isEnd()
{
    return true;
}

CmdMessage2 gCmdMessage2;

void CmdMessageWaitClosing::initialize(char* scriptParam)
{
    gCmdMessage.initialize(scriptParam);
}

int CmdMessageWaitClosing::isEnd()
{
    if (utl::PartUtility::isFieldPart()) {
        if (!fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            return true;
        }
    } else if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdMessageWaitClosing gCmdMessageWaitClosing;

void CmdMessage2WaitClosing::initialize(char* scriptParam)
{
    gCmdMessage2.initialize(scriptParam);
}

int CmdMessage2WaitClosing::isEnd()
{
    if (utl::PartUtility::isFieldPart()) {
        if (!fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            return true;
        }
    } else if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdMessage2WaitClosing gCmdMessage2WaitClosing;

bool cmd_set_macro_actor()
{
    TextAPI::setMACRO0(1, 0x50000000, status::g_MenuStatusWork.actorIndex_);
    return true;
}

bool cmd_set_macro_target()
{
    if (status::g_MenuStatusWork.targetIndex_ != 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_MenuStatusWork.targetIndex_);
        status::g_MenuStatusWork.targetIndex_ = 0;
        return true;
    }
    status::g_Party.setPlayerMode();
    int count = 0;
    int player = 0;
    int target = 0;
    int partyCount = status::g_Party.getCount();
    for (; count < partyCount; count++) {
        status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(count).haveStatusInfo_;
        if (!statusInfo.isDeath()) {
            if (statusInfo.haveStatus_.isPlayer() == true && target == 0) {
                target = statusInfo.getPlayerIndex();
            }
            if (statusInfo.haveItem_.getCount() != 12) {
                player = statusInfo.getPlayerIndex();
                TextAPI::setMACRO0(0x12, 0x50000000, player);
                break;
            }
        }
    }
    if (player == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, target);
    }
    return true;
}

bool cmd_set_macro_target_index(void* scriptParam)
{
    PARAM_SET_MACRO_TARGET_INDEX* param = (PARAM_SET_MACRO_TARGET_INDEX*)scriptParam;
    TextAPI::setMACRO0(0x12, 0x50000000, param->index);
    return true;
}

bool cmdSetMacroTargetWithDeath(void* scriptParam)
{
    PARAM_SET_MACRO_TARGET_WITH_DEATH* param = (PARAM_SET_MACRO_TARGET_WITH_DEATH*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int alive[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        alive[i] = -1;
    }
    int death[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        death[i] = -1;
    }
    int aliveCount = 0;
    int deathCount = 0;
    int memberCount = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < memberCount; i++) {
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() == true) {
            death[deathCount] = i;
            deathCount++;
        } else {
            alive[aliveCount] = i;
            aliveCount++;
        }
    }
    for (int i = 0; i < deathCount; i++) {
        alive[aliveCount + i] = death[i];
    }
    if (alive[param->index - 1] == -1) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(alive[0]).getHaveStatusInfo().getPlayerIndex());
    } else {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(alive[param->index - 1]).getHaveStatusInfo().getPlayerIndex());
    }
    return true;
}

bool cmdSetMacroMName(void* scriptParam)
{
    PARAM_SET_MACRO_M_NAME* param = (PARAM_SET_MACRO_M_NAME*)scriptParam;
    if (utl::PartUtility::isBattlePart()) {
        TextAPI::setMACRO0(0xd, 0x60000000, param->index);
    } else {
        TextAPI::setMACRO0(0xd, 0x60000000, status::PlayerDataAll::getCtrlFromFriendMonsterIndex(param->index));
    }
    return true;
}

bool cmdSetMacroSpell(void* scriptParam)
{
    PARAM_SET_MACRO_SPELL* param = (PARAM_SET_MACRO_SPELL*)scriptParam;
    TextAPI::setMACRO0(0x11, 0x70000000, param->magicID);
    return true;
}

bool cmd_set_macro_i_name(void* scriptParam)
{
    PARAM_SET_MACRO_I_NAME* param = (PARAM_SET_MACRO_I_NAME*)scriptParam;
    if (param->item == 0) {
        TextAPI::setMACRO0(0xa, 0x40000000, status::g_MenuStatusWork.itemIndex_);
        status::g_MenuStatusWork.itemIndex_ = 0;
    } else {
        TextAPI::setMACRO0(0xa, 0x40000000, param->item);
    }
    return true;
}

bool cmdSetMacroMedalPrize()
{
    dq6::level::MedalPrize::setup();
    TextAPI::setMACRO1(0xa, 0x40000000, getMedalPrizeRecord(1)->item);
    TextAPI::setMACRO2(0xa, 0x40000000, getMedalPrizeRecord(2)->item);
    TextAPI::setMACRO3(0xa, 0x40000000, getMedalPrizeRecord(3)->item);
    TextAPI::setMACRO4(0xa, 0x40000000, getMedalPrizeRecord(4)->item);
    TextAPI::setMACRO5(0xa, 0x40000000, getMedalPrizeRecord(5)->item);
    TextAPI::setMACRO6(0xa, 0x40000000, getMedalPrizeRecord(6)->item);
    TextAPI::setMACRO7(0xa, 0x40000000, getMedalPrizeRecord(7)->item);
    TextAPI::setMACRO8(0xa, 0x40000000, getMedalPrizeRecord(8)->item);
    TextAPI::setMACRO9(0xa, 0x40000000, getMedalPrizeRecord(9)->item);
    dq6::level::MedalPrize::cleanup();
    return true;
}

void MenuYesNo::initialize(char* scriptParam)
{
    PARAM_MENU_YES_NO* param = (PARAM_MENU_YES_NO*)scriptParam;
    gTownMenu_MESSAGE.setYesNo(param->position);
    type_ = param->type;
    index_ = param->index;
    position_ = param->position;
    cmn::PartyTalk::getSingleton().setOpenYesNo();
}

int MenuYesNo::isEnd()
{
    if (utl::PartUtility::isTownPart()) {
        if (twn::TownWindowSystem::getSingleton().isMessageStart() || twn::TownWindowSystem::getSingleton().isMessageOpen()) {
            return false;
        }
    } else if (utl::PartUtility::isFieldPart()) {
        if (fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            return false;
        }
    }
    int stat = gTownMenu_MESSAGE.getStat();
    if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
        setFlagByType(type_, index_, true);
        return true;
    }
    if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        setFlagByType(type_, index_, false);
        return true;
    }
    return false;
}

MenuYesNo g_MenuYesNo;

void Menu_save::initialize(char* scriptParam)
{
    PARAM_MENU_SAVE* param = (PARAM_MENU_SAVE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int type = 0;
    switch (param->type) {
    case 0:
        type = 1;
        break;
    case 1:
        type = 2;
        break;
    case 2:
        type = 4;
        break;
    }
    status::g_MenuStatusWork.saveMenuType_ = type;
    if (utl::PartUtility::isTownPart()) {
        window::gMenuStateControl.setupMaterielMenu(0x11);
    } else {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(0x11);
    }
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
    type_ = param->type;
}

int Menu_save::isEnd()
{
    if (utl::PartUtility::isTownPart()) {
        if (window::gMenuStateControl.menuEnd_) {
            return true;
        }
        return false;
    }
    if (MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielMenu_) {
        if (type_ == 0) {
            const char* defaultName = "z01dout";
            status::g_StageAttribute.setMapName(defaultName);
        }
        return true;
    }
    return false;
}

Menu_save gMenu_save;

void RandomMessage2::initialize(char* scriptParam)
{
    PARAM_RANDOM_MESSAGE* param = (PARAM_RANDOM_MESSAGE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    unsigned int message[7];
    message[0] = param->message1;
    message[1] = param->message2;
    message[2] = param->message3;
    message[3] = param->message4;
    message[4] = param->message5;
    message[5] = param->message6;
    message[6] = param->message7;
    int randomMessage = DssRand::rand(param->count);
    cmn::g_talkSound.setMessageSound(1, ctrl);
    if (utl::PartUtility::isFieldPart()) {
        randomMessage = message[randomMessage];
        fld::FieldWindowSystem::getSingleton()->openMessage(randomMessage, 1);
    } else {
        twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
        if (window.isMessageStart() == true) {
            randomMessage = message[randomMessage];
            window.addCommonMessage(randomMessage);
        } else {
            randomMessage = message[randomMessage];
            window.openMessage(randomMessage, 1);
        }
    }
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    partyTalk.setPreMessageNo(randomMessage);
}

int RandomMessage2::isEnd()
{
    if (utl::PartUtility::isFieldPart() == true) {
        if (!fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            return true;
        }
        return false;
    }
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

RandomMessage2 gRandomMessage2;

void MessageWithSound::initialize(char* scriptParam)
{
    PARAM_MESSAGE_WITH_SOUND* param = (PARAM_MESSAGE_WITH_SOUND*)scriptParam;
    preMusicNo_ = SoundManager::getBgmIndex();
    musicNo_ = param->soundNo;
    flag_ = param->flag;
    wait_ = param->automes;
    restart_ = param->frame;
    lastMessage_ = 0;
    playStart_ = 0;
    playEnd_ = 0;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (param->message != 0xc44d3 && param->message != 0xc44ce && utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, ctrl);
    gTownMenu_MESSAGE.openMessageForTALK();
    if (musicNo_ == 0) {
        playStart_ = 1;
        playEnd_ = 1;
        gTownMenu_MESSAGE.addMessage(param->message);
        for (int i = 1; i < param->count; i++) {
            gTownMenu_MESSAGE.addMessage(param->message + i);
        }
    } else if (param->count == 1) {
        gTownMenu_MESSAGE.addMessageNOWAIT(param->message);
    } else if (param->count == 2) {
        lastMessage_ = param->message + 1;
        gTownMenu_MESSAGE.addMessageNOWAIT(param->message);
    } else if (param->count >= 3) {
        lastMessage_ = param->message + param->count - 1;
        gTownMenu_MESSAGE.addMessageCount(param->message, param->count - 2);
        gTownMenu_MESSAGE.addMessageNOWAIT(param->message + param->count - 2);
    }
    if (musicNo_ != 0) {
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    for (int i = 0; i < param->count; i++) {
        partyTalk.setPreMessageNo(param->message + i);
    }
    if (utl::PartUtility::isFieldPart()) {
        SpriteCharacter::setAllCharaAnim(false);
    }
}

void MessageWithSound::execute()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
        if (lastMessage_ != 0) {
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            return;
        }
        if (playStart_ == 0) {
            if (flag_ != 0) {
                SoundManager::play(musicNo_, 5);
                restart_ = 0;
            } else if (restart_ != 0) {
                SoundManager::playRestart(musicNo_, 5);
            } else {
                SoundManager::play(musicNo_, 5);
            }
            playStart_ = 1;
            return;
        }
        if (restart_ != 0 && SoundManager::isPlayRestartEnd()) {
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            playEnd_ = 1;
            return;
        }
        if (restart_ == 0 && !SoundManager::isBgmPlay()) {
            if (flag_ == 0) {
                SoundManager::play(preMusicNo_, 5);
            }
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            playEnd_ = 1;
        }
    } else if (lastMessage_ != 0) {
        int stat = gTownMenu_MESSAGE.getStat();
        if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(lastMessage_);
            gTownMenu_MESSAGE.addMessageWAITKEY();
            lastMessage_ = 0;
        }
    }
}

int MessageWithSound::isEnd()
{
    if (playEnd_ == 0) {
        return false;
    }
    if (wait_ == 0) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        if (utl::PartUtility::isFieldPart()) {
            SpriteCharacter::setAllCharaAnim(true);
        }
        return true;
    }
    int stat = gTownMenu_MESSAGE.getStat();
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        if (utl::PartUtility::isFieldPart()) {
            SpriteCharacter::setAllCharaAnim(true);
        }
        return true;
    }
    return false;
}

MessageWithSound g_MessageWithSound;

bool cmd_set_message_sound(void* scriptParam)
{
    PARAM_SET_MESSAGE_SOUND* param = (PARAM_SET_MESSAGE_SOUND*)scriptParam;
    int temp[7];
    temp[0] = param->voice1;
    temp[1] = param->voice2;
    temp[2] = param->voice3;
    temp[3] = param->voice4;
    temp[4] = param->voice5;
    temp[5] = param->voice6;
    temp[6] = param->voice7;
    for (int i = 0; i < param->count; i++) {
        cmn::g_talkSound.setOrderMessage(script::ScriptTypesUtility::getScriptVoice(temp[i]));
    }
    return true;
}

void Message1SelfClosing::initialize(char* scriptParam)
{
    PARAM_MESSAGE1_SELF_CLOSING* param = (PARAM_MESSAGE1_SELF_CLOSING*)scriptParam;
    count_ = 0;
    frame_ = param->frame;
    cmn::g_talkSound.setMessageSound(1, -1);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(param->message);
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    partyTalk.setPreMessageNo(param->message);
    cmn::GameManager::getSingleton().getPlayerManager()->setLock(true);
}

void Message1SelfClosing::execute()
{
    count_++;
}

int Message1SelfClosing::isEnd()
{
    if (count_ >= frame_) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        cmn::GameManager::getSingleton().getPlayerManager()->setLock(false);
        return true;
    }
    return false;
}

Message1SelfClosing gMessage1SelfClosing;

void ShakeMessage::initialize(char* scriptParam)
{
    PARAM_SHAKE_MESSAGE* param = (PARAM_SHAKE_MESSAGE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(1, ctrl);
    s_draw->shakeRequest_ = param->count;
    if (utl::PartUtility::isFieldPart()) {
        fld::FieldWindowSystem::getSingleton()->openCommonMessage();
        fld::FieldWindowSystem::getSingleton()->addCommonMessage(param->message);
    } else {
        twn::TownWindowSystem::getSingleton().openCommonMessage();
        twn::TownWindowSystem::getSingleton().addCommonMessage(param->message);
    }
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    partyTalk.setPreMessageNo(param->message);
}

int ShakeMessage::isEnd()
{
    return true;
}

ShakeMessage gShakeMessage;

void DelayMessage::initialize(char* scriptParam)
{
    PARAM_DELAY_MESSAGE* param = (PARAM_DELAY_MESSAGE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(1, ctrl);
    s_draw->printDelayRequest_ = param->frame;
    if (utl::PartUtility::isFieldPart()) {
        fld::FieldWindowSystem::getSingleton()->openCommonMessage();
        fld::FieldWindowSystem::getSingleton()->addCommonMessage(param->message);
    } else {
        twn::TownWindowSystem::getSingleton().openTalkMessage();
        twn::TownWindowSystem::getSingleton().addCommonMessage(param->message);
    }
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    partyTalk.setPreMessageNo(param->message);
}

int DelayMessage::isEnd()
{
    if (utl::PartUtility::isFieldPart()) {
        if (!fld::FieldWindowSystem::getSingleton()->isMessageOpen()) {
            s_draw->printDelayRequest_ = 0;
            return true;
        }
    } else if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        s_draw->printDelayRequest_ = 0;
        return true;
    }
    return false;
}

DelayMessage gDelayMessage;

void NarrationMessage::initialize(char* scriptParam)
{
    PARAM_NARRATION_MESSAGE* param = (PARAM_NARRATION_MESSAGE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(param->count, ctrl);
    gTownMenu_MESSAGE.openMessageForNARRATION();
    gTownMenu_MESSAGE.addMessageCount(param->message, param->count);
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    for (int i = 0; i < param->count; i++) {
        partyTalk.setPreMessageNo(param->message + i);
    }
}

int NarrationMessage::isEnd()
{
    int stat = gTownMenu_MESSAGE.getStat();
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        return true;
    }
    return false;
}

NarrationMessage g_NarrationMessage;

void NarrationMessage2::initialize(char* scriptParam)
{
    PARAM_NARRATION_MESSAGE2* param = (PARAM_NARRATION_MESSAGE2*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (getObjectCount() > ctrl) {
        if (utl::PartUtility::isTownPart()) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    unsigned int mess[8];
    mess[0] = param->message0;
    mess[1] = param->message1;
    mess[2] = param->message2;
    mess[3] = param->message3;
    mess[4] = param->message4;
    mess[5] = param->message5;
    mess[6] = param->message6;
    mess[7] = param->message7;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (mess[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, ctrl);
    gTownMenu_MESSAGE.openMessageForNARRATION();
    cmn::PartyTalk& partyTalk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!partyTalk.getOpenYesNoFlag()) {
            partyTalk.resetPreMessage();
        }
    } else {
        partyTalk.resetPreMessage();
    }
    for (int i = 0; i < count; i++) {
        partyTalk.setPreMessageNo(mess[i]);
    }
    for (int i = 0; i < count; i++) {
        gTownMenu_MESSAGE.addMessage(mess[i]);
    }
}

int NarrationMessage2::isEnd()
{
    int stat = gTownMenu_MESSAGE.getStat();
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        return true;
    }
    return false;
}

NarrationMessage2 g_NarrationMessage2;

bool cmdSetMacroFare()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    count -= status::g_Party.getBattleNpcCount();
    count -= status::g_Party.getNormalNpcCount();
    TextAPI::setMACRO0(0xd7, 0xf0000000, count * 50);
    return true;
}

bool cmdSetMacroEntryRank()
{
    if (g_AreaFlag.check(0x275)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5571);
    }
    if (g_AreaFlag.check(0x276)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5572);
    }
    if (g_AreaFlag.check(0x277)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5573);
    }
    if (g_AreaFlag.check(0x278)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5574);
    }
    if (g_AreaFlag.check(0x279)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5575);
    }
    if (g_AreaFlag.check(0x27a)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5576);
    }
    if (g_AreaFlag.check(0x27b)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5577);
    }
    if (g_AreaFlag.check(0x27c)) {
        TextAPI::setMACRO0(0xdd, 0x10000000, 0xf5578);
    }
    return true;
}

bool cmdSetMacroChallenger()
{
    TextAPI::setMACRO0(0xdb, 0x50000000, status::g_SlimeArenaData.playerIndex_);
    return true;
}

bool cmdSetMacroXWins()
{
    if (g_AreaFlag.check(0x27d)) {
        TextAPI::setMACRO0(0x55, 0xf0000000, 1);
    }
    if (g_AreaFlag.check(0x27e)) {
        TextAPI::setMACRO0(0x55, 0xf0000000, 2);
    }
    if (g_AreaFlag.check(0x27f)) {
        TextAPI::setMACRO0(0x55, 0xf0000000, 3);
    }
    if (g_AreaFlag.check(0x280)) {
        TextAPI::setMACRO0(0x55, 0xf0000000, 4);
    }
    return true;
}

bool cmdSetMacroNextBattle()
{
    if (!g_AreaFlag.check(0x27e)) {
        TextAPI::setMACRO0(0xdf, 0xf0000000, 2);
        return true;
    }
    if (!g_AreaFlag.check(0x27f)) {
        TextAPI::setMACRO0(0xdf, 0xf0000000, 3);
        return true;
    }
    if (!g_AreaFlag.check(0x280)) {
        TextAPI::setMACRO0(0xdf, 0xf0000000, 4);
        return true;
    }
    return true;
}

bool cmdSetMacroGInnBill(void* scriptParam)
{
    PARAM_SET_MACRO_G_INN_BILL* param = (PARAM_SET_MACRO_G_INN_BILL*)scriptParam;
    status::g_Party.setPlayerMode();
    int alive = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            alive++;
        }
    }
    TextAPI::setMACRO0(0x33, 0xf0000000, param->bill * alive);
    return true;
}

void SpecialMenu::initialize(char* scriptParam)
{
    PARAM_SPECIAL_MENU* param = (PARAM_SPECIAL_MENU*)scriptParam;
    type_ = param->type;
    switch (type_) {
    case 0:
        if (g_trialMode != 1) {
            gMenu_save.initialize(scriptParam);
        }
        break;
    case 1:
        gEventInn.initialize(scriptParam);
        break;
    case 2:
        g_FriendMonsterAzuke.initialize(scriptParam);
        break;
    }
}

int SpecialMenu::isEnd()
{
    int ret = false;
    switch (type_) {
    case 0:
        ret = true;
        if (g_trialMode == 0) {
            ret = gMenu_save.isEnd();
        }
        break;
    case 1:
        ret = gEventInn.isEnd();
        break;
    case 2:
        ret = g_FriendMonsterAzuke.isEnd();
        break;
    }
    return ret;
}

SpecialMenu gSpecialMenu;

// ScriptCommand's own virtuals: the ROM has their only copies here, after the message commands
void ScriptCommand::terminate()
{
}

void ScriptCommand::execute()
{
}
