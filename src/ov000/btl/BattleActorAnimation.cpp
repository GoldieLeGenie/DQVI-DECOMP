#pragma thumb on
#include "ov000/btl/BattleActorAnimation.hpp"
#include "ov000/btl/BattleActorSound.hpp"
#include "ov000/btl/BattleActorSynchronize.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleHoppingNumber.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/object/GameMonster.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned short dq6::level::ActionParam::getEffectFriend() { return effectFriend; }
inline unsigned short dq6::level::ActionParam::getEffectEnemy() { return effectEnemy; }
inline unsigned char dq6::level::ActionParam::getTypeID() { return typeID; }
inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index) { return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned short dq6::level::EffectParam::getFrame() { return frame; }
inline unsigned char dq6::level::EffectParam::getInterval() { return interval; }
inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index) { return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int status::HaveStatusInfo::getDrawCtrlId() { return drawCtrlId_; }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }
inline status::CharacterStatus* status::UseActionParam::getTargetCharacterStatus(int index) { return targetCharacterStatus_[index]; }
inline void btl::Encount::setMonsterIndex(int group, int index) { monsterIndex_[group] = index; }
inline void btl::Encount::setMonsterCount(int group, int count) { monsterCount_[group] = count; }

int btl::BattleActorAnimation::setExecAnimation(status::UseActionParam& useActionParam)
{
    int actionIndex = useActionParam.actionIndex_;
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (actionIndex == 0x20B || actionIndex == 0x215) {
        return true;
    }
    if (!checkExecAnimation(useActionParam)) {
        return 0;
    }
    setMosyasSetup(&useActionParam);
    setStrengthDefence(&useActionParam);
    if (checkNormalAnimation(useActionParam)) {
        int animation;
        int drawCtrlId = useActionParam.actorCharacterStatus_->haveStatusInfo_.drawCtrlId_;
        animation = useActionParam.actorCharacterStatus_->haveMonsterAction_.getActionAnimation();
        if (status::isNormalAttack(actionIndex) && actionIndex != 0x46) {
            actionIndex = 0x46;
            animation = 0;
        }
        if (actionIndex == 0x211) {
            actionIndex = 0x46;
            animation = 0;
        }
        int monsterIndex = BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).monsterIndex_;
        if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isMosyasExec() || useActionParam.actorCharacterStatus_->haveStatusInfo_.isManemaneExec()) {
            if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isMosyasExec()) {
                monsterIndex = ((status::MonsterStatus*)useActionParam.actorCharacterStatus_)->mosyasMonsterIndex_;
            }
            switch (actionIndex) {
            case 0x2E:
            case 0x31:
            case 0x34:
                actionIndex -= 1;
                break;
            case 0x2F:
            case 0x32:
            case 0x35:
                actionIndex -= 2;
                break;
            }
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startMosyasAnimation(monsterIndex, actionIndex);
            if (actionIndex == 0x17 || actionIndex == 0x3A || actionIndex == 0x58) {
                int index = BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).monsterDraw_.currentAnimationIndex_;
                int frame = BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).monsterDraw_.getMaxFrame(index);
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(0x10, 2, frame * 2, 0);
            }
            else if (actionIndex == 0x199) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x1F);
            }
        }
        else {
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(actionIndex, animation);
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).flag_.set(BattleMonster::FLAG_FRONT);
            BattleActorSynchronize::startSynchronize(monsterIndex, actionIndex);
            if (actor->haveStatusInfo_.isKillMyself()) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setTransOfEnd();
            }
        }
        return BattleAutoFeed::getMessageSpeed();
    }
    if (actor->haveStatusInfo_.isAnimationDisappear()) {
        BattleMonsterDraw2::getSingleton().getMonster(actor->haveStatusInfo_.drawCtrlId_).startAnimation(0, 0x1F);
    }
    return 0;
}

bool btl::BattleActorAnimation::checkExecAnimation(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return false;
    }
    if (actor->characterType_ != MONSTER) {
        return false;
    }
    if (actor->haveStatusInfo_.isActionDisable()) {
        return false;
    }
    if (useActionParam.actionIndex_ == 0x20F) {
        return false;
    }
    if (useActionParam.actionIndex_ == 0x3A || useActionParam.actionIndex_ == 0x17) {
        if (actor->haveStatusInfo_.isMagicDisable()) {
            return false;
        }
        actor->haveStatusInfo_.isMosyasExec();
    }
    if (useActionParam.actionIndex_ == 0xE9 && useActionParam.flag104_) {
        return false;
    }
    switch (useActionParam.actionIndex_) {
    case 0x84:
    case 0x86:
    case 0xDD:
    case 0x104:
    case 0x1B9:
        if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionAnimationDisable()) {
            return false;
        }
        break;
    }
    return true;
}

