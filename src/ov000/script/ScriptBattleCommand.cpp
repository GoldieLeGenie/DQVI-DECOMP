#pragma ipa file
#include "main/script/ScriptBattleCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/dss/DssUtils.hpp"

// The ScriptSleepOffset.hpp values, defined here with two unreferenced arrays (dropped by the linker) that only
// take part in mwcc's ordering of the .data objects.
static const dss::Fix32 s_sleepBodyOffset(0.27f);
int ScriptBattleCommand_unusedA[4];
static const dss::Fix32 s_sleepHeadOffset(0.173f);
static const dss::Fix32 s_sleepHeight(0.194f);
static const dss::Fix32 s_sleepBodyOffset2(0.254f);
static const dss::Fix32 s_sleepHeadOffset2(0.169f);
static const dss::Fix32 s_sleepHeight2(0.455f);
int ScriptBattleCommand_unusedB[4];
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/BattleScriptManager.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/btl/BattleRoot.hpp"
#include "ov000/btl/BattleTransformManager.hpp"
#include "ov000/btl/MonsterAnimInfo.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "ov018/menu/BattleMenu.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline void status::BattleResult::setPlayerVictory(bool flag)
{
    playerVictory_ = flag;
}

inline void status::BattleResult::setPlayerDemolition(bool flag)
{
    playerDemolition_ = flag;
}

inline void btl::BattleEffectManager::setSpecialTarget(int index, int ctrlId, int anim)
{
    unit_[index].setSpecialTarget(ctrlId, anim);
}

inline void btl::BattleEffectManager::setWaitTime(int index, int frame)
{
    unit_[index].setWaitTime(frame);
}

inline int btl::BattleEffectManager::getHitFrame(int index)
{
    return unit_[index].getHitFrame();
}

inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index) { return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline dq6::level::MonsterAnim* dq6::level::MonsterAnim::getRecord(int index) { return (MonsterAnim*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline void dq6::level::EffectParam::setDisplay(char data)
{
    dummy0 &= ~0xf;
    dummy0 += (char)(data & 0xf);
}
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }
inline void dq6::level::EffectParam::setFrame(unsigned short data) { frame = data; }
inline void dq6::level::EffectParam::setScale(fx32 data) { scale = data; }
inline int dq6::level::MonsterAnim::getDisplay() { return display & 0xF; }

BattleMessage g_BattleMessage;
BattleMessage2 g_BattleMessage2;
BattleTransform g_BattleTransform;
BattleMonsterAction g_BattleMonsterAction;

bool cmdGetBattleTransition(void* scriptParam)
{
    PARAM_GET_BATTLE_TRANSITION* param = (PARAM_GET_BATTLE_TRANSITION*)scriptParam;
    switch (param->status) {
    case 0:
        if (btl::BattleRoot::getSingleton()->isRoundEnd()) {
            return true;
        }
        break;
    case 1:
        if (btl::BattleRoot::getSingleton()->isMenuEnd()) {
            return true;
        }
        break;
    case 2:
        if (btl::BattleRoot::getSingleton()->isBattleStart()) {
            return true;
        }
        break;
    case 3:
        if (btl::BattleRoot::getSingleton()->isEncountMenuEnd()) {
            return true;
        }
        break;
    }
    return false;
}

bool cmdBattleSystemLock(void* scriptParam)
{
    PARAM_BATTLE_SYSTEM_LOCK* param = (PARAM_BATTLE_SYSTEM_LOCK*)scriptParam;
    btl::BattleRoot::getSingleton()->setExecuteStop(param->flag);
    return true;
}

bool cmdBattlePartyAdd(void* scriptParam)
{
    PARAM_BATTLE_PARTY_ADD* param = (PARAM_BATTLE_PARTY_ADD*)scriptParam;
    status::g_Party.add(param->index);
    return true;
}

bool cmdBattlePartyReorder(void* scriptParam)
{
    PARAM_BATTLE_PARTY_REORDER* param = (PARAM_BATTLE_PARTY_REORDER*)scriptParam;
    int ctrl[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        ctrl[i] = -1;
    }
    if (param->member1 != 4) {
        ctrl[0] = param->member1;
    }
    if (param->member2 != 4) {
        ctrl[1] = param->member2;
    }
    if (param->member3 != 4) {
        ctrl[2] = param->member3;
    }
    if (param->member4 != 4) {
        ctrl[3] = param->member4;
    }
    status::g_Party.reorder(ctrl[0], ctrl[1], ctrl[2], ctrl[3]);
    return true;
}

bool cmdBattleEnd(void* scriptParam)
{
    PARAM_BATTLE_END* param = (PARAM_BATTLE_END*)scriptParam;
    btl::BattleRoot::getSingleton()->setBattleEnd();
    switch (param->result) {
    case 0:
        status::g_BattleResult.setPlayerVictory(true);
        status::g_BattleResult.setPlayerDemolition(false);
        break;
    case 1:
        status::g_BattleResult.setPlayerVictory(false);
        status::g_BattleResult.setPlayerDemolition(true);
        break;
    }
    btl::gBattleScriptManager.clear();
    return true;
}

bool cmdIsBattleUseItem(void* scriptParam)
{
    PARAM_IS_BATTLE_USE_ITEM* param = (PARAM_IS_BATTLE_USE_ITEM*)scriptParam;
    return btl::BattleRoot::getSingleton()->isUseItem(param->item);
}

bool cmdSetBattleNpcMonsterIndex(void* scriptParam)
{
    PARAM_SET_BATTLE_NPC_MONSTER_INDEX* param = (PARAM_SET_BATTLE_NPC_MONSTER_INDEX*)scriptParam;
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (param->id == status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            int monsterId = param->monsterId;
            status::g_Party.getPlayerStatus(i).haveMonsterAction_.index_ = monsterId;
            status::g_Party.getPlayerStatus(i).haveMonsterAction_.setupMonster();
            status::g_Party.getPlayerStatus(i).haveBattleStatus_.multi_ = 0;
        }
    }
    return true;
}

bool cmdSetBattleMonsterIndex(void* scriptParam)
{
    PARAM_SET_BATTLE_MONSTER_INDEX* param = (PARAM_SET_BATTLE_MONSTER_INDEX*)scriptParam;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param->id == status::g_Monster.getMonsterStatus(i).characterIndex_) {
            status::g_Monster.getMonsterStatus(i).changeMonsterWithHPMP(param->monsterId);
            break;
        }
    }
    return true;
}

bool cmdSetBattleMonsterAnimationIndex(void* scriptParam)
{
    PARAM_SET_BATTLE_MONSTER_ANIMATION_INDEX* param = (PARAM_SET_BATTLE_MONSTER_ANIMATION_INDEX*)scriptParam;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param->id == status::g_Monster.getMonsterStatus(i).characterIndex_) {
            status::MonsterStatus& monster = status::g_Monster.getMonsterStatus(i);
            btl::BattleMonsterDraw2::getSingleton().startAnimationWithLoop(monster.haveStatusInfo_.drawCtrlId_, param->animId, param->loopFlag);
            break;
        }
    }
    return true;
}

bool cmdSetBattleMonsterLoopAnimationIndex(void* scriptParam)
{
    PARAM_SET_BATTLE_MONSTER_LOOP_ANIMATION_INDEX* param = (PARAM_SET_BATTLE_MONSTER_LOOP_ANIMATION_INDEX*)scriptParam;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param->id == status::g_Monster.getMonsterStatus(i).characterIndex_) {
            status::g_Monster.getMonsterStatus(i);
            break;
        }
    }
    return true;
}

