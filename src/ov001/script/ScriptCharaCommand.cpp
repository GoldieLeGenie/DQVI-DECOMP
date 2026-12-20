#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it only takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptCharaCommand.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/cmn/SaveScriptManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownExtraCollManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownSystem.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_CHARACTER_MOVE_PARTY_DQ6 {
    int frame;
    unsigned int mode;
};

struct PARAM_CHARACTER_MOVE2_PARTY_DQ6 {
    unsigned int rate;
    unsigned int mode;
};

struct PARAM_CHARACTER_MOVE_PLAYER_DQ6 {
    unsigned int direction;
    int adjust;
    unsigned int frame;                 // rate for CharacterMove2ToPlayer
    unsigned int mode;
};

struct PARAM_CHARA_MOVE_LINE_TO_PLAYER_DQ6 {
    unsigned int line;
    int offset;
    unsigned int rate;
};

struct PARAM_CHARACTER_ACTION_GAZE_DQ6 {
    int frame;
};

struct PARAM_SET_PASSIVE_CHARA_COLL_DQ6 {
    long minX;
    long minZ;
    long maxX;
    long maxZ;
};

struct PARAM_FLAG_DQ6 {
    unsigned int type;
    unsigned int flag;
};

struct PARAM_CHARACTER_NORMAL_JUMP_DQ6 {
    int endX;
    int endY;
    int endZ;
    int frame;
};

struct PARAM_SET_CHARA_MOTION2_DQ6 {
    int motion;
    unsigned int flag;
};

struct PARAM_SET_CHARA_SYNCHRO_DQ6 {
    int pairObject;
    unsigned int flag;
};

struct PARAM_FADEIN_CHARACTER_DQ6 {
    unsigned int pattern;
    int frame;
};

struct PARAM_CHARACTER_RGB_ANIM2_DQ6 {
    int r;
    int g;
    int b;
    int frame;
    unsigned int flag;
};

struct PARAM_SET_CHARACTER_HUE_DQ6 {
    unsigned int type;
    unsigned int frame;
};

struct PARAM_BTL_RETURN_PROCESS {
    unsigned int flag;
    int script;
};

struct PARAM_SET_CHARACTER_FRAME {
    int object;
    int frame;
};

struct PARAM_MOVE_UPDOWN_CHARACTER {
    int object;
    int x;
    int y;
    int z;
    int frame;
    unsigned int mode;                  // 0: cancel
};

struct PARAM_ROTATION_CHARACTER {
    int object;
    int degree;
    unsigned int mode;                  // 0: cancel
};

struct PARAM_SSA_SYNCHRO_WAIT {
    int object;
    int frame;
    int offset;
};

struct PARAM_SSA_SYNCHRO_NULL {
    int nullNo;
    int nullIndex;
    int frame;
    int target;
};

struct PARAM_STOP_UPDOWN_CHARACTER {
    int object;
    unsigned int mode;
    unsigned int flag;
};

struct PARAM_SET_CHARACTER_NEAR_DISPLAY {
    unsigned int flag;
    long offset;
};

struct PARAM_CHARACTER_MOVE_ROAM_DQ6 {
    int startX;
    int startZ;
    int endX;
    int endZ;
    unsigned int rate;
};

struct PARAM_COPY_STANDBY_PARTY_FOR_ARENA {
    int object[3];
};

struct PARAM_CHARACTER_MOVE_TO_DQ6 {
    int endX;
    int endY;
    int endZ;
    int frame;                          // rate for CharacterMove2To
    unsigned int absFlag;
};

struct PARAM_CHARACTER_ACTION_TREMBLE_DQ6 {
    int frame;
    int direction;
    int mode;
    int sycle;
};

struct PARAM_SET_CHARA_ROT_DQ6 {
    int frame;
    int idx;
    int rotFlag;
    unsigned int endFlag;
};

struct PARAM_CHARACTER_LINE_MOVE_DQ6 {
    unsigned int axis;
    unsigned int absFlag;
    int value;
    int frame;                          // rate for Cmd_chara_line_move2
};


inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

inline void TownCharacterManager::setSimpleRot(int index, short idx, int frame, int mode)
{
    getCharacterData(index).setSimpleRot(idx, frame, mode);
}

inline void TownCharacterManager::setJumpMove(int index, dss::Fix32Vector3& target, int frame)
{
    getCharacterData(index).setJumpMove(target, frame);
}

inline void TownCharacterManager::setMotion(int index, int motion, int flag)
{
    getCharacterData(index).setMotion(motion, flag);
}

