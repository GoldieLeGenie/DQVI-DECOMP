#pragma thumb on
#include "ov000/btl/BattleActorEffect.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov000/btl/MonsterAnimInfo.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseActionParam.hpp"

int btl::BattleActorEffect::wait_;
int btl::BattleActorEffect::both_;

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int dq6::level::ActionParam::getDirect() { return (byte_4E & 0x38) >> 3; }
inline unsigned short dq6::level::ActionParam::getEffectFriend() { return effectFriend; }
inline unsigned short dq6::level::ActionParam::getEffectEnemy() { return effectEnemy; }
inline unsigned short dq6::level::ActionParam::getActionSE() { return actionSE; }
inline unsigned char dq6::level::ActionParam::getType() { return type; }
inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index) { return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned char dq6::level::EffectParam::getInterval() { return interval; }
inline unsigned short dq6::level::EffectParam::getFrame() { return frame; }
inline char dq6::level::EffectParam::getUnknown2() { return (byte_2 & 0x2) >> 1; }
inline char dq6::level::EffectParam::getDisplay() { return dummy0 & 0xf; }
inline void dq6::level::EffectParam::setDisplay(char data)
{
    dummy0 &= ~0xf;
    dummy0 += (char)(data & 0xf);
}
inline void dq6::level::EffectParam::setFrame(unsigned short data) { frame = data; }
inline void dq6::level::EffectParam::setScale(fx32 data) { scale = data; }
inline dq6::level::MonsterAnim* dq6::level::MonsterAnim::getRecord(int index) { return (MonsterAnim*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline fx32 dq6::level::MonsterAnim::getScale() { return scale; }
inline unsigned short dq6::level::MonsterAnim::getHitframe() { return hitframe; }
inline unsigned short dq6::level::MonsterAnim::getEffect() { return effect; }
inline unsigned char dq6::level::MonsterAnim::getAnimfile() { return animfile; }
inline unsigned char dq6::level::MonsterAnim::getStartframe() { return startframe; }
inline int dq6::level::MonsterAnim::getDisplay() { return display & 0xf; }
inline void btl::BattleEffectManager::setTarget(int index, status::UseActionParam& useActionParam) { unit_[index].setTarget(useActionParam); }
inline void btl::BattleEffectManager::setTarget(int index, status::CharacterStatus* actor, int anim) { unit_[index].setTarget(actor, anim); }
inline void btl::BattleEffectManager::setWaitTime(int index, int frame) { unit_[index].setWaitTime(frame); }
inline int btl::BattleEffectManager::getHitFrame(int index) { return unit_[index].getHitFrame(); }
inline void btl::BattleEffectManager::setMessageWait(int wait) { wait_ = wait; }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

void btl::BattleActorEffect::setResultBothEffect(status::UseActionParam& useActionParam, int target)
{
    int actionIndex = useActionParam.actionIndex_;
    if (!checkCommonExecEffect(useActionParam) || !checkPlayerExecEffect(useActionParam)) {
        return;
    }
    if (useActionParam.targetCharacterStatus_[target]->characterType_ == MONSTER) {
        if (!both_) {
            return;
        }
        both_ = false;
    }
    else {
        int ef = BattleEffectManager::getSingleton()->getEffectParam(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectFriend());
        if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getDirect() == 4 && dq6::level::EffectParam::getRecord(ef)->getInterval()) {
            int se = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getActionSE();
            if (se) {
                SoundManager::playSe(se, 0);
            }
        }
        return;
    }
    int effectID = dq6::level::ActionParam::getRecord(actionIndex)->getEffectFriend();
    if (effectID) {
        BattleEffectManager::getSingleton()->getEffectParam(effectID);
        int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (index >= 0) {
            BattleAutoFeed::getMessageSpeed();
            BattleEffectManager::getSingleton()->setWaitTime(index, 0);
            BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
        }
    }
}

void btl::BattleActorEffect::setExecEffect(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    wait_ = 0;
    if (!checkCommonExecEffect(useActionParam)) {
        if (useActionParam.actionIndex_ == 0x58 && !actor->haveStatusInfo_.isMosyasExec()) {
            BattleEffectManager::getSingleton()->setMessageWait(100);
        }
        return;
    }
    int ef = BattleEffectManager::getSingleton()->getEffectParam(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectFriend());
    if (dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getDirect() == 4 && dq6::level::EffectParam::getRecord(ef)->getInterval()) {
        both_ = true;
        return;
    }
    both_ = false;
    if (useActionParam.actorCharacterStatus_->characterType_ == PLAYER) {
        if (!dq6::level::EffectParam::getRecord(ef)->getUnknown2()) {
            wait_ = setPlayerEffect(useActionParam);
        }
    }
    else if (useActionParam.actorCharacterStatus_->characterType_ == MONSTER) {
        if (actor->haveStatusInfo_.isMagicDisable()) {
            BattleEffectManager::getSingleton()->setMessageWait(wait_);
            return;
        }
        wait_ = setEnemyEffect(useActionParam);
        if (!actor->haveStatusInfo_.isActionDisable()) {
            int effect = BattleEffectManager::getSingleton()->getEffectParam(dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectEnemy());
            if (!dq6::level::EffectParam::getRecord(effect)->getUnknown2() && effect) {
                wait_ += setResultEnemyEffect(useActionParam);
            }
        }
    }
    BattleEffectManager::getSingleton()->setMessageWait(wait_);
}

bool btl::BattleActorEffect::checkCommonExecEffect(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (useActionParam.actionIndex_ == 0x1F0) {
        return true;
    }
    if (actor->haveStatusInfo_.isStatusChangeRelease() && useActionParam.actionIndex_ != 0x20B && useActionParam.actionIndex_ != 0x215) {
        return false;
    }
    if (actor->haveStatusInfo_.isActionDisable() && useActionParam.actionIndex_ != 0x20B && useActionParam.actionIndex_ != 0x215) {
        return false;
    }
    if (useActionParam.unknown650_ == 0) {
        return false;
    }
    if (!actor->haveStatusInfo_.isActionEnableForMacro()) {
        if (useActionParam.actionIndex_ == 0x20B || useActionParam.actionIndex_ == 0x215 || useActionParam.actionIndex_ == 0x1A4) {
            return true;
        }
        return false;
    }
    switch (useActionParam.actionIndex_) {
    case 0x84:
    case 0x86:
        if (actor->characterType_ == PLAYER) {
            break;
        }
    case 0x98:
    case 0xDD:
    case 0x104:
        if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionAnimationDisable()) {
            return false;
        }
        break;
    }
    return true;
}

int btl::BattleActorEffect::setPlayerEffect(status::UseActionParam& useActionParam)
{
    int actionIndex = useActionParam.actionIndex_;
    if (!checkPlayerExecEffect(useActionParam)) {
        return 0;
    }
    int effectID = dq6::level::ActionParam::getRecord(actionIndex)->getEffectFriend();
    if (effectID == 0x12C && useActionParam.targetCharacterStatus_[0]->characterType_ == PLAYER) {
        return 0;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->getType() == 0xB && useActionParam.targetCharacterStatus_[0]->characterType_ == PLAYER) {
        return 0;
    }
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isNoExecMessage()) {
        if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isSoundKaishin() || useActionParam.actorCharacterStatus_->haveStatusInfo_.isSoundTsukon()) {
            int weapon = BattleEffectManager::getSingleton()->getWeaponEffectID((status::PlayerStatus*)useActionParam.actorCharacterStatus_);
            int effect = BattleEffectManager::getSingleton()->getEffectParam(weapon);
            char nullpos = dq6::level::EffectParam::getRecord(effect)->getDisplay();
            effect = BattleEffectManager::getSingleton()->getEffectParam(0x17F);
            dq6::level::EffectParam::getRecord(effect)->setDisplay(nullpos);
            int index = BattleEffectManager::getSingleton()->setupEffect(0x17F);
            if (index >= 0) {
                BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
                BattleEffectManager::getSingleton()->setWaitTime(index, 0);
            }
            else {
                return 0;
            }
        }
        return 0;
    }
    if (useActionParam.actionIndex_ == 0x80 && useActionParam.targetCharacterStatus_[0]->characterType_ == PLAYER) {
        return 0;
    }
    if ((useActionParam.actionIndex_ == 0x20B || useActionParam.actionIndex_ == 0x215) && useActionParam.targetCharacterStatus_[0]->characterType_ == PLAYER) {
        return 0;
    }
    if (effectID) {
        status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
        if (effectID == 0x12C) {
            if (actor->haveStatusInfo_.haveStatus_.playerType_ == 6) {
                switch (actor->haveStatusInfo_.haveStatus_.playerIndex_) {
                case 0x13:
                    effectID = 0x133;
                    break;
                case 0x14:
                    effectID = 0x158;
                    break;
                case 0x15:
                    effectID = 0x13E;
                    break;
                case 0x16:
                    effectID = 0x155;
                    break;
                }
            }
            else {
                effectID = BattleEffectManager::getSingleton()->getWeaponEffectID((status::PlayerStatus*)actor);
            }
        }
        int effect = BattleEffectManager::getSingleton()->getEffectParam(effectID);
        int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (index < 0) {
            return 0;
        }
        int wait = BattleAutoFeed::getMessageSpeed();
        if (wait < 0) {
            wait = 0x10;
        }
        BattleEffectManager::getSingleton()->setWaitTime(index, wait);
        BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
        if (actor->haveStatusInfo_.isSoundKaishin() || actor->haveStatusInfo_.isSoundTsukon()) {
            char nullpos = dq6::level::EffectParam::getRecord(effect)->getDisplay();
            unsigned short hitframe = dq6::level::EffectParam::getRecord(effect)->getFrame();
            effect = BattleEffectManager::getSingleton()->getEffectParam(0x17F);
            dq6::level::EffectParam::getRecord(effect)->setDisplay(nullpos);
            dq6::level::EffectParam::getRecord(effect)->setFrame(hitframe);
            index = BattleEffectManager::getSingleton()->setupEffect(0x17F);
            if (index >= 0) {
                BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
                BattleEffectManager::getSingleton()->setWaitTime(index, hitframe + wait);
            }
            else {
                return 0;
            }
        }
        return wait + BattleEffectManager::getSingleton()->getHitFrame(index);
    }
    return 0;
}