bool cmdSetDisableEscape(void* scriptParam)
{
    PARAM_SET_DISABLE_ESCAPE* param = (PARAM_SET_DISABLE_ESCAPE*)scriptParam;
    // DQ VI: disableEscapeFlag_ is at 0x81D0 (the BattleActorManager layout is still DQ V's)
    if (param->flag != 0) {
        *(int*)((char*)btl::BattleActorManager::getSingleton() + 0x81d0) = true;
    } else {
        *(int*)((char*)btl::BattleActorManager::getSingleton() + 0x81d0) = false;
    }
    return true;
}

void BattleMessage::initialize(char* scriptParam)
{
    PARAM_BATTLE_MESSAGE* param = (PARAM_BATTLE_MESSAGE*)scriptParam;
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setExecuteMessage();
    btl::BattleMessage::setMessage(param->message0, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::disableAutoFeed();
}

void BattleMessage::execute()
{
}

int BattleMessage::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        gTownMenu_MESSAGE.close();
        return true;
    }
    return false;
}

void BattleMessage2::initialize(char* scriptParam)
{
    PARAM_BATTLE_MESSAGE* param = (PARAM_BATTLE_MESSAGE*)scriptParam;
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setExecuteMessage();
    btl::BattleMessage::setMessageNoSeqNum(param->message0, param->message1, param->message2, param->message3,
                                           param->message4, param->message5, param->message6, param->message7);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::disableAutoFeed();
}

void BattleMessage2::execute()
{
}

int BattleMessage2::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        gTownMenu_MESSAGE.close();
        return true;
    }
    return false;
}

bool cmdBattleEffect(void* scriptParam)
{
    PARAM_BATTLE_EFFECT* param = (PARAM_BATTLE_EFFECT*)scriptParam;
    int ctrl = 0;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param->target == status::g_Monster.getMonsterStatus(i).characterIndex_) {
            ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
            break;
        }
    }
    int index = btl::BattleEffectManager::getSingleton()->setupEffect(param->effect);
    if (index < 0) {
        return true;
    }
    btl::BattleEffectManager::getSingleton()->setSpecialTarget(index, ctrl, 1);
    return true;
}

void BattleTransform::initialize(char* scriptParam)
{
    PARAM_BATTLE_TRANSFORM* param = (PARAM_BATTLE_TRANSFORM*)scriptParam;
    btl::BattleTransformManager::getSingleton()->start(param->monster1, param->monster2, param->monster3, param->effect);
}

void BattleTransform::execute()
{
}

int BattleTransform::isEnd()
{
    if (btl::BattleTransformManager::getSingleton()->isEnd()) {
        return true;
    }
    return false;
}