bool btl::BattleActorAnimation::checkNormalAnimation(status::UseActionParam& useActionParam)
{
    if (useActionParam.actorCharacterStatus_->haveStatusInfo_.isActionEnableForMacro() == true) {
        return true;
    }
    return false;
}

void btl::BattleActorAnimation::setResultAnimation(status::UseActionParam& useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam.targetCharacterStatus_[currentTarget];
    int actionIndex = useActionParam.actionIndex_;
    if (!checkResultAnimation(useActionParam, currentTarget)) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->getTypeID() == 1 && target->haveStatusInfo_.isAnimationDamage() && target->characterType_ == MONSTER) {
        setDamangeDraw(target);
    }
    BattleActorSound::playActionResultSound(useActionParam, currentTarget);
    setResultAnimationMonster(useActionParam, currentTarget);
    setMosyasChange(actor);
    setMonsterChange(actor);
    gattaiSlime(actor, actionIndex);
}

void btl::BattleActorAnimation::setDamangeDraw(status::CharacterStatus* target)
{
    int actorIndex;
    int damage = target->haveStatusInfo_.effectValue_;
    if (damage <= 0) {
        return;
    }
    int monster = target->haveStatusInfo_.isMosyasExec() ? ((status::MonsterStatus*)target)->mosyasMonsterIndex_ : target->characterIndex_;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        int ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
        if (ctrl == target->haveStatusInfo_.drawCtrlId_) {
            actorIndex = i;
            break;
        }
    }
    status::MonsterStatus& monsterStatus = status::g_Monster.getMonsterStatus(actorIndex);
    BattleHoppingNumber::getSingleton()->setNumber(monsterStatus.haveStatusInfo_.drawCtrlId_, monster, damage);
}

bool btl::BattleActorAnimation::checkResultAnimation(status::UseActionParam& useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (useActionParam.targetCharacterStatus_[currentTarget] == NULL) {
        return false;
    }
    if (actor->haveStatusInfo_.isMagicDisable()) {
        return false;
    }
    if (actor->haveStatusInfo_.isActionDisable() && useActionParam.actionIndex_ != 0x20B && useActionParam.actionIndex_ != 0x215) {
        return false;
    }
    return true;
}