bool btl::BattleActorEffect::checkPlayerExecEffect(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (useActionParam.targetCharacterStatus_[0] == NULL) {
        return false;
    }
    if (useActionParam.actionIndex_ == 0) {
        return false;
    }
    if (actor->haveStatusInfo_.isMagicDisable()) {
        return false;
    }
    return true;
}

int btl::BattleActorEffect::setEnemyEffect(status::UseActionParam& useActionParam)
{
    int actionIndex = useActionParam.actionIndex_;
    int drawCtrlId = useActionParam.actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
    int animation = useActionParam.actorCharacterStatus_->haveMonsterAction_.getActionAnimation();
    if (!checkEnemyExecEffect(useActionParam)) {
        return 0;
    }
    if (status::isNormalAttack(actionIndex)) {
        actionIndex = 0x46;
        animation = 0;
    }
    int monsterIndex = BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).monsterIndex_;
    int animIndex;
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)
        || useActionParam.actorCharacterStatus_->haveStatusInfo_.isManemaneExec()) {
        animIndex = getMonsterAnimIndex(monsterIndex, actionIndex);
    }
    else {
        animIndex = getMonsterAnimIndex(monsterIndex, actionIndex, animation);
    }
    if (animIndex >= 0) {
        dq6::level::MonsterAnim* anim = dq6::level::MonsterAnim::getRecord(animIndex);
        int effectID = anim->getEffect();
        if (effectID == 0) {
            return anim->getStartframe() + anim->getHitframe();
        }
        int effect = BattleEffectManager::getSingleton()->getEffectParam(effectID);
        dq6::level::EffectParam::getRecord(effect)->setFrame(anim->getHitframe());
        dq6::level::EffectParam::getRecord(effect)->setDisplay(anim->getDisplay());
        dq6::level::EffectParam::getRecord(effect)->setScale(anim->getScale());
        int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (index < 0) {
            return anim->getStartframe();
        }
        BattleEffectManager::getSingleton()->setTarget(index, useActionParam.actorCharacterStatus_, anim->getAnimfile());
        BattleEffectManager::getSingleton()->setWaitTime(index, anim->getStartframe());
        return anim->getStartframe() + anim->getHitframe();
    }
    return 0;
}

