#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops. It only takes part in the ipa ordering of the
// .data/.bss objects.
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptPlayerCommandTown.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StageAttribute.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_SET_PLAYER_POSITION {
    int posX;
    int posY;
    int posZ;
};

struct PARAM_SET_PLAYER_DIRECTION {
    int direction;
};

struct PARAM_PLAYER_ACTION {
    int type;                           // 0: sleep, 1: stepping, 2: wriggle, 3: still, 4: lock the rotation
    int flag;
};

struct PARAM_PARTY_QUIT {
    int objNo;
    int index;
};

struct PARAM_PLAYER_SET_COLL {
    int floorFlag;
    int wallFlag;
};

struct PARAM_IS_PLAYER_DIRECTION {
    int direction;
};

struct PARAM_PLAYER_MOVE_TO {
    int endX;
    int endY;
    int endZ;
    int frame;
    int absFlag;
};

struct PARAM_PLAYER_MOVE2_TO {
    int endX;
    int endY;
    int endZ;
    int speed;
    int absFlag;
};

struct PARAM_PLAYER_ROT {
    int frame;
    int idx;
    int rotFlag;
    int endFlag;
};

struct PARAM_PLAYER_EFFECT_MARK {
    int mark;
    int type;                           // 0: party index (from 1), 1: player index
    unsigned int player;
};

struct PARAM_PLAYER_MOVE_JUMP {
    int endX;
    int endY;
    int endZ;
    int frame;
};

struct PARAM_PLAYER_LINE_MOVE {
    unsigned int axis;
    unsigned int absFlag;
    int value;
    int frame;
};

struct PARAM_PLAYER_WAIT {
    int frame;
};

struct PARAM_SET_PARTY_ORDER {
    int index;
};

struct PARAM_PARTY_MOVE2_FORMATION {
    int frmDir;
    int charaDir;
    int speed;                          // 0: stop, 1: twice, 2: four times
};

struct PARAM_SET_PLAYER_GET_ON_OFF {
    int type;
    int posX;
    int posY;
    int posZ;
};

struct PARAM_SET_COLL_PLAYER_TO_CHARA {
    int flag;
};

struct PARAM_SET_PLAYERPOS_AT_MAPOBJ {
    int uid;
    int offsetX;
    int offsetY;
    int offsetZ;
    int flag;
};

struct PARAM_PARTY_JUMP_BY_PLAYER_NO {
    int playerNo;
};

struct PARAM_CHANGE_PLAYER_DRAW_SELF {
    int flag;
    int draw;
};

struct PARAM_SET_MAPOBJ_POS_TO_PC {
    int flag;
    int uid;
};


inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

// DQ VI TownPlayerManager layout
inline cmn::PlayerManager& getBase(twn::TownPlayerManager& manager)
{
    return manager;
}

inline int getTownActionType(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x15E0);
}

inline twn::TownActionIkada* getTownIkada(twn::TownPlayerManager& manager)
{
    return (twn::TownActionIkada*)((char*)&manager + 0x166C);
}

inline twn::TownPartyDraw* getTownPartyDraw(twn::TownPlayerManager& manager)
{
    return (twn::TownPartyDraw*)((char*)&manager + 0x98);
}

inline twn::TownPartyAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(twn::TownPartyAction*)((char*)&manager + 0x1A34);
}

inline int& getTownRotLock(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1CFC);
}

inline int& getTownScriptRotFlag(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1D04);
}

inline int& getTownScriptPlayer(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1D08);
}

inline int& getTownScriptColl(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1D1C);
}

inline int& getTownMapObjPosToPc(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1D54);
}

inline void setTownSleep(twn::TownPlayerManager& manager, int flag)
{
    getTownPartyDraw(manager)->setSleep(flag);
}

inline void setTownLockRot(twn::TownPlayerManager& manager, int flag)
{
    getTownRotLock(manager) = flag;
}

inline void setTownMapObjPosToPc(twn::TownPlayerManager& manager, int uid)
{
    getTownMapObjPosToPc(manager) = uid;
}