void btl::BattleActorAnimation::setResultAnimationMonster(status::UseActionParam& useActionParam, int currentTarget)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam.getTargetCharacterStatus(currentTarget);
    setCallFriend(actor);
    setCallFriend(target);
    int actionIndex = useActionParam.actionIndex_;
    if (actionIndex == 0x199) {
        return;
    }
    {
        if (target->characterType_ == MONSTER) {
            int drawCtrlId = target->haveStatusInfo_.drawCtrlId_;
            int effectID;
            if (actor->characterType_ == MONSTER) {
                effectID = dq6::level::ActionParam::getRecord(actionIndex)->getEffectEnemy();
            }
            else {
                effectID = dq6::level::ActionParam::getRecord(actionIndex)->getEffectFriend();
            }
            if (useActionParam.actionIndex_ == 0x1AA || useActionParam.actionIndex_ == 0x1AB) {
                effectID = 0x7B;
            }
            int anim = 0;
            int nullIndex = 0;
            int effect = BattleEffectManager::getSingleton()->getEffectParam(effectID);
            if (dq6::level::EffectParam::getRecord(effect)->anim) {
                switch (useActionParam.actionIndex_) {
                case 0x3A:
                case 0x58:
                case 0x1AA:
                case 0x1AB:
                case 0x1F1:
                    if (useActionParam.targetCharacterStatus_[currentTarget]->haveStatusInfo_.isMegazaruRebirth() && useActionParam.targetResult_[currentTarget]) {
                        anim = dq6::level::EffectParam::getRecord(effect)->anim;
                        nullIndex = (dq6::level::EffectParam::getRecord(effect)->byte_2 & 0xE0) >> 5;
                    }
                    break;
                case 0x66:
                    anim = dq6::level::EffectParam::getRecord(effect)->anim;
                    nullIndex = (dq6::level::EffectParam::getRecord(effect)->byte_2 & 0xE0) >> 5;
                    break;
                default:
                    if (useActionParam.targetResult_[currentTarget]) {
                        anim = dq6::level::EffectParam::getRecord(effect)->anim;
                        nullIndex = (dq6::level::EffectParam::getRecord(effect)->byte_2 & 0xE0) >> 5;
                    }
                    break;
                }
            }
            if ((char)(dq6::level::EffectParam::getRecord(effect)->dummy1 & 0xF)) {
                if ((target->haveStatusInfo_.isDeath() || (useActionParam.actionIndex_ != 0x38 && useActionParam.actionIndex_ != 0x11B)) && !useActionParam.targetResult_[currentTarget]) {
                    anim = (char)(dq6::level::EffectParam::getRecord(effect)->dummy1 & 0xF);
                    nullIndex = (dq6::level::EffectParam::getRecord(effect)->byte_2 & 0xE0) >> 5;
                }
            }
            if (anim) {
                if (!dq6::level::EffectParam::getRecord(effect)->getInterval() && useActionParam.actionIndex_ != 0x66) {
                    if (currentTarget == 0) {
                        int count = useActionParam.targetCount_;
                        for (int i = 0; i < count; i++) {
                            drawCtrlId = useActionParam.targetCharacterStatus_[i]->haveStatusInfo_.drawCtrlId_;
                            bool death = useActionParam.targetCharacterStatus_[i]->haveStatusInfo_.isDeath();
                            if (drawCtrlId != -1) {
                                if (actionIndex == 0x3A) {
                                    death = false;
                                }
                                if (actionIndex == 0x58) {
                                    death = false;
                                }
                                if (actionIndex == 0x1F1) {
                                    death = false;
                                }
                                if (actionIndex == 0x39) {
                                    death = false;
                                }
                                if (actionIndex == 0x3A) {
                                    death = false;
                                }
                                if (death) {
                                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(anim, nullIndex, 0, 0);
                                }
                                else {
                                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(anim, nullIndex, 0, 1);
                                }
                            }
                        }
                    }
                }
                else {
                    if (useActionParam.actionIndex_ == 0x66 && !useActionParam.targetResult_[currentTarget]) {
                        return;
                    }
                    switch (useActionParam.actionIndex_) {
                    case 0x14:
                    case 0x15:
                    case 0x16:
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(anim, nullIndex, 0, 0);
                        return;
                    }
                    int frame = dq6::level::EffectParam::getRecord(effect)->getFrame();
                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(anim, nullIndex, frame, 0);
                }
                return;
            }
            if (target->haveStatusInfo_.isAnimationDamage()) {
                if (target->haveStatusInfo_.isDeath()) {
                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x22);
                    if (target->isDeathDisable()) {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x23);
                    }
                }
                else if (target->haveStatusInfo_.isDeathLesslyDeath()) {
                    if (target->characterIndex_ == 0xEE || target->characterIndex_ == 0xEF) {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(8);
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setNextAnimationIndex(0xD);
                    }
                    if (target->characterIndex_ == 0xF0 || target->characterIndex_ == 0xF1) {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x23);
                    }
                }
                else {
                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x23);
                }
            }
            if (target->haveStatusInfo_.isAnimationImmidiateDeath()) {
                if (target->haveStatusInfo_.isImmidiateDeath()) {
                    target->haveStatusInfo_.setImmidiateDeath(false);
                }
                if (actionIndex == 0x78) {
                    if (target->haveStatusInfo_.isDeath()) {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(0xF, 0, 0, 0);
                    }
                    else {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimationCommon(0xB, 0, 0, 1);
                    }
                }
                else if (actionIndex != 0x1F2 && actionIndex != 0x1F4 && actionIndex != 0x1F5) {
                    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x22);
                    if (target->isDeathDisable()) {
                        BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x23);
                    }
                }
            }
            if (target->haveStatusInfo_.isAnimationDisappear()) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x1F);
            }
            if (target->haveStatusInfo_.isAnimationRebirth()) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x20);
            }
            if (target->haveStatusInfo_.isAnimationEscape()) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x1F);
                SoundManager::playSe(0x198, 0);
            }
            if (target->haveStatusInfo_.isAnimationDisappear()) {
                BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startAnimation(0, 0x1F);
            }
        }
    }
}

void btl::BattleActorAnimation::setStrengthDefence(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    int actionIndex = useActionParam->actionIndex_;
    if (actor == NULL) {
        return;
    }
    if (target == NULL) {
        return;
    }
    if (actor->characterType_ != MONSTER) {
        return;
    }
    if (!actor->haveStatusInfo_.isActionMultiple()) {
        return;
    }
    actor->haveStatusInfo_.setActionMultipleAnimation(true);
    if (actionIndex != 0x4C) {
        return;
    }
    int drawCtrlId = target->haveStatusInfo_.drawCtrlId_;
    if (drawCtrlId == -1) {
        return;
    }
    BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setDefenceEnd(true);
}

