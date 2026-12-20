#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops. It only takes part in the ipa ordering of the
// six sleep Fix32 (with it the .data order matches the ROM).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptEffectCommandTown.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_SET_EFFECT_CHARACTER {
    unsigned int item;
    int chara;
    int x;
    int y;
    int z;
    int wait;
    int frame;
};

struct PARAM_SET_EFFECT_LINE {
    unsigned int item;
    int type;                           // 0: party index, 1: player index
    int index;
    int x;
    int y;
    int z;
    int wait;
    int frame;
};

struct PARAM_EFFECT_FADE_BY_PLAYER {
    unsigned int item;
    int index;
    int x;
    int y;
    int z;
    int frame;
    int flag;
};

struct PARAM_EFFECT_FADE_BY_PARTY {
    unsigned int item;
    unsigned int index;
    int x;
    int y;
    int z;
    int frame;
    int flag;
};

struct PARAM_EFFECT_FADE_LOOP {
    int on;
    int slot;
    unsigned int item;
    int x;
    int y;
    int z;
    int frame;
};

struct PARAM_MAP_ANIMATION_END {
    int uid;
};

struct PARAM_EVENT_DISPLAY_MASK {
    int mask;
};

struct PARAM_MAP_BLEND_COLOR_INSTANT {
    int r;
    int g;
    int b;
};

// twn::TownStageManager::setTextureEffect (iOS), not named in symbols.txt yet


inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline int twn::TownStageManager::IsCommonAnimationEnd(int uid)
{
    return stage_.IsCommonAnimationEnd(uid);
}

inline cmn::PartyMoveAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x1A34);
}

inline void Riseup_move::execute()
{
}

inline void CmdSetEffectCharacter::terminate()
{
}

inline void CmdSetEffectLine::terminate()
{
}

inline void CmdEffectFadeLoop::terminate()
{
}

void Riseup_move::initialize(char* scriptParam)
{
    PARAM_RISEUP_MOVE* param = (PARAM_RISEUP_MOVE*)scriptParam;
    dss::Fix32Vector3 startPos;
    dss::Fix32Vector3 endPos;
    startPos.vx.value = param->startX;
    startPos.vy.value = param->startY;
    startPos.vz.value = param->startZ;
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    index = twn::TownRiseupManager::getSingleton().setupScript(param->item, startPos, endPos, param->frame);
}

int Riseup_move::isEnd()
{
    return twn::TownRiseupManager::getSingleton().isFinish(index);
}

void CmdSetEffectCharacter::initialize(char* scriptParam)
{
    PARAM_SET_EFFECT_CHARACTER* param = (PARAM_SET_EFFECT_CHARACTER*)scriptParam;
    dss::Fix32Vector3 endPos;
    dss::Fix32Vector3 pos;
    int ctrl = getPlacementCtrlId(param->chara);
    pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    endPos.vx.value = pos.vx.value + param->x;
    endPos.vy.value = pos.vy.value + param->y;
    endPos.vz.value = pos.vz.value + param->z;
    index_ = twn::TownRiseupManager::getSingleton().setupSpriteMove(param->item, endPos, endPos, param->frame, 0);
    wait_ = param->wait;
}

void CmdSetEffectCharacter::execute()
{
}

int CmdSetEffectCharacter::isEnd()
{
    if (wait_) {
        return twn::TownRiseupManager::getSingleton().isFinish(index_);
    }
    return true;
}

void CmdSetEffectLine::initialize(char* scriptParam)
{
    PARAM_SET_EFFECT_LINE* param = (PARAM_SET_EFFECT_LINE*)scriptParam;
    dss::Fix32Vector3 endPos;
    dss::Fix32Vector3 pos;
    int index;
    valid_ = true;
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getPlayerCount();
    switch (param->type) {
    case 0:
        if (param->index >= count) {
            valid_ = false;
        } else if (status::g_Party.isOutsideCarriage(param->index) == true) {
            index = param->index;
        } else {
            valid_ = false;
        }
        break;
    case 1:
        if (param->index >= count) {
            valid_ = false;
        } else if (status::g_Party.isOutsideCarriage(param->index) == true) {
            index = status::g_Party.getSortIndex(param->index);
        } else {
            valid_ = false;
        }
        break;
    }
    if (valid_ == true) {
        pos = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(index);
        endPos.vx.value = pos.vx.value + param->x;
        endPos.vy.value = pos.vy.value + param->y;
        endPos.vz.value = pos.vz.value + param->z;
        index_ = twn::TownRiseupManager::getSingleton().setupSpriteMove(param->item, endPos, endPos, param->frame, 0);
        wait_ = param->wait;
    }
}

void CmdSetEffectLine::execute()
{
}