inline void TownCharacterManager::setSynchronous(int index, int flag, int no)
{
    getCharacterData(index).setSynchronous(flag, no);
}

inline void TownCharacterManager::setMotionLock(int index, int flag)
{
    getCharacterData(index).setMotionLock(flag);
}

inline void TownCharacterManager::setFadeType(int index, int type, int frame)
{
    getCharacterData(index).setFadeType(type, frame);
}

inline void TownCharacterManager::setRiseup(int index, twn::TOWN_SCRIPT_DATA data)
{
    getCharacterData(index).setRiseup(data);
}

inline void TownCharacterManager::setScale(int index, dss::Fix32 scale)
{
    getCharacterData(index).twn::TownCharacterBase::setScale(scale);
}

inline void TownCharacterManager::setCurrentFrame(int index, int frame)
{
    getCharacterData(index).setCurrentFrame(frame);
}

inline void TownCharacterManager::setUpAndDown(int index, dss::Fix32Vector3& offset, int frame)
{
    getCharacterData(index).setUpAndDown(offset, frame);
}

inline dss::Fix32Vector3 TownCharacterManager::getNullPosition(int index, int nullIndex, int no)
{
    return getCharacterData(index).getNullPosition(nullIndex, no);
}

inline void TownCharacterManager::setStopUpAndDown(int index, int flag)
{
    getCharacterData(index).setStopUpAndDown(flag);
}

inline void TownCharacterManager::start2DDraw(int index, int flag)
{
    getCharacterData(index).start2DDraw(flag);
}

inline void TownCharacterManager::setHueChange(int index, int type, int frame)
{
    getCharacterData(index).setHueChange((unsigned char)type, (unsigned short)frame);
}

inline void TownCharacterManager::setEnableLockWait(int index, int frame)
{
    getCharacterData(index).setEnableLockWait(frame);
}

inline void TownCharacterManager::setRotFrame(int index, int frame, short idx, int flag, int typeA)
{
    getCharacterData(index).setRotFrame(frame, idx, flag, typeA);
}

inline void TownCharacterManager::setSwingRound(int index, int flag)
{
    getCharacterData(index).setSwingRound(flag);
}

inline void TownCharacterManager::setMoveArea(int index, dss::Fix32Vector3 start, dss::Fix32Vector3 end, dss::Fix32 speed)
{
    getCharacterData(index).setMoveArea(start, end, speed);
}

// DQ VI TownCharacterBase: the save script of the character at 0xF3
inline int getSaveScript(twn::TownCharacterBase& chara)
{
    return *((char*)&chara + 0xF3);
}

// DQ VI TownPlayerManager layout
inline cmn::PlayerManager& getBase(twn::TownPlayerManager& manager)
{
    return manager;
}

inline cmn::PartyMoveAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x1A34);
}

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

inline int twn::TownSystemScript::isTriggerOk()
{
    return trigger_;
}

inline void twn::TownSystemScript::setTriggerFlag(bool flag)
{
    trigger_ = flag;
}

void CharacterMoveToParty::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_PARTY_DQ6* param = (PARAM_CHARACTER_MOVE_PARTY_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    data.num[0] = script::ScriptTypesUtility::scriptMoveTypeToProgramMoveType(param->mode);
    data.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int drawCount = getBase(twn::TownPlayerManager::getSingleton()).getPartyDrawCount();
    data.node[1] = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(drawCount);
    data.frame = param->frame;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(data);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setMoveToParty();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
}

void CharacterMoveToParty::execute()
{
}

int CharacterMoveToParty::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMoveToParty g_CharacterMoveToParty;

void CharacterMove2ToParty::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE2_PARTY_DQ6* param = (PARAM_CHARACTER_MOVE2_PARTY_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    data.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int drawCount = getBase(twn::TownPlayerManager::getSingleton()).getPartyDrawCount();
    data.node[1] = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(drawCount);
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->rate);
    data.frame = twn::TownActionCalculate::getMoveFrame(data.node[0], data.node[1], speed);
    data.num[0] = script::ScriptTypesUtility::scriptMoveTypeToProgramMoveType(param->mode);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(data);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setMoveToParty();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
}

void CharacterMove2ToParty::execute()
{
}

int CharacterMove2ToParty::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMove2ToParty g_CharacterMove2ToParty;

void CharacterMove2ToPlayer::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_PLAYER_DQ6* param = (PARAM_CHARACTER_MOVE_PLAYER_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    data.num[0] = script::ScriptTypesUtility::scriptMoveTypeToProgramMoveType(param->mode);
    data.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    data.node[1] = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    unsigned char dir = script::ScriptTypesUtility::typeToDirection(param->direction);
    dss::Fix32Vector3 vec = twn::TownActionCalculate::getParamVec(dir);
    dss::Fix32 rate;
    rate.value = param->adjust;
    data.node[1] += vec * rate;
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->frame);
    data.frame = twn::TownActionCalculate::getMoveFrame(data.node[0], data.node[1], speed);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(data);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setMoveToParty();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
}

