#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops. It only takes part in the ipa ordering of the
// .data/.bss objects.
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptMessageCommandTown.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_SPEAK_TO_PLAYER_SELF_CLOSING {
    int message;
    unsigned int frame;
};

struct PARAM_SPEAK_TO_PLAYER {
    int message;
    unsigned int count;
};

struct PARAM_SPEAK_TO_PLAYER2 {
    unsigned int message[8];
};

struct PARAM_MENU_SHOP {
    int shop;
};

struct PARAM_EVENT_INN {
    int menu;
    int saveType;
    unsigned int type;
    unsigned int index;
};

struct PARAM_FRIEND_MONSTER_AZUKE {
    int specialMenuParam[4];
    int index;
    int monster;
};

struct PARAM_SELECT_MENU {
    int type;
    int message;
    int flag[4];
    int voice;
};

struct PARAM_BASIC_MENU {
    int hideMoney;
    int message;
    int count;
    int voice;
    int yesNo;
    int flagType;
    int flagIndex;
    int yesNoDefault;
};

struct PARAM_MACRO_PANTHER {
    int index;
};

struct PARAM_MACRO_KEYWORDS {
    int index;
};

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline menu::MenuBase::MENUBASE_STAT menu::MenuBase::getStat()
{
    return stat_;
}

inline void menu::MenuBase::setStat(MENUBASE_STAT s)
{
    stat_ = s;
}

inline cmn::PlayerManager* cmn::GameManager::getPlayerManager()
{
    return playerManager_;
}

void Speak_to_player_self_closing::initialize(char* scriptParam)
{
    PARAM_SPEAK_TO_PLAYER_SELF_CLOSING* param = (PARAM_SPEAK_TO_PLAYER_SELF_CLOSING*)scriptParam;
    count_ = 0;
    frame_ = param->frame;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    if (getObjectCount() > ctrl) {
        cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
    } else {
        cmn::g_talkSound.setVoice(0);
        ctrl = -1;
    }
    cmn::g_talkSound.setMessageSound(1, ctrl);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(param->message);
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!talk.getOpenYesNoFlag()) {
            talk.resetPreMessage();
        }
    } else {
        talk.resetPreMessage();
    }
    talk.setPreMessageNo(param->message);
    cmn::GameManager::getSingleton().getPlayerManager()->setLock(true);
}

void Speak_to_player_self_closing::execute()
{
    count_++;
}

int Speak_to_player_self_closing::isEnd()
{
    int stat = gTownMenu_MESSAGE.getStat();
    if (stat == menu::MenuBase::MENUBASE_STAT_OK || stat == menu::MenuBase::MENUBASE_STAT_CANCEL || count_ >= frame_) {
        gTownMenu_MESSAGE.setStat(menu::MenuBase::MENUBASE_STAT_OK);
        gTownMenu_MESSAGE.close();
        cmn::GameManager::getSingleton().getPlayerManager()->setLock(false);
        return true;
    }
    return false;
}

Speak_to_player_self_closing gSpeak_to_player_self_closing;

void CmdSpeakToPlayer::initialize(char* scriptParam)
{
    PARAM_SPEAK_TO_PLAYER* param = (PARAM_SPEAK_TO_PLAYER*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
    cmn::g_talkSound.setMessageSound(param->count, ctrl);
    twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
    if (window.isMessageStart()) {
        for (unsigned int i = 0; i < param->count; i++) {
            window.addCommonMessage(param->message + i);
        }
    } else {
        window.openMessage(param->message, param->count);
    }
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!talk.getOpenYesNoFlag()) {
            talk.resetPreMessage();
        }
    } else {
        talk.resetPreMessage();
    }
    for (unsigned int i = 0; i < param->count; i++) {
        talk.setPreMessageNo(param->message + i);
    }
}

int CmdSpeakToPlayer::isEnd()
{
    return true;
}

CmdSpeakToPlayer gCmdSpeakToPlayer;