void BattleMonsterAction::initialize(char* scriptParam)
{
    PARAM_BATTLE_MONSTER_ACTION* param = (PARAM_BATTLE_MONSTER_ACTION*)scriptParam;
    int ctrl = -1;
    frame_ = 0;
    wait_ = 0;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (param->monster == status::g_Monster.getMonsterStatus(i).characterIndex_) {
            ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
            break;
        }
    }
    if (ctrl >= 0) {
        if (param->type == 0) {
            dq6::level::ActionParam* action = dq6::level::ActionParam::getRecord(param->action);
            int index = btl::BattleEffectManager::getSingleton()->setupEffect(action->effectFriend);
            if (index < 0) {
                wait_ = 0;
            }
            int speed = BattleAutoFeed::getMessageSpeed();
            if (speed < 0) {
                speed = 0x10;
            }
            btl::BattleEffectManager::getSingleton()->setWaitTime(index, speed);
            btl::BattleEffectManager::getSingleton()->setSpecialTarget(index, ctrl, 1);
            btl::BattleEffectManager::getSingleton()->getHitFrame(index);
            return;
        }
        btl::BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(param->action, param->anim);
        int animIndex = btl::getMonsterAnimIndex(param->monster, param->action, param->anim);
        if (animIndex < 0) {
            return;
        }
        dq6::level::MonsterAnim* anim = dq6::level::MonsterAnim::getRecord(animIndex);
        int effect = anim->effect;
        if (effect == 0) {
            wait_ = anim->startframe + anim->hitframe;
        } else {
            int effectParam = btl::BattleEffectManager::getSingleton()->getEffectParam(effect);
            dq6::level::EffectParam::getRecord(effectParam)->setFrame(anim->hitframe);
            char display = anim->getDisplay();
            dq6::level::EffectParam::getRecord(effectParam)->setDisplay(display);
            dq6::level::EffectParam::getRecord(effectParam)->setScale(anim->scale);
            int index = btl::BattleEffectManager::getSingleton()->setupEffect(effect);
            if (index < 0) {
                wait_ = anim->startframe;
            } else {
                btl::BattleEffectManager::getSingleton()->setSpecialTarget(index, ctrl, anim->animfile);
                btl::BattleEffectManager::getSingleton()->setWaitTime(index, anim->startframe);
                wait_ = anim->startframe + anim->hitframe;
            }
        }
        int effect2 = dq6::level::ActionParam::getRecord(param->action)->effectEnemy;
        if (effect2 == 0) {
            return;
        }
        btl::BattleEffectManager::getSingleton()->getEffectParam(effect2);
        int index = btl::BattleEffectManager::getSingleton()->setupEffect(effect2);
        if (index < 0) {
            return;
        }
        btl::BattleEffectManager::getSingleton()->setSpecialTarget(index, ctrl, anim->animfile);
        btl::BattleEffectManager::getSingleton()->setWaitTime(index, wait_);
        wait_ += btl::BattleEffectManager::getSingleton()->getHitFrame(index);
    }
}

void BattleMonsterAction::execute()
{
    frame_++;
}

int BattleMonsterAction::isEnd()
{
    if (frame_ >= wait_) {
        return true;
    }
    return false;
}

bool cmdSetEventMessage(void* scriptParam)
{
    PARAM_SET_EVENT_MESSAGE* param = (PARAM_SET_EVENT_MESSAGE*)scriptParam;
    status::ActionMessageSplit::setEventMessage(param->action, param->srcExecMess, param->desExecMess, param->srcResultMess,
                                                param->desResultMess);
    return true;
}

bool cmdIsBossDeath(void* scriptParam)
{
    PARAM_IS_BOSS_DEATH* param = (PARAM_IS_BOSS_DEATH*)scriptParam;
    if (status::g_Monster.isBossDeath(param->monster)) {
        return true;
    }
    return false;
}

bool cmdBattleChangeBgm(void* scriptParam)
{
    PARAM_BATTLE_CHANGE_BGM* param = (PARAM_BATTLE_CHANGE_BGM*)scriptParam;
    SoundManager::battleChange(param->bgm);
    return true;
}

bool cmdSetBattleHistory(void* scriptParam)
{
    PARAM_SET_BATTLE_HISTORY* param = (PARAM_SET_BATTLE_HISTORY*)scriptParam;
    gBattleMenuSub_HISTORY.history_ = param->history;
    return true;
}

bool cmdChangeBattleMonster(void* scriptParam)
{
    PARAM_CHANGE_BATTLE_MONSTER* param = (PARAM_CHANGE_BATTLE_MONSTER*)scriptParam;
    status::g_Monster.getCount();
    status::MonsterStatus& status = status::g_Monster.getMonsterStatus(0);
    btl::BattleMonsterDraw2::getSingleton().cleanup(status.haveStatusInfo_.drawCtrlId_, true);
    int ctrl = btl::BattleMonsterDraw2::getSingleton().setup(0, param->monster, true);
    status::g_Monster.getMonsterStatus(0).haveStatusInfo_.setDrawCtrlId(ctrl);
    return true;
}

bool cmdBattleWin()
{
    btl::BattleRoot::getSingleton()->setBattleEnd();
    status::g_BattleResult.setPlayerVictory(true);
    status::g_BattleResult.setPlayerDemolition(false);
    return true;
}

void BattleMonsterAction::terminate()
{
}

void BattleTransform::terminate()
{
}