void CharacterMove2ToPlayer::execute()
{
}

int CharacterMove2ToPlayer::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMove2ToPlayer g_CharacterMove2ToPlayer;

void CharacterMoveToPlayer::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_PLAYER_DQ6* param = (PARAM_CHARACTER_MOVE_PLAYER_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    data.num[0] = script::ScriptTypesUtility::scriptMoveTypeToProgramMoveType(param->mode);
    data.node[0] = TownCharacterManager::getSingleton()->getPosition(ctrl);
    data.node[1] = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    unsigned char dir = script::ScriptTypesUtility::typeToDirection(param->direction);
    dss::Fix32Vector3 vec = twn::TownActionCalculate::getParamVec(dir);
    dss::Fix32 rate;
    rate.value = param->adjust;
    data.node[1] += vec * rate;
    data.frame = param->frame;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(data);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setMoveToParty();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
}

void CharacterMoveToPlayer::execute()
{
}

int CharacterMoveToPlayer::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMoveToPlayer g_CharacterMoveToPlayer;

void Cmd_chara_move_line_to_player::initialize(char* scriptParam)
{
    PARAM_CHARA_MOVE_LINE_TO_PLAYER_DQ6* param = (PARAM_CHARA_MOVE_LINE_TO_PLAYER_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 end = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    end.vy = start.vy;
    dss::Fix32Vector3 vec = end - start;
    if (param->line == 0) {
        if (vec.vx < dss::Fix32(0L)) {
            end.vx.value += param->offset;
        } else {
            end.vx.value -= param->offset;
        }
        end.vz = start.vz;
    } else {
        if (vec.vz < dss::Fix32(0L)) {
            end.vz.value += param->offset;
        } else {
            end.vz.value -= param->offset;
        }
        end.vx = start.vx;
    }
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = start;
    scriptData.node[1] = end;
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->rate);
    scriptData.frame = twn::TownActionCalculate::getMoveFrame(scriptData.node[0], scriptData.node[1], speed);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(scriptData);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
}

int Cmd_chara_move_line_to_player::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

Cmd_chara_move_line_to_player gCmd_chara_move_line_to_player;

void CharacterActionGaze::initialize(char* scriptParam)
{
    PARAM_CHARACTER_ACTION_GAZE_DQ6* param = (PARAM_CHARACTER_ACTION_GAZE_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 vec = getBase(twn::TownPlayerManager::getSingleton()).getPosition() - TownCharacterManager::getSingleton()->getPosition(ctrl);
    short idx = TownCharacterManager::getSingleton()->getDirection(ctrl);
    twn::TownActionCalculate::getIdxByVec(idx, vec);
    TownCharacterManager::getSingleton()->setSimpleRot(ctrl, idx, param->frame, 0);
}

int CharacterActionGaze::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isRotEnd() != false) {
        return true;
    }
    return false;
}

CharacterActionGaze g_CharacterActionGaze;

bool cmd_set_chara_coll(void* scriptParam)
{
    PARAM_SET_PASSIVE_CHARA_COLL_DQ6* param = (PARAM_SET_PASSIVE_CHARA_COLL_DQ6*)scriptParam;
    dss::Fix32 a(param->minX);
    dss::Fix32 b(param->maxX);
    dss::Fix32 c(param->minZ);
    dss::Fix32 d(param->maxZ);
    twn::TownExtraCollManager::getSingleton().setCheckArea(a, b, c, d);
    return true;
}

void CharacterActionMiniJump::initialize(char* scriptParam)
{
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    TownCharacterManager::getSingleton()->setJumpMove(ctrl, pos, 0x10);
}

int CharacterActionMiniJump::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->getCharacterData(ctrl).isJumpEnd();
}

CharacterActionMiniJump gCharacterActionMiniJump;

bool cmdCharacterActionDisplay(void* scriptParam)
{
    PARAM_FLAG_DQ6* param = (PARAM_FLAG_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    switch (param->type) {
        case 0:
            manager->setDisplay(ctrl, param->flag);
            break;
        case 1:
            manager->setShadow(ctrl, param->flag);
            break;
        case 2:
            manager->getCharacterData(ctrl).twn::TownCharacterBase::setShadowOnly(param->flag);
            break;
    }
    return true;
}

bool cmdSetCharacterCollision(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setCollFlag(ctrl, *param);
    return true;
}

bool cmd_character_move_random(void* scriptParam)
{
    return false;
}

bool cmd_character_move_passive()
{
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(manager->getCharacterData(ctrl));
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
    }
    manager->loadSaveScriptPos(ctrl, save);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setMovePassive();
    return true;
}