void CmdSpeakToPlayer2::initialize(char* scriptParam)
{
    PARAM_SPEAK_TO_PLAYER2* param = (PARAM_SPEAK_TO_PLAYER2*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(ctrl));
    unsigned int tmess[8];
    tmess[0] = param->message[0];
    tmess[1] = param->message[1];
    tmess[2] = param->message[2];
    tmess[3] = param->message[3];
    tmess[4] = param->message[4];
    tmess[5] = param->message[5];
    tmess[6] = param->message[6];
    tmess[7] = param->message[7];
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (tmess[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, ctrl);
    twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
    if (param->message[0] != 0) {
        if (!window.isMessageStart()) {
            window.openCommonMessage();
        }
        window.addCommonMessage(param->message[0]);
    }
    for (int i = 1; i < 8; i++) {
        if (tmess[i] != 0) {
            window.addCommonMessage(tmess[i]);
        }
    }
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    if (getObjectCount() > ctrl) {
        if (!talk.getOpenYesNoFlag()) {
            talk.resetPreMessage();
        }
    } else {
        talk.resetPreMessage();
    }
    for (int i = 0; i < 8; i++) {
        if (tmess[i] != 0) {
            talk.setPreMessageNo(tmess[i]);
        }
    }
}

int CmdSpeakToPlayer2::isEnd()
{
    return true;
}

CmdSpeakToPlayer2 gCmdSpeakToPlayer2;

bool cmd_not_use_load_message()
{
    status::g_StageAttribute.unknown90_ = 1;
    return true;
}

void CmdSpeakToPlayerWaitClosing::initialize(char* scriptParam)
{
    gCmdSpeakToPlayer.initialize(scriptParam);
}

int CmdSpeakToPlayerWaitClosing::isEnd()
{
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdSpeakToPlayerWaitClosing gCmdSpeakToPlayerWaitClosing;

void CmdSpeakToPlayer2WaitClosing::initialize(char* scriptParam)
{
    gCmdSpeakToPlayer2.initialize(scriptParam);
}

int CmdSpeakToPlayer2WaitClosing::isEnd()
{
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdSpeakToPlayer2WaitClosing gCmdSpeakToPlayer2WaitClosing;

void MenuShop::initialize(char* scriptParam)
{
    PARAM_MENU_SHOP* param = (PARAM_MENU_SHOP*)scriptParam;
    int type = param->shop - 1;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    window::gMenuStateControl.setupMaterielMenu(type);
    status::g_MenuStatusWork.extraInnType_ = 0;
    int entry = 0;
    int count = 0;
    int valid = true;
    switch (type) {
    case 2:
        entry = 0;
        break;
    case 9:
        count = 1;
        break;
    case 3:
        entry = 1;
        break;
    case 10:
        entry = 1;
        count = 1;
        break;
    case 4:
        entry = 2;
        break;
    case 11:
        entry = 2;
        count = 1;
        break;
    case 5:
        entry = 3;
        break;
    case 12:
        entry = 3;
        count = 1;
        break;
    case 0:
        entry = 4;
        break;
    case 7:
        entry = 4;
        count = 1;
        break;
    case 1:
        entry = 5;
        break;
    case 8:
        entry = 5;
        count = 1;
        break;
    default:
        valid = false;
        break;
    }
    if (valid == true) {
        status::g_MenuStatusWork.entry_[entry].value = g_Global.areaNo_;
        status::g_MenuStatusWork.entry_[entry].count = count;
    }
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
}

int MenuShop::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        return true;
    }
    return false;
}

MenuShop g_MenuShop;

void EventInn::initialize(char* scriptParam)
{
    PARAM_EVENT_INN* param = (PARAM_EVENT_INN*)scriptParam;
    int ctrl = getPlacementCtrlId();
    type_ = param->type;
    index_ = param->index;
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    window::gMenuStateControl.setupMaterielMenu(0x20);
    status::g_MenuStatusWork.extraInnType_ = 1;
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
}

int EventInn::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        setFlagByType(type_, index_, status::g_MenuStatusWork.eventInnStart_);
        return true;
    }
    return false;
}

EventInn gEventInn;

void FriendMonsterAzuke::initialize(char* scriptParam)
{
    PARAM_FRIEND_MONSTER_AZUKE* param = (PARAM_FRIEND_MONSTER_AZUKE*)scriptParam;
    status::g_MenuStatusWork.clearBytes();
    status::g_MenuStatusWork.azukePlayer_ = param->index;
    status::g_MenuStatusWork.eventMenuFlags_[2] = param->monster;
    window::gMenuStateControl.setupMaterielMenu(0x25);
}

int FriendMonsterAzuke::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        return true;
    }
    return false;
}

FriendMonsterAzuke g_FriendMonsterAzuke;