void btl::BattleActorAnimation::setMosyasSetup(status::UseActionParam* useActionParam)
{
    status::CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    int actionIndex = useActionParam->actionIndex_;
    if (actor && target && actor->characterType_ == MONSTER && actionIndex == 0x29) {
        GameMonster::setupTexture(dq6::level::CharacterInitData::getRecord(target->haveStatusInfo_.haveStatus_.playerIndex_)->mosyasMonster);
    }
}

void btl::BattleActorAnimation::setMosyasChange(status::CharacterStatus* actor)
{
    if (actor == NULL) {
        return;
    }
    if (actor->characterType_ != MONSTER) {
        return;
    }
    if (!actor->haveStatusInfo_.isMosyasStart()) {
        return;
    }
    actor->haveStatusInfo_.setMosyasStart(false);
    int ctrlIdDraw = actor->haveStatusInfo_.drawCtrlId_;
    int monsterGroup = actor->characterGroup_;
    dss::Fix32Vector3 pos = *BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).monsterDraw_.getPosition();
    BattleMonsterDraw2::getSingleton().cleanup(ctrlIdDraw, false);
    int mosyas = ((status::MonsterStatus*)actor)->mosyasMonsterIndex_;
    int ctrlIdDraw2 = BattleMonsterDraw2::getSingleton().setup(monsterGroup, mosyas, true);
    actor->haveStatusInfo_.setDrawCtrlId(ctrlIdDraw2);
    BattleMonsterDraw2::getSingleton().changeArrayCtrl(ctrlIdDraw, ctrlIdDraw2);
    BattleMonsterDraw2::getSingleton().setupBattleArray(ctrlIdDraw2, false);
    actor->haveStatusInfo_.setDisableTextureCache(false);
    GameMonster::cleanupTexture(mosyas);
}

void btl::BattleActorAnimation::setMosyasReverse(status::CharacterStatus* actor)
{
    if (!actor->haveStatusInfo_.isMosyasRelease()) {
        return;
    }
    int ctrlIdDraw = actor->haveStatusInfo_.drawCtrlId_;
    int monsterGroup = actor->characterGroup_;
    dss::Fix32Vector3 pos = *BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).monsterDraw_.getPosition();
    BattleMonsterDraw2::getSingleton().cleanup(ctrlIdDraw, false);
    int ctrlIdDraw2 = BattleMonsterDraw2::getSingleton().setup(monsterGroup, actor->characterIndex_, true);
    actor->haveStatusInfo_.setDrawCtrlId(ctrlIdDraw2);
    BattleMonsterDraw2::getSingleton().changeArrayCtrl(ctrlIdDraw, ctrlIdDraw2);
    BattleMonsterDraw2::getSingleton().setupBattleArray(ctrlIdDraw2, false);
    actor->haveStatusInfo_.setMosyasRelease(false);
}

void btl::BattleActorAnimation::setMonsterChange(status::CharacterStatus* actor)
{
    if (actor == NULL) {
        return;
    }
    if (actor->characterType_ != MONSTER) {
        return;
    }
    if (!actor->haveStatusInfo_.isMonsterChange()) {
        return;
    }
    actor->haveStatusInfo_.setMonsterChange(false);
    BattleMonsterDraw2::getSingleton().cleanup(actor->haveStatusInfo_.drawCtrlId_, true);
    int ctrlIdDraw = BattleMonsterDraw2::getSingleton().setup(0, actor->haveStatusInfo_.haveStatus_.playerIndex_, true);
    actor->haveStatusInfo_.setDrawCtrlId(ctrlIdDraw);
    actor->haveStatusInfo_.setDrawCtrlId(ctrlIdDraw);
}

void btl::BattleActorAnimation::setCallFriend(status::CharacterStatus* target)
{
    if (target == NULL) {
        return;
    }
    if (!target->haveStatusInfo_.isCallFriend()) {
        return;
    }
    target->haveStatusInfo_.setCallFriend(false);
    BattleMonsterDraw2::getSingleton().startAnimationWithLoop(target->haveStatusInfo_.drawCtrlId_, 0x20, true);
}