void CharacterActionNormalJump::initialize(char* scriptParam)
{
    PARAM_CHARACTER_NORMAL_JUMP_DQ6* param = (PARAM_CHARACTER_NORMAL_JUMP_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos;
    pos.vx.value = param->endX;
    pos.vy.value = param->endY;
    pos.vz.value = param->endZ;
    TownCharacterManager::getSingleton()->setJumpMove(ctrl, pos, param->frame);
}

int CharacterActionNormalJump::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->getCharacterData(ctrl).isJumpEnd();
}

CharacterActionNormalJump gCharacterActionNormalJump;

bool cmd_set_chara_motion2(void* scriptParam)
{
    PARAM_SET_CHARA_MOTION2_DQ6* param = (PARAM_SET_CHARA_MOTION2_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setMotion(ctrl, param->motion, param->flag);
    return true;
}

bool cmd_set_chara_synchro(void* scriptParam)
{
    PARAM_SET_CHARA_SYNCHRO_DQ6* param = (PARAM_SET_CHARA_SYNCHRO_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int pair = getPlacementCtrlId(param->pairObject);
    TownCharacterManager::getSingleton()->setSynchronous(ctrl, param->flag, pair);
    TownCharacterManager::getSingleton()->setSynchronous(pair, param->flag, ctrl);
    return true;
}

bool cmd_set_chara_mortion_lock(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setMotionLock(ctrl, *param);
    return true;
}

void FadeinCharacter::initialize(char* scriptParam)
{
    PARAM_FADEIN_CHARACTER_DQ6* param = (PARAM_FADEIN_CHARACTER_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int type = 0;
    switch (param->pattern) {
        case 0:
            type = 1;
            break;
        case 1:
            type = 2;
            break;
        case 2:
            type = 3;
            break;
        case 3:
            type = 4;
            break;
    }
    TownCharacterManager::getSingleton()->setFadeType(ctrl, type, param->frame);
}

int FadeinCharacter::isEnd()
{
    int ctrl = getPlacementCtrlId();
    return TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndFade();
}

FadeinCharacter gFadeinCharacter;

bool cmd_chara_alpha(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setAlpha(ctrl, *param);
    return true;
}

void CharacterRiseup::initialize(char* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.num[0] = *param;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setRiseup(ctrl, scriptData);
}

void CharacterRiseup::execute()
{
}

int CharacterRiseup::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isRiseupEnd() != false) {
        return true;
    }
    return false;
}

CharacterRiseup g_CharacterRiseup;

void Cmd_character_rgb_anim2::initialize(char* scriptParam)
{
    PARAM_CHARACTER_RGB_ANIM2_DQ6* param = (PARAM_CHARACTER_RGB_ANIM2_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 rgb;
    rgb.vx.value = param->r;
    rgb.vy.value = param->g;
    rgb.vz.value = param->b;
    int frame = param->frame;
    dss::Fix32Vector3 rate = rgb;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).twn::TownCharacterBase::setChangePaletteRate(rate, frame);
    endFlag_ = param->flag;
}

int Cmd_character_rgb_anim2::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (endFlag_ == 1) {
        return true;
    }
    return TownCharacterManager::getSingleton()->getCharacterData(ctrl).twn::TownCharacterBase::isEndPalletRate();
}

Cmd_character_rgb_anim2 gCmd_character_rgb_anim2;

bool cmd_copy_party_chara(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    dss::Fix32Vector3 pos(0, 0, 0);
    short dirIdx = 0;
    int charaNo = 0;
    int ctrl = getPlacementCtrlId();
    if (twn::TownPlayerManager::getSingleton().getPlayerCopyInfo(*param, pos, dirIdx, charaNo) == true) {
        TownCharacterManager::getSingleton()->setCopyPlayerChara(ctrl, pos, dirIdx, charaNo);
    }
    return true;
}

void CharacterHueChange::initialize(char* scriptParam)
{
    PARAM_SET_CHARACTER_HUE_DQ6* param = (PARAM_SET_CHARACTER_HUE_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int type = param->type + 1;
    TownCharacterManager::getSingleton()->setHueChange(ctrl, type, param->frame);
}

int CharacterHueChange::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).twn::TownCharacterBase::isHueChange() != false) {
        return true;
    }
    return false;
}

