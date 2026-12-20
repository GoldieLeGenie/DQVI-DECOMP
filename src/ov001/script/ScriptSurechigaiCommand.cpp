#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops. It only takes part in the ipa ordering of the
// .data/.bss objects.
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptSurechigaiCommand.hpp"
#include "ov001/script/ScriptMessageCommandTown.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/DreamActorList.hpp"
#include "main/leveldata/DreamResultList.hpp"
#include "main/leveldata/DreamSpeakingList.hpp"
#include "main/leveldata/SurechigaiMessage.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MenuStateControl.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_SURECHIGAI_ROOT {
    unsigned int connectType;
    unsigned int connectIndex;
    unsigned int makeType;
    unsigned int makeIndex;
};

struct PARAM_MAKE_DREAM {
    unsigned int type;
    unsigned int index;
};

struct PARAM_CHECK_DREAM_COUNT {
    int type;                           // 0: at least, 1: less than
    unsigned int count;
};

struct PARAM_CHECK_MAPCHANGE_TYPE {
    int type;
};

struct PARAM_SET_DREAM_CAMERA {
    int flag;
};

struct PARAM_SET_MACRO_DREAM_STAGE {
    int stage;
};

struct PARAM_SPEAK_MESSAGE {
    int message;
    int count;
};