bool cmdSetPlayerPosition(void* scriptParam)
{
    PARAM_SET_PLAYER_POSITION* param = (PARAM_SET_PLAYER_POSITION*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    getBase(twn::TownPlayerManager::getSingleton()).setPosition(pos);
    twn::TownPlayerManager::getSingleton().setPartyToFirst(pos);
    if (getTownActionType(twn::TownPlayerManager::getSingleton()) == 6) {
        getTownIkada(twn::TownPlayerManager::getSingleton())->setIkadaPosition(pos);
    }
    return true;
}

bool cmdSetPlayerDirection(void* scriptParam)
{
    PARAM_SET_PLAYER_DIRECTION* param = (PARAM_SET_PLAYER_DIRECTION*)scriptParam;
    short dir = script::ScriptTypesUtility::scriptDirToProgramDir(param->direction);
    getBase(twn::TownPlayerManager::getSingleton()).setDirection(dir);
    return true;
}

bool cmdSetPartyKeep(void* scriptParam)
{
    return true;
}

bool cmdPlayerActionWriggle(void* scriptParam)
{
    PARAM_PLAYER_ACTION* param = (PARAM_PLAYER_ACTION*)scriptParam;
    switch (param->type) {
    case 0:
        setTownSleep(twn::TownPlayerManager::getSingleton(), param->flag);
        break;
    case 1:
        getTownPartyDraw(twn::TownPlayerManager::getSingleton())->setWriggleCharacter(0);
        getBase(twn::TownPlayerManager::getSingleton()).setAnimation(1);
        break;
    case 2:
        twn::TownPlayerManager::getSingleton().setAnimationOne(1);
        getTownPartyDraw(twn::TownPlayerManager::getSingleton())->setWriggleCharacter(1);
        break;
    case 3:
        getTownPartyDraw(twn::TownPlayerManager::getSingleton())->setWriggleCharacter(0);
        getBase(twn::TownPlayerManager::getSingleton()).setAnimation(0);
        break;
    case 4:
        setTownLockRot(twn::TownPlayerManager::getSingleton(), param->flag);
        break;
    }
    return true;
}

bool cmdCharacterPartyQuit(void* scriptParam)
{
    PARAM_PARTY_QUIT* param = (PARAM_PARTY_QUIT*)scriptParam;
    status::g_Party.setDisplayMode();
    int ctrl = getPlacementCtrlId(param->objNo);
    int memberPos = param->index;
    memberPos = status::g_Party.getSortIndex(memberPos);
    if (memberPos == -1) {
        return true;
    }
    if (status::g_StageAttribute.isCarriageEnter() && status::g_Party.carriage_ && memberPos >= 1) {
        memberPos += 2;
    }
    dss::Fix32Vector3 pos(getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(memberPos));
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    manager->setDisplay(ctrl, true);
    manager->setCollFlag(ctrl, true);
    manager->setPosition(ctrl, pos);
    status::g_Party.setAllPlayerMode();
    status::g_Party.del(status::g_Party.getSortIndex(param->index));
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

bool cmd_player_set_coll(void* scriptParam)
{
    int flag = 0;
    PARAM_PLAYER_SET_COLL* param = (PARAM_PLAYER_SET_COLL*)scriptParam;
    if (param->floorFlag) {
        flag |= 2;
    }
    if (param->wallFlag) {
        flag |= 1;
    }
    getTownScriptColl(twn::TownPlayerManager::getSingleton()) |= flag;
    return true;
}

bool cmd_set_Van_and_Basha(void* scriptParam)
{
    twn::TownPlayerManager::getSingleton().setVanAndBasha();
    return true;
}

bool cmd_is_player_direction(void* scriptParam)
{
    PARAM_IS_PLAYER_DIRECTION* param = (PARAM_IS_PLAYER_DIRECTION*)scriptParam;
    return cmn::CommonCalculate::isDirScriptParam8(param->direction, getBase(twn::TownPlayerManager::getSingleton()).getDirection());
}

void PlayerMoveTo::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE_TO* param = (PARAM_PLAYER_MOVE_TO*)scriptParam;
    dss::Fix32Vector3 endPos;
    dss::Fix32Vector3 playerPos(getBase(twn::TownPlayerManager::getSingleton()).getPosition());
    dss::Fix32Vector3 startPos(playerPos);
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    if (param->absFlag == 1) {
        endPos += playerPos;
    }
    twn::TownPlayerManager::getSingleton().setSimpleMove(startPos, endPos, param->frame);
}

int PlayerMoveTo::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

PlayerMoveTo g_PlayerMoveTo;

void PlayerMove2To::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE2_TO* param = (PARAM_PLAYER_MOVE2_TO*)scriptParam;
    dss::Fix32Vector3 startPos, endPos;
    dss::Fix32Vector3 playerPos(getBase(twn::TownPlayerManager::getSingleton()).getPosition());
    startPos = playerPos;
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    if (param->absFlag == 1) {
        endPos += playerPos;
    }
    dss::Fix32 rate;
    rate.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    twn::TownPlayerManager::getSingleton().setSpeedMove(startPos, endPos, rate);
}