CharacterHueChange g_CharacterHueChange;

bool cmdSetCharacterScale(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32 data;
    data.value = *param;
    TownCharacterManager::getSingleton()->setScale(ctrl, data);
    return true;
}

bool cmdBtlReturnProcess(void* scriptParam)
{
    PARAM_BTL_RETURN_PROCESS* param = (PARAM_BTL_RETURN_PROCESS*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (param->flag != 0) {
        TownCharacterManager::getSingleton()->setSaveScript(ctrl, param->script);
    } else {
        TownCharacterManager::getSingleton()->resetSaveScript(ctrl);
    }
    return true;
}

bool cmdSetCharacterFrame(void* scriptParam)
{
    PARAM_SET_CHARACTER_FRAME* param = (PARAM_SET_CHARACTER_FRAME*)scriptParam;
    int ctrl = getPlacementCtrlId(param->object);
    TownCharacterManager::getSingleton()->setCurrentFrame(ctrl, param->frame);
    return true;
}

bool cmdMoveUpdownCharacter(void* scriptParam)
{
    PARAM_MOVE_UPDOWN_CHARACTER* param = (PARAM_MOVE_UPDOWN_CHARACTER*)scriptParam;
    switch (param->mode) {
        case 0: {
            int ctrl = getPlacementCtrlId(param->object);
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).cancelUpAndDown();
            break;
        }
        case 1: {
            dss::Fix32Vector3 offset;
            offset.vx.value = param->x;
            offset.vy.value = param->y;
            offset.vz.value = param->z;
            int ctrl = getPlacementCtrlId();
            TownCharacterManager::getSingleton()->setUpAndDown(ctrl, offset, param->frame);
            break;
        }
    }
    return true;
}

bool cmdRotationCharacter(void* scriptParam)
{
    PARAM_ROTATION_CHARACTER* param = (PARAM_ROTATION_CHARACTER*)scriptParam;
    switch (param->mode) {
        case 0: {
            int ctrl = getPlacementCtrlId(param->object);
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).cancelEndlessRot();
            break;
        }
        case 1: {
            dss::Fix32 degree;
            degree.value = param->degree;
            int ctrl = getPlacementCtrlId();
            short idx = degreeToAngle(degree);
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).setEndlessRot(idx);
            break;
        }
    }
    return true;
}

void CmdSsaSynchroWait::initialize(char* scriptParam)
{
    PARAM_SSA_SYNCHRO_WAIT* param = (PARAM_SSA_SYNCHRO_WAIT*)scriptParam;
    int ctrl = getPlacementCtrlId(param->object);
    int max = TownCharacterManager::getSingleton()->getCharacterData(ctrl).getMaxFrame();
    int target;
    if (param->offset / 2 > param->frame) {
        target = max - (param->offset / 2 - param->frame) % max;
    } else {
        target = param->frame - param->offset / 2;
    }
    int current = TownCharacterManager::getSingleton()->getCharacterData(ctrl).getCurrentFrame();
    if (current > target) {
        counter_ = max - (current - target);
    } else {
        counter_ = target - current;
    }
    counter_ *= 2;
}

void CmdSsaSynchroWait::execute()
{
    counter_--;
}

int CmdSsaSynchroWait::isEnd()
{
    if (counter_ <= 0) {
        return true;
    }
    return false;
}

CmdSsaSynchroWait gCmdSsaSynchroWait;

void CmdSsaSynchroNull::initialize(char* scriptParam)
{
    PARAM_SSA_SYNCHRO_NULL* param = (PARAM_SSA_SYNCHRO_NULL*)scriptParam;
    ctrl_ = getPlacementCtrlId();
    nullIndex_ = param->nullIndex;
    nullNo_ = param->nullNo;
    frame_ = param->frame;
    target_ = getPlacementCtrlId(param->target);
}

void CmdSsaSynchroNull::execute()
{
    dss::Fix32Vector3 pos;
    pos = TownCharacterManager::getSingleton()->getNullPosition(target_, nullIndex_, nullNo_);
    TownCharacterManager::getSingleton()->setPosition(ctrl_, pos);
    frame_--;
}

int CmdSsaSynchroNull::isEnd()
{
    if (frame_ == 0) {
        return true;
    }
    return false;
}

CmdSsaSynchroNull gCmdSsaSynchroNull;

bool cmdStopUpdownCharacter(void* scriptParam)
{
    PARAM_STOP_UPDOWN_CHARACTER* param = (PARAM_STOP_UPDOWN_CHARACTER*)scriptParam;
    switch (param->mode) {
        case 0: {
            int ctrl = getPlacementCtrlId(param->object);
            TownCharacterManager::getSingleton()->setStopUpAndDown(ctrl, param->flag);
            break;
        }
        case 1: {
            int ctrl = getPlacementCtrlId(param->object);
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).setEndUpAndDownThisCycle();
            break;
        }
    }
    return true;
}