bool btl::BattleActorEffect::checkEnemyExecEffect(status::UseActionParam& useActionParam)
{
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionDisable()) {
        return false;
    }
    if (useActionParam.targetCharacterStatus_[0] == NULL) {
        return false;
    }
    if (useActionParam.actionIndex_ == 0) {
        return false;
    }
    return true;
}

int btl::BattleActorEffect::setResultEnemyEffect(status::UseActionParam& useActionParam)
{
    if (!checkEnemyResultEffect(useActionParam)) {
        return 0;
    }
    int effectID = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectEnemy();
    if (effectID) {
        if (effectID == 0x7B) {
            return 0;
        }
        BattleEffectManager::getSingleton()->getEffectParam(effectID);
        int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
        if (index < 0) {
            return 0;
        }
        BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
        BattleEffectManager::getSingleton()->setWaitTime(index, wait_);
        return BattleEffectManager::getSingleton()->getHitFrame(index);
    }
    return 0;
}

bool btl::BattleActorEffect::checkEnemyResultEffect(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (useActionParam.targetCharacterStatus_[0] == NULL) {
        return false;
    }
    if (useActionParam.actionIndex_ == 0) {
        return false;
    }
    if (actor->haveStatusInfo_.isMagicDisable()) {
        return false;
    }
    return true;
}

