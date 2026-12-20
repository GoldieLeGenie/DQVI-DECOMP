#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it only takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptContestCommand.hpp"
#include "ov001/script/ScriptSurechigaiCommand.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/ContestData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownContestManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline int twn::TownContestManager::getCgNo(int index)
{
    return character_.getCgNo(index);
}

inline int twn::TownContestManager::getNameNo(int index)
{
    return character_.getNameNo(index);
}

inline int twn::TownContestManager::getMessageNo(int index)
{
    return character_.getMessageNo(index);
}

bool cmdSetupContestCharacter(void* scriptParam)
{
    PARAM_SETUP_CONTEST_CHARACTER* param = (PARAM_SETUP_CONTEST_CHARACTER*)scriptParam;
    twn::TownContestManager::getSingleton().setupContestCharacter(param->entry);
    return true;
}

bool cmdChangeContestCharacter(void* scriptParam)
{
    PARAM_CHANGE_CONTEST_CHARACTER* param = (PARAM_CHANGE_CONTEST_CHARACTER*)scriptParam;
    int ctrl = getPlacementCtrlId(param->chara);
    int cgNo = twn::TownContestManager::getSingleton().getCgNo(param->index);
    TownCharacterManager::getSingleton()->setPosing(ctrl, cgNo);
    return true;
}

bool cmdCheckWinner(void* scriptParam)
{
    PARAM_CHECK_WINNER* param = (PARAM_CHECK_WINNER*)scriptParam;
    return twn::TownContestManager::getSingleton().isWinner(param->index);
}

bool cmdSetupAdjudicator()
{
    return true;
}

bool cmdSetupOtherContest()
{
    return false;
}

bool cmdGetContestPrize()
{
    int prize = twn::TownContestManager::getSingleton().getContestPrize();
    int player = twn::TownContestManager::getSingleton().getContestPlayer();
    status::HaveItem& haveItem = status::g_Party.getPlayerStatusForPlayerIndex(player).haveStatusInfo_.haveItem_;
    if (haveItem.getCount() != 12) {
        haveItem.add(prize);
    } else {
        status::g_Party.haveItemSack_.add(prize);
    }
    return true;
}

bool cmdSetMacroContestRank()
{
    TextAPI::setMACRO0(0xe2, 0xf0000000, twn::TownContestManager::getSingleton().getContestRank());
    return true;
}

bool cmdSetMacroLimitation()
{
    int limitation = twn::TownContestManager::getSingleton().getContestLimitation(false);
    if (limitation) {
        TextAPI::setMACRO0(0xe3, 0x90000000, limitation + 300);
    }
    return true;
}

bool cmdSetMacroCPoints()
{
    TextAPI::setMACRO0(0xe5, 0xf0000000, twn::TownContestManager::getSingleton().getWinnerPoint());
    return true;
}

bool cmdSetMacroNumberOfWinner()
{
    TextAPI::setMACRO0(0xe6, 0xf0000000, twn::TownContestManager::getSingleton().getWinnerNo() + 1);
    return true;
}

bool cmdSetMacroWinner()
{
    twn::TownContestManager& manager = twn::TownContestManager::getSingleton();
    int winner = manager.getWinnerNo();
    if (winner == 4) {
        TextAPI::setMACRO0(0xe7, 0x50000000, manager.getContestPlayer());
    } else {
        TextAPI::setMACRO0(0xe7, 0x10000000, manager.character_.getNameNo(winner) + 0xf5759);
    }
    return true;
}

bool cmdSetMacroEntryNumber()
{
    bool ok = false;
    int count = 5;
    if (twn::TownContestManager::getSingleton().getContestPlayer() == 0) {
        count--;
    }
    int number;
    do {
        number = DssRand::rand(count);
        if (number != twn::TownContestManager::getSingleton().getWinnerNo()) {
            ok = true;
        }
    } while (ok == false);
    TextAPI::setMACRO0(0xe8, 0xf0000000, number + 1);
    return true;
}

bool cmdSetMacroJudge()
{
    TextAPI::setMACRO0(0xea, 0x10000000, twn::TownContestManager::getSingleton().getAdjudicator() + 0xf5705);
    return true;
}

bool cmdSetMacroOtherContest()
{
    TextAPI::setMACRO0(0xeb, 0xf0000000, twn::TownContestManager::getSingleton().getOtherContestMacro());
    return true;
}

bool cmdSetMacroContestIName()
{
    TextAPI::setMACRO0(0xa, 0x40000000, twn::TownContestManager::getSingleton().getContestPrize());
    return true;
}

bool cmdChangeRandomJudgeCg()
{
    int ctrl = getPlacementCtrlId();
    int cgNo = twn::TownContestManager::getSingleton().character_.getRandomJudgeCgNo();
    TownCharacterManager::getSingleton()->setPosing(ctrl, cgNo);
    return true;
}

bool cmdIsOthersContest(void* scriptParam)
{
    PARAM_IS_OTHERS_CONTEST* param = (PARAM_IS_OTHERS_CONTEST*)scriptParam;
    if (param->contest + 1 == status::g_ContestData.otherContestMacro_) {
        return true;
    }
    return false;
}