void btl::BattleActorAnimation::gattaiSlimeStart(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == NULL) {
        return;
    }
    if (!actor->haveStatusInfo_.isActionEnableForMacro()) {
        return;
    }
    if (actionIndex != 0xCB) {
        return;
    }
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        int drawCtrlId = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
        if (actor == &status::g_Monster.getMonsterStatus(i)) {
            actor->haveStatusInfo_.setMonsterChange(true);
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).startGattai();
            dss::Fix32Vector3 pos(0, 0, 0);
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setPosition(pos);
            SoundManager::playSe(0x2C1, 0);
            GameMonster::setupTexture(status::UseActionFlag::workParam_[0]);
        }
        else {
            dss::Fix32Vector3 pos(0, -0x30, 0);
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setPosition(pos);
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).disappearGattaiSlime();
            BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).setTransOfEnd();
            actor->haveStatusInfo_.setMonsterChange(true);
        }
    }
}

void btl::BattleActorAnimation::gattaiSlime(status::CharacterStatus* actor, int actionIndex)
{
    if (actor != NULL && actor->haveStatusInfo_.isActionEnableForMacro() && actionIndex == 0xCB) {
        if (!actor->haveStatusInfo_.isMonsterChange()) {
            return;
        }
        actor->changeMonster(status::UseActionFlag::workParam_[0]);
        actor->haveStatusInfo_.setMonsterChange(false);
        int count;
        int ctrlIdDraw = actor->haveStatusInfo_.drawCtrlId_;
        int monsterGroup = actor->characterGroup_;
        dss::Fix32Vector3 pos = *BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).monsterDraw_.getPosition();
        BattleMonsterDraw2::getSingleton().cleanup(ctrlIdDraw, true);
        actor->characterIndex_ = status::UseActionFlag::workParam_[0];
        count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).isBattleEnable() && &status::g_Monster.getMonsterStatus(i) != actor) {
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setDisappearFlag(true);
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setRebirthReserved(true);
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setDeath();
                BattleMonsterDraw2::getSingleton().getMonster(status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_).cleanup();
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setDrawCtrlId(-1);
            }
        }
        int bookIndex = status::g_BattleResult.getMonsterBookIndex(status::UseActionFlag::workParam_[0]);
        if (bookIndex != -1) {
            status::g_BattleResult.setMonsterEncount(bookIndex, true);
        }
        int hpMax = actor->haveStatusInfo_.getHpMax();
        short rate = DssRand::rand(25) + 76;
        short hp = hpMax * rate / 100;
        if (hp == 0) {
            hp = 1;
        }
        actor->haveStatusInfo_.setHp(hp);
        actor->haveStatusInfo_.statusChange_.clear();
        Encount::getSingleton()->setMonsterIndex(0, status::UseActionFlag::workParam_[0]);
        Encount::getSingleton()->setMonsterIndex(1, 0);
        Encount::getSingleton()->setMonsterIndex(2, 0);
        Encount::getSingleton()->setMonsterIndex(3, 0);
        Encount::getSingleton()->setMonsterCount(0, 1);
        Encount::getSingleton()->setMonsterCount(1, 0);
        Encount::getSingleton()->setMonsterCount(2, 0);
        Encount::getSingleton()->setMonsterCount(3, 0);
        int monsterIndex[4] = {};
        for (int i = 0; i < 4; i++) {
            monsterIndex[i] = 0;
        }
        int monsterCount[4] = {};
        for (int i = 0; i < 4; i++) {
            monsterCount[i] = 0;
        }
        monsterIndex[0] = status::UseActionFlag::workParam_[0];
        monsterCount[0] = 1;
        monsterIndex[1] = 0;
        monsterCount[1] = 0;
        monsterIndex[2] = 0;
        monsterCount[2] = 0;
        monsterIndex[3] = 0;
        monsterCount[3] = 0;
        int ctrlIdDraw2 = BattleMonsterDraw2::getSingleton().setup(monsterGroup, actor->haveMonsterAction_.index_, true);
        BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw2).setPosition(pos);
        actor->haveStatusInfo_.setDrawCtrlId(ctrlIdDraw2);
        ((status::MonsterStatus*)actor)->sortIndex_ = -1;
        ((status::MonsterStatus*)actor)->sortIndex_ = status::g_Monster.getSortIndex(status::UseActionFlag::workParam_[0]);
        BattleMonsterDraw2::getSingleton().setupArray(monsterIndex, monsterCount);
        BattleMonsterDraw2::getSingleton().changeArrayCtrl(0, ctrlIdDraw2);
        BattleMonsterDraw2::getSingleton().setupBattleArray(ctrlIdDraw2, true);
        GameMonster::cleanupTexture(status::UseActionFlag::workParam_[0]);
    }
}