void btl::BattleActorEffect::setResultEffect(status::UseActionParam& useActionParam, int target)
{
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionDisable()) {
        return;
    }
    int effectID;
    if (useActionParam.actorCharacterStatus_->characterType_ == PLAYER) {
        effectID = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectFriend();
    }
    else {
        effectID = dq6::level::ActionParam::getRecord(useActionParam.actionIndex_)->getEffectEnemy();
    }
    int effect = BattleEffectManager::getSingleton()->getEffectParam(effectID);
    if (dq6::level::EffectParam::getRecord(effect)->getUnknown2()) {
        if (!checkEnemyResultEffect(useActionParam)) {
            return;
        }
        if (dq6::level::EffectParam::getRecord(effect)->getInterval()) {
            if (useActionParam.targetCharacterStatus_[target]->characterType_ != MONSTER) {
                return;
            }
            unsigned char interval = dq6::level::EffectParam::getRecord(effect)->getInterval();
            dq6::level::EffectParam::getRecord(effect)->interval = 0;
            int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
            BattleEffectManager::getSingleton()->setWaitTime(index, 0);
            BattleEffectManager::getSingleton()->setTarget(index, useActionParam.targetCharacterStatus_[target], dq6::level::EffectParam::getRecord(effect)->getDisplay());
            dq6::level::EffectParam::getRecord(effect)->interval = interval;
            return;
        }
        if (useActionParam.actionIndex_ == 0x66) {
            if (target == 0) {
                int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
                BattleEffectManager::getSingleton()->setWaitTime(index, 0);
                BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
            }
        }
        else if (useActionParam.actionIndex_ == 0x13) {
            if (useActionParam.targetCharacterStatus_[target]->characterType_ == MONSTER) {
                int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
                BattleEffectManager::getSingleton()->setWaitTime(index, 0);
                BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
            }
        }
        else if (useActionParam.targetResult_[target]) {
            int index = BattleEffectManager::getSingleton()->setupEffect(effectID);
            BattleEffectManager::getSingleton()->setWaitTime(index, 0);
            BattleEffectManager::getSingleton()->setTarget(index, useActionParam);
        }
        return;
    }
    if (useActionParam.actorCharacterStatus_->characterType_ == PLAYER) {
        switch (useActionParam.actionIndex_) {
        case 0x3A:
        case 0x58:
        case 0x1AA:
        case 0x1F1:
            break;
        case 0x1AB:
            if (checkEnemyExecEffect(useActionParam) && checkEnemyResultEffect(useActionParam)) {
                setMegazaruEffect(useActionParam, false);
            }
            break;
        }
    }
    else {
        bool flag = true;
        switch (useActionParam.actionIndex_) {
        case 0x1AB:
            flag = false;
        case 0x3A:
        case 0x58:
        case 0x1AA:
        case 0x1F1:
            if (checkEnemyExecEffect(useActionParam) && checkEnemyResultEffect(useActionParam)) {
                setMegazaruEffect(useActionParam, flag);
            }
            break;
        case 0x38:
        case 0x39:
        case 0x127:
            if (useActionParam.targetResult_[0]) {
                wait_ = 0;
                setResultEnemyEffect(useActionParam);
            }
            break;
        }
    }
}

int btl::BattleActorEffect::setMegazaruEffect(status::UseActionParam& useActionParam, bool flag)
{
    int target = useActionParam.currentTarget_;
    int index;
    int pos;
    if (useActionParam.unknown650_ == 0) {
        return 0;
    }
    if (useActionParam.targetCharacterStatus_[target]->characterType_ == PLAYER) {
        return 0;
    }
    if (target < 0) {
        return 0;
    }
    if (!useActionParam.targetCharacterStatus_[target]->haveStatusInfo_.isMegazaruRebirth()) {
        if (!flag) {
            return 0;
        }
        index = BattleEffectManager::getSingleton()->setupEffect(0x76);
        pos = 2;
    }
    else {
        if (!useActionParam.targetCharacterStatus_[target]->haveStatusInfo_.isRebirth()) {
            return 0;
        }
        index = BattleEffectManager::getSingleton()->setupEffect(0x7A);
        pos = 3;
    }
    if (useActionParam.targetCharacterStatus_[target]->haveStatusInfo_.drawCtrlId_ < 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    BattleEffectManager::getSingleton()->setTarget(index, useActionParam.targetCharacterStatus_[target], pos);
    BattleEffectManager::getSingleton()->setWaitTime(index, 0);
    BattleEffectManager::getSingleton()->getHitFrame(index);
    return 0;
}