void CmdSelectMenu::initialize(char* scriptParam)
{
    PARAM_SELECT_MENU* param = (PARAM_SELECT_MENU*)scriptParam;
    short flag[4];
    flag[0] = param->flag[0];
    flag[1] = param->flag[1];
    flag[2] = param->flag[2];
    flag[3] = param->flag[3];
    status::g_MenuStatusWork.resetChoice();
    status::g_MenuStatusWork.setChoiceType(param->type + 1);
    status::g_MenuStatusWork.choiceMessage_ = param->message;
    status::g_MenuStatusWork.ownerVoice_ = script::ScriptTypesUtility::getScriptVoice(param->voice);
    for (int i = 0; i < 4; i++) {
        status::g_MenuStatusWork.addChoiceFlag(flag[i]);
    }
    window::gMenuStateControl.setupMaterielMenu(0x23);
}

int CmdSelectMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

CmdSelectMenu gCmdSelectMenu;

void CmdBasicMenu::initialize(char* scriptParam)
{
    PARAM_BASIC_MENU* param = (PARAM_BASIC_MENU*)scriptParam;
    status::g_MenuStatusWork.talkVoice_ = script::ScriptTypesUtility::getScriptVoice(param->voice);
    status::g_MenuStatusWork.yesNoDefault_ = param->yesNoDefault;
    status::g_MenuStatusWork.yesNo_ = param->yesNo;
    status::g_MenuStatusWork.message_ = param->message;
    status::g_MenuStatusWork.messageCount_ = param->count;
    status::g_MenuStatusWork.flagType_ = param->flagType;
    status::g_MenuStatusWork.flagIndex_ = param->flagIndex;
    status::g_MenuStatusWork.hideMoney_ = param->hideMoney;
    window::gMenuStateControl.setupMaterielMenu(0x24);
    window::gMenuStateControl.keepState_ = 1;
}

int CmdBasicMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

CmdBasicMenu gCmdBasicMenu;

bool cmdBookingMacroPanther(void* scriptParam)
{
    PARAM_MACRO_PANTHER* param = (PARAM_MACRO_PANTHER*)scriptParam;
    status::g_MenuStatusWork.pantherName_ = param->index;
    return true;
}

bool cmdDecisionMacroPanther()
{
    for (unsigned int i = 0x33a; i <= 0x33a + 8; i++) {
        setFlagByType(0, i, false);
    }
    int flag = 0;
    switch (status::g_MenuStatusWork.pantherName_) {
    case 0:
        flag = 0x33a;
        break;
    case 1:
        flag = 0x33b;
        break;
    case 2:
        flag = 0x33c;
        break;
    case 3:
        flag = 0x33d;
        break;
    case 4:
        flag = 0x33e;
        break;
    case 5:
        flag = 0x33f;
        break;
    case 6:
        flag = 0x340;
        break;
    case 7:
        flag = 0x341;
        break;
    case 8:
        flag = 0x342;
        break;
    }
    setFlagByType(0, flag, true);
    status::g_MenuStatusWork.pantherName_ = 9;
    return true;
}

bool cmdSetMacroPanther()
{
    int message;
    unsigned int flag;
    flag = 0x33a;
    message = 0xf5717;
    for (; flag <= 0x33a + 8; flag++, message++) {
        if (g_AreaFlag.check(flag) == true) {
            break;
        }
    }
    TextAPI::setMACRO0(0x79, 0x10000000, message);
    return true;
}

bool cmdSetMacroKeywords1(void* scriptParam)
{
    PARAM_MACRO_KEYWORDS* param = (PARAM_MACRO_KEYWORDS*)scriptParam;
    TextAPI::setMACRO1(0xed, 0x10000000, param->index + 0xf56fc);
    return true;
}

bool cmdSetMacroKeywords2(void* scriptParam)
{
    PARAM_MACRO_KEYWORDS* param = (PARAM_MACRO_KEYWORDS*)scriptParam;
    TextAPI::setMACRO2(0xed, 0x10000000, param->index + 0xf56ff);
    return true;
}

bool cmdSetMacroKeywords3(void* scriptParam)
{
    PARAM_MACRO_KEYWORDS* param = (PARAM_MACRO_KEYWORDS*)scriptParam;
    TextAPI::setMACRO3(0xed, 0x10000000, param->index + 0xf5702);
    return true;
}

void ScriptMessageCommandTown_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