// Functions not named in symbols.txt yet (outside this unit)
extern "C" {
// Global (DQ VI: starts the tag mode part)
}

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline dq6::level::DreamActorList* dq6::level::DreamActorList::getRecord(int index)
{
    return (DreamActorList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::DreamResultList* dq6::level::DreamResultList::getRecord(int index)
{
    return (DreamResultList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

// dq6ds_dream_speaking_list.dat: the first message and the second one
struct DreamSpeakingRecord {
    int message;                        // 0x00
    int message2;                       // 0x04
};

inline DreamSpeakingRecord* getDreamSpeakingRecord(int index)
{
    return (DreamSpeakingRecord*)dq6::level::DreamSpeakingList::binary_.getRecord(index,
        dq6::level::DreamSpeakingList::addr_, dq6::level::DreamSpeakingList::filename_,
        dq6::level::DreamSpeakingList::loadSwitch_);
}

// MenuStatusWork 0xBC/0xC0: the dream is the player's own / come back to the root menu
inline int& getDreamOwn()
{
    return status::g_MenuStatusWork.eventMenuFlags_[0];
}

inline int& getDreamReturnMenu()
{
    return status::g_MenuStatusWork.eventMenuFlags_[1];
}

inline void SurechigaiRoot::execute()
{
}

inline void SurechigaiTaishiMessage::execute()
{
}

inline void SurechigaiTaishiInfo::execute()
{
}

inline void CmdMessageNewDreamJudge::terminate()
{
}

void SurechigaiRoot::initialize(char* scriptParam)
{
    PARAM_SURECHIGAI_ROOT* param = (PARAM_SURECHIGAI_ROOT*)scriptParam;
    connectType_ = param->connectType;
    connectIndex_ = param->connectIndex;
    makeType_ = param->makeType;
    makeIndex_ = param->makeIndex;
    setFlagByType(connectType_, connectIndex_, false);
    setFlagByType(makeType_, makeIndex_, false);
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    status::g_MenuStatusWork.dreamMenuResult_ = 3;
    window::gMenuStateControl.keepState_ = 1;
    if (getDreamReturnMenu() == 1) {
        window::gMenuStateControl.setupMaterielMenu(0x1b);
        getDreamReturnMenu() = 0;
    } else {
        window::gMenuStateControl.setupMaterielMenu(0x1a);
    }
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
}

int SurechigaiRoot::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        setFlagByType(connectType_, connectIndex_, status::g_MenuStatusWork.dreamMenuResult_ == 0);
        setFlagByType(makeType_, makeIndex_, status::g_MenuStatusWork.dreamMenuResult_ == 1);
        return true;
    }
    return false;
}

SurechigaiRoot gSurechigaiRoot;

void CmdMakeDream::initialize(char* scriptParam)
{
    PARAM_MAKE_DREAM* param = (PARAM_MAKE_DREAM*)scriptParam;
    type_ = param->type;
    index_ = param->index;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    window::gMenuStateControl.keepState_ = 1;
    window::gMenuStateControl.setupMaterielMenu(0x19);
    cmn::g_cmnPartyInfo.ctrlID_ = ctrl;
    status::g_MenuStatusWork.dreamMenuResult_ = 3;
    setFlagByType(type_, index_, false);
}

int CmdMakeDream::isEnd()
{
    if (window::gMenuStateControl.menuEnd_ == 1) {
        setFlagByType(type_, index_, status::g_MenuStatusWork.dreamMenuResult_ == 2);
        return true;
    }
    return false;
}

CmdMakeDream gCmdMakeDream;

void CmdSurechigaiFirstMessage::initialize(char* scriptParam)
{
    dq6::level::DreamSpeakingList::setup();
    int message;
    status::DreamBase* dream;
    if (getDreamOwn() == 1) {
        dream = &status::g_DreamStatus.playerDream_;
        message = getDreamSpeakingRecord(dream->speechStyle_)->message;
    } else {
        dream = &status::g_DreamStatus.dream_[status::g_MenuStatusWork.dreamIndex_];
        message = getDreamSpeakingRecord(dream->speechStyle_)->message2;
        TextAPI::setUserString(0, dream->author_);
        TextAPI::setMACRO0(0x1f, 0xd0000000, 0);
    }
    TextAPI::setMACRO0(0xf3, 0x90000000, dream->actor_ + 500);
    TextAPI::setMACRO0(0xf4, 0x90000000, dream->hobby_ + 600);
    TextAPI::setMACRO0(0xf5, 0x90000000, dream->disposition_ + 700);
    TextAPI::setMACRO0(0xf6, 0x90000000, dream->occupation_ + 800);
    twn::TownWindowSystem::getSingleton().openSystemMessage(message, 3);
    dq6::level::DreamSpeakingList::cleanup();
}

int CmdSurechigaiFirstMessage::isEnd()
{
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdSurechigaiFirstMessage gCmdSurechigaiFirstMessage;

void CmdSurechigaiSecondMessage::initialize(char* scriptParam)
{
    dq6::level::SurechigaiMessage::setup();
    char* message;
    if (getDreamOwn() == 1) {
        message = status::g_DreamStatus.playerDream_.message_;
    } else {
        status::DreamBase* dream = &status::g_DreamStatus.dream_[status::g_MenuStatusWork.dreamIndex_];
        message = dream->message_;
    }
    twn::TownWindowSystem::getSingleton().openSystemMessage((int)message, 1);
    dq6::level::SurechigaiMessage::cleanup();
}

int CmdSurechigaiSecondMessage::isEnd()
{
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdSurechigaiSecondMessage gCmdSurechigaiSecondMessage;

bool cmdStartSurechigaiPart()
{
    g_Global.startSurechigai();
    status::g_MenuStatusWork.dreamMakeMode_ = 0;
    return true;
}

bool cmdCheckDreamCount(void* scriptParam)
{
    PARAM_CHECK_DREAM_COUNT* param = (PARAM_CHECK_DREAM_COUNT*)scriptParam;
    unsigned int count = status::g_DreamStatus.getDreamCount();
    if (param->type == 0) {
        if (count >= param->count) {
            return true;
        }
    } else if (count < param->count) {
        return true;
    }
    return false;
}

bool cmdCheckMapchangeType(void* scriptParam)
{
    PARAM_CHECK_MAPCHANGE_TYPE* param = (PARAM_CHECK_MAPCHANGE_TYPE*)scriptParam;
    if (param->type == 0) {
        if (status::g_MenuStatusWork.dreamWarp_ == 1) {
            return true;
        }
    } else if (status::g_MenuStatusWork.dreamWarp_ == 2) {
        return true;
    }
    return false;
}

bool cmdReturnSurechigaiMenu()
{
    getDreamReturnMenu() = 1;
    return true;
}

bool cmdOpenDreamBook()
{
    status::g_MenuStatusWork.dreamBook_ = 1;
    g_Global.startBook();
    return true;
}

bool cmdSetSurechigaiCharacter()
{
    int ctrl = getPlacementCtrlId(getPlacementCtrlId());
    int actor;
    if (getDreamOwn() == 1) {
        actor = status::g_DreamStatus.playerDream_.actor_;
    } else {
        status::DreamBase* dream = &status::g_DreamStatus.dream_[status::g_MenuStatusWork.dreamIndex_];
        actor = dream->actor_;
    }
    dq6::level::DreamActorList::setup();
    int posing = dq6::level::DreamActorList::getRecord(actor)->posing;
    dq6::level::DreamActorList::cleanup();
    TownCharacterManager::getSingleton()->setPosing(ctrl, posing);
    return true;
}

bool cmdSetDreamCamera(void* scriptParam)
{
    PARAM_SET_DREAM_CAMERA* param = (PARAM_SET_DREAM_CAMERA*)scriptParam;
    if (param->flag == 1) {
        TownCamera::getSingleton()->setDreamCameraSetting();
        TownCharacterManager::getSingleton()->setBoxTestOnOffAll(1);
        g_StageTemporary.dreamCameraFlag_ = 1;
    } else {
        TownCamera::getSingleton()->resetTownCameraSetting();
        TownCharacterManager::getSingleton()->setBoxTestOnOffAll(0);
        g_StageTemporary.dreamCameraFlag_ = 0;
    }
    return true;
}

bool cmdDreamPlaceLink()
{
    int place;
    if (getDreamOwn() == 1) {
        place = status::g_DreamStatus.playerDream_.place_;
    } else {
        status::DreamBase* dream = &status::g_DreamStatus.dream_[status::g_MenuStatusWork.dreamIndex_];
        place = dream->place_;
    }
    dq6::level::DreamResultList::setup();
    int mapNameId = dq6::level::DreamResultList::getRecord(place)->mapNameId;
    dq6::level::DreamResultList::cleanup();
    dss::Fix32Vector3 pos(0, 0, 0);
    cmn::g_BasicMapLink.setDirectLinkTownPosition(mapNameId, pos, 0);
    return true;
}

bool cmdSetMacroDreamStageX(void* scriptParam)
{
    PARAM_SET_MACRO_DREAM_STAGE* param = (PARAM_SET_MACRO_DREAM_STAGE*)scriptParam;
    TextAPI::setMACRO0(0xef, 0x90000000, param->stage + 900);
    status::g_DreamStatus.placeFlag_[param->stage - 1] = true;
    return true;
}

bool cmdRedrawSurechigaiTaishi()
{
    return false;
}

void MakeTaishi::initialize(char* scriptParam)
{
}

int MakeTaishi::isEnd()
{
    return false;
}

MakeTaishi gMakeTaishi;

void SurechigaiTaishiMessage::initialize(char* scriptParam)
{
}

int SurechigaiTaishiMessage::isEnd()
{
    return false;
}

SurechigaiTaishiMessage gSurechigaiTaishiMessage;

void SurechigaiTaishiInfo::initialize(char* scriptParam)
{
}

int SurechigaiTaishiInfo::isEnd()
{
    return false;
}

SurechigaiTaishiInfo gSurechigaiTaishiInfo;

void CmdMessageDreamAdmission::initialize(char* scriptParam)
{
    twn::TownWindowSystem& window = twn::TownWindowSystem::getSingleton();
    window.openCommonMessage();
    int prev = status::g_DreamStatus.admissionMessage_;
    if (status::g_DreamStatus.surechigaiCount_ == 3) {
        int message = DssRand::rand(0x80) * 2;
        while (message == prev) {
            message = DssRand::rand(0x80) * 2;
        }
        window.addCommonMessage(message + 0xc9bfc);
        status::g_DreamStatus.admissionMessage_ = message;
        status::g_DreamStatus.setSurechigaiCount(status::g_DreamStatus.surechigaiAllCount_ % 3);
    } else {
        window.addCommonMessage(prev + 0xc9bfc);
    }
}

int CmdMessageDreamAdmission::isEnd()
{
    if (!twn::TownWindowSystem::getSingleton().isMessageStart() && !twn::TownWindowSystem::getSingleton().isMessageOpen()) {
        return true;
    }
    return false;
}

CmdMessageDreamAdmission gCmdMessageDreamAdmission;

bool cmdSetMacroCumlativeTotal()
{
    TextAPI::setMACRO0(0x11d, 0xf0000000, status::g_DreamStatus.surechigaiAllCount_);
    return true;
}

void CmdMessageNewDreamJudge::initialize(char* scriptParam)
{
    PARAM_SPEAK_MESSAGE message;
    if (g_AreaFlag.check(0x39d)) {
        message.message = 0xc9df0;
        message.count = 2;
    } else {
        message.message = 0xc9deb;
        message.count = 2;
    }
    unsigned char* numerator = &status::g_DreamStatus.oldNumerator_;
    int denominator;
    int count;
    count = *numerator;
    denominator = status::g_DreamStatus.surechigaiSendCount_;
    if (count == 0) {
        int min = denominator * 10 / 100;
        int range = denominator * 30 / 100 - min;
        if (range > 0) {
            count = min + DssRand::rand(range);
        }
        if (count == 0) {
            count = 1;
        }
        *numerator = count;
        status::g_DreamStatus.setOldDenominator(denominator);
    }
    TextAPI::setMACRO0(0x11f, 0xf0000000, count);
    TextAPI::setMACRO0(0x11e, 0xf0000000, denominator);
    gCmdSpeakToPlayerWaitClosing.initialize((char*)&message);
}

void CmdMessageNewDreamJudge::execute()
{
    ScriptCommand* command = &gCmdSpeakToPlayerWaitClosing;
    command->execute();
}

int CmdMessageNewDreamJudge::isEnd()
{
    return gCmdSpeakToPlayerWaitClosing.isEnd();
}

CmdMessageNewDreamJudge gCmdMessageNewDreamJudge;

bool cmdSetMacroRemainder()
{
    TextAPI::setMACRO0(0x122, 0xf0000000, 3 - status::g_DreamStatus.surechigaiCount_);
    return true;
}

bool cmdSetMacroOldDenominator()
{
    TextAPI::setMACRO0(0x120, 0xf0000000, status::g_DreamStatus.oldDenominator_);
    return true;
}

bool cmdSetMacroOldNumerator()
{
    TextAPI::setMACRO0(0x121, 0xf0000000, status::g_DreamStatus.oldNumerator_);
    return true;
}

void ScriptSurechigaiCommand_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