void CmdContestCharacterMessage::initialize(char* scriptParam)
{
    PARAM_CONTEST_CHARACTER_MESSAGE* param = (PARAM_CONTEST_CHARACTER_MESSAGE*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int chara = TownCharacterManager::getSingleton()->getCharaIndex(ctrl);
    int message = twn::TownContestManager::getSingleton().getMessageNo(param->index);
    cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getPlayerVoice(chara));
    cmn::g_talkSound.setOrderMessage(0x30);
    cmn::g_talkSound.setMessageSound(2, ctrl);
    TextAPI::setMACRO0(0xe4, 0x10000000, twn::TownContestManager::getSingleton().getNameNo(param->index) + 0xf5759);
    twn::TownWindowSystem::getSingleton().openTalkMessage();
    twn::TownWindowSystem::getSingleton().serialCommonMessage(message);
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.resetWalkPartyTalk();
    talk.setPreMessageNo(message);
}

int CmdContestCharacterMessage::isEnd()
{
    if (twn::TownWindowSystem::getSingleton().isMessageStart() == 0 && twn::TownWindowSystem::getSingleton().isMessageOpen() == false) {
        return true;
    }
    return false;
}

void CmdContestMenu::initialize(char* scriptParam)
{
    PARAM_CONTEST_MENU* param = (PARAM_CONTEST_MENU*)scriptParam;
    int ctrl = getPlacementCtrlId();
    flag_[0] = param->flag[0];
    flag_[1] = param->flag[1];
    flag_[2] = param->flag[2];
    flag_[3] = param->flag[3];
    flag_[4] = param->flag[4];
    flag_[5] = param->flag[5];
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    window::gMenuStateControl.setupMaterielMenu(0x21);
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
}

int CmdContestMenu::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        unsigned int type = 0;
        unsigned int index = 0;
        switch (status::g_MenuStatusWork.contestAndOogoeShop_[0]) {
            case 0:
                type = flag_[0];
                index = flag_[1];
                break;
            case 1:
                type = flag_[2];
                index = flag_[3];
                break;
            case 2:
                type = flag_[4];
                index = flag_[5];
                break;
        }
        setFlagByType(type, index, 1);
        return true;
    }
    return false;
}

void CmdAdjudicatorMessage::initialize(char* scriptParam)
{
    twn::TownContestManager& manager = twn::TownContestManager::getSingleton();
    for (int i = 0; i < 5; i++) {
        cmn::g_talkSound.setOrderMessage(0x32);
    }
    cmn::g_talkSound.setMessageSound(5, -1);
    int count = manager.getAdjudicatorMessageCount();
    TextAPI::setMACRO0(0x12, 0x50000000, manager.getContestPlayer());
    TextAPI::setMACRO1(0xa, 0x40000000, manager.judgement_.getBonusEquip(0));
    TextAPI::setMACRO2(0xa, 0x40000000, manager.judgement_.getBonusEquip(1));
    TextAPI::setMACRO3(0xa, 0x40000000, manager.judgement_.getBonusEquip(2));
    TextAPI::setMACRO4(0xa, 0x40000000, manager.judgement_.getBonusEquip(3));
    TextAPI::setMACRO0(0xe9, 0xf0000000, manager.judgement_.getBonusPoint());
    cmdSetMacroEntryNumber();
    cmdSetMacroNumberOfWinner();
    twn::TownWindowSystem::getSingleton().openTalkMessage();
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.resetWalkPartyTalk();
    for (int i = 0; i < count; i++) {
        twn::TownWindowSystem::getSingleton().addCommonMessage(manager.getAdjudicatorMessage(i));
        talk.setPreMessageNo(manager.getAdjudicatorMessage(i));
    }
}

int CmdAdjudicatorMessage::isEnd()
{
    if (twn::TownWindowSystem::getSingleton().isMessageStart() == 0 && twn::TownWindowSystem::getSingleton().isMessageOpen() == false) {
        return true;
    }
    return false;
}

void CmdRandomJudgeMessage::initialize(char* scriptParam)
{
    twn::TownContestManager& manager = twn::TownContestManager::getSingleton();
    twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.resetWalkPartyTalk();
    int cgNo = manager.character_.getRandomJudgeCgNo();
    int message1 = manager.character_.getRandomJudgeMessage(true);
    int message2 = manager.character_.getRandomJudgeMessage(false);
    ui_MsgSndSet(cmn::g_talkSound.getPlayerVoice(cgNo));
    window.openTalkMessage();
    window.addCommonMessage(message1);
    if (message2 != 0) {
        window.addCommonMessage(message2);
        talk.setPreMessageNo(message2);
    } else {
        talk.setPreMessageNo(message1);
    }
}

int CmdRandomJudgeMessage::isEnd()
{
    if (twn::TownWindowSystem::getSingleton().isMessageStart() == 0 && twn::TownWindowSystem::getSingleton().isMessageOpen() == false) {
        return true;
    }
    return false;
}

CmdContestCharacterMessage gCmdContestCharacterMessage;
CmdContestMenu gCmdContestMenu;
CmdAdjudicatorMessage gCmdAdjudicatorMessage;
CmdRandomJudgeMessage gCmdRandomJudgeMessage;

void ScriptContestCommand_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