int PlayerMove2To::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

PlayerMove2To g_PlayerMove2To;

void PlayerRot::initialize(char* scriptParam)
{
    PARAM_PLAYER_ROT* param = (PARAM_PLAYER_ROT*)scriptParam;
    dss::Fix32 idx;
    idx.value = param->idx;
    twn::TownPlayerManager::getSingleton().setScriptRot(param->frame, degreeToAngle(idx), param->rotFlag);
    endFlag_ = param->endFlag;
}

int PlayerRot::isEnd()
{
    if (endFlag_ == false) {
        if (getTownScriptRotFlag(twn::TownPlayerManager::getSingleton()) == 0) {
            return true;
        }
        return false;
    }
    return true;
}

PlayerRot gPlayerRot;

void PlayerEffectMark::initialize(char* scriptParam)
{
    PARAM_PLAYER_EFFECT_MARK* param = (PARAM_PLAYER_EFFECT_MARK*)scriptParam;
    status::g_Party.setDisplayMode();
    int index;
    unsigned int player = param->player;
    index = player - 1;
    if (param->type == 0 && player > status::g_Party.getCarriageOutCount()) {
        index = 0;
    }
    if (param->type == 1) {
        index = status::g_Party.getSortIndex(player);
        if (index == -1) {
            index = 0;
        }
    }
    twn::TownPlayerManager::getSingleton().riseupSetParty(param->mark, index);
}

int PlayerEffectMark::isEnd()
{
    return twn::TownPlayerManager::getSingleton().riseupEnd();
}

PlayerEffectMark gPlayerEffectMark;

void PlayerMoveJump::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE_JUMP* param = (PARAM_PLAYER_MOVE_JUMP*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->endX, param->endY, param->endZ);
    twn::TownPlayerManager::getSingleton().setJumpMove(pos, param->frame);
}

int PlayerMoveJump::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

PlayerMoveJump g_PlayerMoveJump;

void PlayerMove2Jump::initialize(char* scriptParam)
{
    PARAM_PLAYER_MOVE2_TO* param = (PARAM_PLAYER_MOVE2_TO*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->endX, param->endY, param->endZ);
    dss::Fix32Vector3 start(getBase(twn::TownPlayerManager::getSingleton()).getPosition());
    dss::Fix32 rate;
    rate.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    dss::Fix32 speed(TownCharacterManager::defaultSpeed * rate);
    int frame = cmn::CommonCalculate::getFrameByVector(start, pos, speed);
    twn::TownPlayerManager::getSingleton().setJumpMove(pos, frame);
}

int PlayerMove2Jump::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

PlayerMove2Jump g_PlayerMove2Jump;

void Cmd_player_line_move::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE* param = (PARAM_PLAYER_LINE_MOVE*)scriptParam;
    dss::Fix32Vector3 start(getBase(twn::TownPlayerManager::getSingleton()).getPosition());
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    twn::TownPlayerManager::getSingleton().setSimpleMove(start, target, param->frame);
}

void Cmd_player_line_move::execute()
{
}