void CmdSsaAs2d::initialize(char* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    ctrl_ = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setDisplay(ctrl_, false);
    TownCharacterManager::getSingleton()->start2DDraw(ctrl_, *param);
}

int CmdSsaAs2d::isEnd()
{
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl_).twn::TownCharacterBase::isMotion() != false) {
        return true;
    }
    return false;
}

CmdSsaAs2d gCmdSsaAs2d;

bool cmdCharacterBoxtest(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (*param != 0) {
        TownCharacterManager::getSingleton()->getCharacterData(ctrl).setBoxTestOff(false);
    } else {
        TownCharacterManager::getSingleton()->getCharacterData(ctrl).setBoxTestOff(true);
    }
    return true;
}

static int s_nearDisplay;
static dss::Fix32 s_nearBodyOffset(0L);

inline dss::Fix32 getNearBodyOffset()
{
    return DisplayCharacter::nearBodyOffset_;
}

inline void setNearBodyOffset(dss::Fix32 offset)
{
    DisplayCharacter::nearBodyOffset_ = offset;
}

bool cmdSetCharacterNearDisplay(void* scriptParam)
{
    PARAM_SET_CHARACTER_NEAR_DISPLAY* param = (PARAM_SET_CHARACTER_NEAR_DISPLAY*)scriptParam;
    if (param->flag != 0) {
        s_nearDisplay = true;
        s_nearBodyOffset = getNearBodyOffset();
        dss::Fix32 offset(param->offset);
        offset.value /= 0x1000;
        setNearBodyOffset(offset);
    } else {
        s_nearDisplay = false;
        setNearBodyOffset(s_nearBodyOffset);
    }
    return true;
}

bool cmdSetCharacterHueInit(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int type = *param + 1;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).allHueChange(type);
    return true;
}

bool cmd_is_talked_at_shop(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->isTalked(ctrl) == true) {
        bool counter = TownCharacterManager::getSingleton()->getCharacterData(ctrl).getCounterTalk();
        switch (*param) {
            case 0:
                return true;
            case 1:
                return counter;
            case 2:
                if (counter == false) {
                    return true;
                }
                return false;
        }
    }
    return false;
}

bool cmd_character_swing_round(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setSwingRound(ctrl, *param);
    return true;
}

bool cmdCharacterMoveRoam(void* scriptParam)
{
    PARAM_CHARACTER_MOVE_ROAM_DQ6* param = (PARAM_CHARACTER_MOVE_ROAM_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start;
    start.vx.value = param->startX;
    start.vy.value = 0;
    start.vz.value = param->startZ;
    dss::Fix32Vector3 end;
    end.vx.value = param->endX;
    end.vy.value = 0;
    end.vz.value = param->endZ;
    dss::Fix32 speed;
    speed.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->rate);
    speed *= TownCharacterManager::defaultSpeed;
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    int save = *((char*)manager + ctrl * 0x108 + 0xF7);
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
    }
    manager->setMoveArea(ctrl, start, end, speed);
    manager->loadSaveScriptPos(ctrl, save);
    return true;
}

bool cmdSetCharacterPosition(void* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    TownCharacterManager::getSingleton()->setPosition(ctrl, pos);
    return true;
}

bool cmdSetCharacterDirection(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int dir = script::ScriptTypesUtility::scriptDirToProgramDir(*param);
    TownCharacterManager::getSingleton()->setRotate(ctrl, dir);
    return true;
}

bool Cmd_chara_start_action(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setPersonalEventLock(false);
    if (*param == 1) {
        TownCharacterManager::getSingleton()->setAnimation(ctrl, 1);
    }
    return true;
}

bool cmd_character_set_coll_stage(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    char collFlag = 0;
    if (param[0] == 1) {
        collFlag |= 2;
    }
    if (param[1] == 1) {
        collFlag |= 1;
    }
    if (param[2] == 1) {
        collFlag |= 4;
    }
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setStageColl(collFlag);
    return true;
}

bool cmd_character_pose_change(void* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPosing(ctrl, *param);
    return true;
}

bool cmd_is_character_direction(void* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    short idx = TownCharacterManager::getSingleton()->getDirection(ctrl);
    return cmn::CommonCalculate::isDirScriptParam4(*param, idx);
}