int CmdSetEffectLine::isEnd()
{
    if (valid_ == true && wait_) {
        return twn::TownRiseupManager::getSingleton().isFinish(index_);
    }
    return true;
}

bool cmdEffectFadeByPlayerIndex(void* scriptParam)
{
    PARAM_EFFECT_FADE_BY_PLAYER* param = (PARAM_EFFECT_FADE_BY_PLAYER*)scriptParam;
    status::g_Party.setPlayerMode();
    if (status::g_Party.getSortIndex(param->index) == -1) {
        return true;
    }
    int count = status::g_Party.getCarriageOutCount();
    if (status::g_Party.getSortIndex(param->index) >= count) {
        return true;
    }
    int index = status::g_Party.getSortIndex(param->index);
    dss::Fix32Vector3 pos(getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(index));
    pos.vx.value += param->x;
    pos.vy.value += param->y;
    pos.vz.value += param->z;
    int item = param->item;
    int frame = param->frame;
    int flag = param->flag;
    twn::TownRiseupManager::getSingleton().setupSpriteFade(item, pos, frame, flag);
    return true;
}

bool cmdEffectFadeByPartyIndex(void* scriptParam)
{
    PARAM_EFFECT_FADE_BY_PARTY* param = (PARAM_EFFECT_FADE_BY_PARTY*)scriptParam;
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCarriageOutCount();
    unsigned int index = param->index;
    if (index >= count) {
        return true;
    }
    dss::Fix32Vector3 pos(getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(index));
    pos.vx.value += param->x;
    pos.vy.value += param->y;
    pos.vz.value += param->z;
    int item = param->item;
    int frame = param->frame;
    int flag = param->flag;
    twn::TownRiseupManager::getSingleton().setupSpriteFade(item, pos, frame, flag);
    return true;
}

bool cmdEffectFadeByCharacter(void* scriptParam)
{
    PARAM_EFFECT_FADE_BY_PLAYER* param = (PARAM_EFFECT_FADE_BY_PLAYER*)scriptParam;
    int ctrl = getPlacementCtrlId(param->index);
    dss::Fix32Vector3 pos(TownCharacterManager::getSingleton()->getPosition(ctrl));
    pos.vx.value += param->x;
    pos.vy.value += param->y;
    pos.vz.value += param->z;
    int item = param->item;
    int frame = param->frame;
    int flag = param->flag;
    twn::TownRiseupManager::getSingleton().setupSpriteFade(item, pos, frame, flag);
    return true;
}

CmdEffectFadeLoop::CmdEffectFadeLoop()
{
    for (int i = 0; i < 32; i++) {
        index_[i] = -1;
    }
}

void CmdEffectFadeLoop::initialize(char* scriptParam)
{
    PARAM_EFFECT_FADE_LOOP* param = (PARAM_EFFECT_FADE_LOOP*)scriptParam;
    int slot = param->slot;
    int item = param->item;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->x;
    pos.vy.value = param->y;
    pos.vz.value = param->z;
    int frame = param->frame;
    if (param->on) {
        index_[slot] = twn::TownRiseupManager::getSingleton().setupSpriteFadeEndless(item, pos, frame, 0);
    } else {
        int index = index_[slot];
        twn::TownRiseupManager::getSingleton().riseup_[index]->startFadeOut(frame);
        index_[slot] = -1;
    }
}

void CmdEffectFadeLoop::execute()
{
}

int CmdEffectFadeLoop::isEnd()
{
    return true;
}

bool cmdIsMapAnimationEnd(void* scriptParam)
{
    PARAM_MAP_ANIMATION_END* param = (PARAM_MAP_ANIMATION_END*)scriptParam;
    int uid = param->uid - 500;
    if (twn::TownStageManager::getSingleton()->IsCommonAnimationEnd(uid)) {
        return true;
    }
    return false;
}

bool cmdEventDisplayMask(void* scriptParam)
{
    PARAM_EVENT_DISPLAY_MASK* param = (PARAM_EVENT_DISPLAY_MASK*)scriptParam;
    twn::TownStageManager::getSingleton()->setTextureEffect(param->mask);
    return true;
}

bool cmdSetMapBlendColorInstant(void* scriptParam)
{
    PARAM_MAP_BLEND_COLOR_INSTANT* param = (PARAM_MAP_BLEND_COLOR_INSTANT*)scriptParam;
    dss::Fix32Vector3 rate;
    rate.set(param->r, param->g, param->b);
    twn::TownStageEffectManager::getSingleton()->setRGBRate(rate, 0);
    return true;
}

Riseup_move gRiseup_move;
CmdSetEffectCharacter gCmdSetEffectCharacter;
CmdSetEffectLine gCmdSetEffectLine;
CmdEffectFadeLoop gCmdEffectFadeLoop;

void ScriptEffectCommandTown_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