int Cmd_player_line_move::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

Cmd_player_line_move gCmd_player_line_move;

void Cmd_player_line_move2::initialize(char* scriptParam)
{
    PARAM_PLAYER_LINE_MOVE* param = (PARAM_PLAYER_LINE_MOVE*)scriptParam;
    dss::Fix32Vector3 start(getBase(twn::TownPlayerManager::getSingleton()).getPosition());
    dss::Fix32Vector3 target = cmn::CommonCalculate::getAxisMoveTargetByParam(param->axis, param->absFlag, param->value, start);
    dss::Fix32 speed;
    speed.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->frame);
    twn::TownPlayerManager::getSingleton().setSpeedMove(start, target, speed);
}

void Cmd_player_line_move2::execute()
{
}

int Cmd_player_line_move2::isEnd()
{
    if (twn::TownPlayerManager::getSingleton().isFinish()) {
        return true;
    }
    return false;
}

Cmd_player_line_move2 gCmd_player_line_move2;

void PlayerWait::initialize(char* scriptParam)
{
    PARAM_PLAYER_WAIT* param = (PARAM_PLAYER_WAIT*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
}

void PlayerWait::execute()
{
    count_++;
}

int PlayerWait::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

PlayerWait g_PlayerWait;

void PartyOrder::initialize(char* scriptParam)
{
    PARAM_SET_PARTY_ORDER* param = (PARAM_SET_PARTY_ORDER*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int party[4] = {-1};
    for (int i = 0; i < 4; i++) {
        party[i] = -1;
    }
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    party[0] = status::g_Party.getSortIndex(param->index);
    status::g_Party.setMemberShiftMode();
    int tmp = 1;
    for (int i = 0; i < carriageOutCount; i++) {
        if (i != party[0]) {
            party[tmp] = i;
            tmp++;
        }
    }
    change_ = false;
    if (party[0] != 0) {
        change_ = true;
    }
    if (change_) {
        status::g_Party.reorder(party[0], party[1], party[2], party[3]);
        cmn::GameManager::getSingleton().resetParty();
        getBase(twn::TownPlayerManager::getSingleton()).setMoveToFirstFlag();
    }
}

int PartyOrder::isEnd()
{
    if (change_) {
        if (getBase(twn::TownPlayerManager::getSingleton()).getMoveToFirstFlag() == false) {
            return true;
        }
        return false;
    }
    return true;
}

PartyOrder g_PartyOrder;

void PartyMoveOverlap::initialize(char* scriptParam)
{
    getBase(twn::TownPlayerManager::getSingleton()).setMoveToFirstFlag();
}

int PartyMoveOverlap::isEnd()
{
    if (getBase(twn::TownPlayerManager::getSingleton()).getMoveToFirstFlag() == false) {
        return true;
    }
    return false;
}

PartyMoveOverlap g_PartyMoveOverlap;

void PartyMove2Formation::initialize(char* scriptParam)
{
    PARAM_PARTY_MOVE2_FORMATION* param = (PARAM_PARTY_MOVE2_FORMATION*)scriptParam;
    dss::Fix32 speed;
    int frmDir = script::ScriptTypesUtility::typeToDirection(param->frmDir);
    int charaDir = script::ScriptTypesUtility::typeToDirection(param->charaDir);
    switch (param->speed) {
    case 0:
        speed.value = 0;
        break;
    case 1:
        speed.value = 0x2000;
        break;
    case 2:
        speed.value = 0x4000;
        break;
    }
    speed *= TownCharacterManager::defaultSpeed;
    twn::TownPlayerManager::getSingleton().setFormation(frmDir, charaDir, speed);

}

void PartyMove2Formation::execute()
{
}

int PartyMove2Formation::isEnd()
{
    if (getTownPartyMove(twn::TownPlayerManager::getSingleton()).isFormationEnd()) {
        return true;
    }
    return false;
}

PartyMove2Formation g_PartyMove2Formation;

void PlayerActionGetOnOff::initialize(char* scriptParam)
{
    PARAM_SET_PLAYER_GET_ON_OFF* param = (PARAM_SET_PLAYER_GET_ON_OFF*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    switch (param->type) {
    case 0:
        twn::g_TownPlayerActionInfo.ikadaScriptMove_ = 1;
        getTownScriptPlayer(twn::TownPlayerManager::getSingleton()) = true;
        break;
    case 1:
        twn::g_TownPlayerActionInfo.ikadaScriptMove_ = 2;
        twn::g_TownPlayerActionInfo.ikadaScriptTarget_ = pos;
        getTownScriptPlayer(twn::TownPlayerManager::getSingleton()) = true;
        break;
    }
}

void PlayerActionGetOnOff::execute()
{
}

int PlayerActionGetOnOff::isEnd()
{
    if (twn::g_TownPlayerActionInfo.ikadaScriptMove_ == 0) {
        return true;
    }
    return false;
}

PlayerActionGetOnOff g_PlayerActionGetOnOff;

bool cmdSetCollPlayerToChara(void* scriptParam)
{
    PARAM_SET_COLL_PLAYER_TO_CHARA* param = (PARAM_SET_COLL_PLAYER_TO_CHARA*)scriptParam;
    if (param->flag) {
        getTownScriptColl(twn::TownPlayerManager::getSingleton()) |= 4;
    } else {
        getTownScriptColl(twn::TownPlayerManager::getSingleton()) &= ~4;
    }
    return true;
}

bool cmdSetPlayerPosAtMapObj(void* scriptParam)
{
    PARAM_SET_PLAYERPOS_AT_MAPOBJ* param = (PARAM_SET_PLAYERPOS_AT_MAPOBJ*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->offsetX;
    pos.vy.value = param->offsetY;
    pos.vz.value = param->offsetZ;
    twn::TownPlayerManager::getSingleton().setMapObjMove(param->flag, param->uid, pos);
    return true;
}

void PartyJumpByPlayerNo::initialize(char* scriptParam)
{
    PARAM_PARTY_JUMP_BY_PLAYER_NO* param = (PARAM_PARTY_JUMP_BY_PLAYER_NO*)scriptParam;
    status::g_Party.setDisplayMode();
    int index = status::g_Party.getSortIndex(param->playerNo);
    if (index != -1) {
        getTownPartyMove(twn::TownPlayerManager::getSingleton()).setMemberJump(index);
    }
}

void PartyJumpByPlayerNo::execute()
{
}

int PartyJumpByPlayerNo::isEnd()
{
    if (getTownPartyMove(twn::TownPlayerManager::getSingleton()).state_ == 0) {
        return true;
    }
    return false;
}

PartyJumpByPlayerNo g_PartyJumpByPlayerNo;

bool cmdChangePlayerDrawSelf(void* scriptParam)
{
    PARAM_CHANGE_PLAYER_DRAW_SELF* param = (PARAM_CHANGE_PLAYER_DRAW_SELF*)scriptParam;
    if (param->flag) {
        cmn::g_cmnPartyInfo.drawSelfChara_ = param->draw;
    } else {
        cmn::g_cmnPartyInfo.drawSelfChara_ = 0;
    }
    getBase(twn::TownPlayerManager::getSingleton()).resetParty();
    return true;
}

bool cmdSetMapobjPosToPc(void* scriptParam)
{
    PARAM_SET_MAPOBJ_POS_TO_PC* param = (PARAM_SET_MAPOBJ_POS_TO_PC*)scriptParam;
    if (param->flag) {
        setTownMapObjPosToPc(twn::TownPlayerManager::getSingleton(), param->uid);
    } else {
        setTownMapObjPosToPc(twn::TownPlayerManager::getSingleton(), 0);
    }
    return true;
}

bool cmdIsNewChamp()
{
    status::g_Party.setMemberShiftMode();
    int index = status::g_Party.getSortIndex(status::g_SlimeArenaData.championIndex_);
    if (index == -1) {
        return false;
    }
    if (status::g_Party.getPlayerStatus(index).getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (index < status::g_Party.getCarriageOutCount()) {
        return true;
    }
    return false;
}

void ScriptPlayerCommandTown_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