bool cmd_is_character_front(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 targetPos = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 dir;
    short idx = TownCharacterManager::getSingleton()->getDirection(ctrl);
    twn::TownActionCalculate::getDirByIdx(idx, dir);
    if (dir * (targetPos - pos) >= dss::Fix32(0L)) {
        if (*param == 1) {
            return true;
        }
    } else {
        if (*param == 0) {
            return true;
        }
    }
    return false;
}

bool cmd_is_trigger_distance(void* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos1 = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    dss::Fix32Vector3 pos2 = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32 distance;
    distance.value = *param;
    distance *= distance;
    if (twn::TownSystem::getSingleton().getScriptSystem().isTriggerOk() == true) {
        if (pos1.lengthsq(pos2) <= distance) {
            twn::TownSystem::getSingleton().getScriptSystem().setTriggerFlag(false);
            return true;
        }
    }
    return false;
}

bool cmd_chara_voice(void* scriptParam)
{
    int* param = (int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    int voice = script::ScriptTypesUtility::getScriptVoice(*param);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setVoice(voice);
    return true;
}

bool cmdCopyStandbyPartyForArena(void* scriptParam)
{
    PARAM_COPY_STANDBY_PARTY_FOR_ARENA* param = (PARAM_COPY_STANDBY_PARTY_FOR_ARENA*)scriptParam;
    int object[3];
    object[0] = param->object[0];
    object[1] = param->object[1];
    object[2] = param->object[2];
    for (int i = 0; i < 3; i++) {
        int draw = status::g_SlimeArenaData.getPartyDraw(i);
        if (draw == -1) {
            TownCharacterManager::getSingleton()->setAlpha(getPlacementCtrlId(object[i]), 0);
        } else {
            TownCharacterManager::getSingleton()->setPosing(getPlacementCtrlId(object[i]), draw);
        }
    }
    return true;
}

bool cmdPartyCheckWall()
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 playerPos;
    int ctrl = getPlacementCtrlId();
    pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    playerPos = getBase(twn::TownPlayerManager::getSingleton()).getPosition();
    int count = twn::TownStageManager::getSingleton()->checkCrossNum(pos, playerPos, false);
    if (count == 0) {
        return true;
    }
    if (count >= 2) {
        return false;
    }
    return true;
}

void CharacterMoveTo::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_TO_DQ6* param = (PARAM_CHARACTER_MOVE_TO_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    data.frame = param->frame;
    data.node[0] = manager->getPosition(ctrl);
    data.node[1].vx.value = param->endX;
    data.node[1].vy.value = param->endY;
    data.node[1].vz.value = param->endZ;
    data.num[3] = param->absFlag;
    if (param->absFlag == 1) {
        data.node[1] += data.node[0];
    }
    unsigned char save = *((unsigned char*)manager + ctrl * 0x108 + 0xF7);
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
        if (cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
            manager->setPosition(ctrl, data.node[1]);
            short idx;
            dss::Fix32Vector3 vec = data.node[1] - data.node[0];
            twn::TownActionCalculate::getIdxByVec(idx, vec);
            manager->setRotate(ctrl, idx);
            return;
        }
    }
    manager->getCharacterData(ctrl).setScriptData(data);
    manager->getCharacterData(ctrl).setSimpleMove();
    manager->loadSaveScriptPos(ctrl, save);
}

void CharacterMoveTo::execute()
{
}

int CharacterMoveTo::isEnd()
{
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0 && cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
        return true;
    }
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMoveTo g_CharacterMoveTo;

void CharacterMove2To::initialize(char* scriptParam)
{
    PARAM_CHARACTER_MOVE_TO_DQ6* param = (PARAM_CHARACTER_MOVE_TO_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    twn::TOWN_SCRIPT_DATA data;
    dss::memset(&data, 0, sizeof(data));
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    data.node[0] = manager->getPosition(ctrl);
    data.node[1].vx.value = param->endX;
    data.node[1].vy.value = param->endY;
    data.node[1].vz.value = param->endZ;
    data.num[3] = param->absFlag;
    if (param->absFlag == 1) {
        data.node[1] += data.node[0];
    }
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->frame);
    data.frame = twn::TownActionCalculate::getMoveFrame(data.node[0], data.node[1], speed);
    int save = *((char*)manager + ctrl * 0x108 + 0xF7);
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
        if (cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
            manager->setPosition(ctrl, data.node[1]);
            short idx;
            dss::Fix32Vector3 vec = data.node[1] - data.node[0];
            twn::TownActionCalculate::getIdxByVec(idx, vec);
            manager->setRotate(ctrl, idx);
            return;
        }
    }
    manager->getCharacterData(ctrl).setScriptData(data);
    manager->getCharacterData(ctrl).setSimpleMove();
    manager->loadSaveScriptPos(ctrl, save);
}

void CharacterMove2To::execute()
{
}

int CharacterMove2To::isEnd()
{
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0 && cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
        return true;
    }
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

CharacterMove2To g_CharacterMove2To;

void CharacterWait::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = *param;
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
        if (cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
            return;
        }
    }
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(scriptData);
    TownCharacterManager::getSingleton()->setEnableLockWait(ctrl, *param);
    TownCharacterManager::getSingleton()->loadSaveScriptPos(ctrl, save);
}

void CharacterWait::execute()
{
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0 && cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
        return;
    }
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).execWait();
}

int CharacterWait::isEnd()
{
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0 && cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
        return true;
    }
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isMoveWaitEnd() != false) {
        return true;
    }
    return false;
}

CharacterWait g_CharacterWait;

void CharacterTremble::initialize(char* scriptParam)
{
    PARAM_CHARACTER_ACTION_TREMBLE_DQ6* param = (PARAM_CHARACTER_ACTION_TREMBLE_DQ6*)scriptParam;
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    scriptData.num[0] = param->direction;
    scriptData.num[1] = param->mode;
    scriptData.num[2] = param->sycle;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(scriptData);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setTremble();
}

void CharacterTremble::execute()
{
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).execTremble();
}

int CharacterTremble::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isTrembleEnd() != false) {
        return true;
    }
    return false;
}

CharacterTremble g_CharacterTremble;

void CharaRot::initialize(char* scriptParam)
{
    PARAM_SET_CHARA_ROT_DQ6* param = (PARAM_SET_CHARA_ROT_DQ6*)scriptParam;
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    int ctrl = getPlacementCtrlId();
    dss::Fix32 idx;
    idx.value = param->idx;
    char save = *((char*)manager + ctrl * 0x108 + 0xF7);
    if (save != 0) {
        cmn::SaveScriptManager::getSingleton()->addCommand(save);
        if (cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
            manager->setRotate(ctrl, degreeToAngle(idx));
            return;
        }
    }
    manager->setRotFrame(ctrl, param->frame, degreeToAngle(idx), param->rotFlag, param->endFlag);
    manager->loadSaveScriptPos(ctrl, save);
}

int CharaRot::isEnd()
{
    int ctrl = getPlacementCtrlId();
    int save = getSaveScript(TownCharacterManager::getSingleton()->getCharacterData(ctrl));
    if (save != 0 && cmn::SaveScriptManager::getSingleton()->isSkipCommand(save) == true) {
        return true;
    }
    return TownCharacterManager::getSingleton()->getCharacterData(ctrl).isRotFrameEnd();
}

CharaRot gCharaRot;

void Cmd_chara_line_move::initialize(char* scriptParam)
{
    PARAM_CHARACTER_LINE_MOVE_DQ6* param = (PARAM_CHARACTER_LINE_MOVE_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.frame = param->frame;
    scriptData.node[0] = start;
    scriptData.node[1] = target;
    scriptData.num[3] = param->absFlag;
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(scriptData);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
}

void Cmd_chara_line_move::execute()
{
}

int Cmd_chara_line_move::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

Cmd_chara_line_move gCmd_chara_line_move;

void Cmd_chara_line_move2::initialize(char* scriptParam)
{
    PARAM_CHARACTER_LINE_MOVE_DQ6* param = (PARAM_CHARACTER_LINE_MOVE_DQ6*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 start = TownCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    twn::TOWN_SCRIPT_DATA scriptData;
    dss::memset(&scriptData, 0, sizeof(scriptData));
    scriptData.node[0] = start;
    scriptData.node[1] = target;
    scriptData.num[3] = param->absFlag;
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->frame);
    scriptData.frame = twn::TownActionCalculate::getMoveFrame(scriptData.node[0], scriptData.node[1], speed);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setScriptData(scriptData);
    TownCharacterManager::getSingleton()->getCharacterData(ctrl).setSimpleMove();
}

void Cmd_chara_line_move2::execute()
{
}

int Cmd_chara_line_move2::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndMoveToPoint() != false) {
        return true;
    }
    return false;
}

Cmd_chara_line_move2 gCmd_chara_line_move2;

bool cmdIsCharacterFrontView(void* scriptParam)
{
    unsigned int* param = (unsigned int*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (*param == 0) {
        if (TownCharacterManager::getSingleton()->checkCalculateScreenPos(ctrl) == false) {
            return true;
        }
        return false;
    }
    return TownCharacterManager::getSingleton()->checkCalculateScreenPos(ctrl);
}

void ScriptCharaCommand_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
