#include "main/status/UseActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/BaseHaveItem.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"

THUMB void status::UseActionParam::clear()
{
    this->actionIndex_ = 0;
    this->unknown0F4_ = 0;
    this->flag104_ = 0;
    this->flag105_ = 0;
    this->flag107_ = 0;
    this->flag106_ = 0;
    this->addActionIndex_ = 0;
    this->unknown0F8_ = 0;
    this->actorCharacterStatus_ = 0;
    this->prevActorCharacterStatus_ = 0;
    this->unknown098_ = 0;
    this->unknown09C_ = 1;
    this->useBaseHaveItem_ = 0;

    clearTargetCharacterStatus();

    for (int i = 0; i < 18; i++) {
        this->targetResult_[i] = 0;
    }

    this->targetCount_ = 0;
    this->unknown114_ = 0;
    this->currentTarget_ = 0;
    this->currentTargetStatus_ = 0;

    clearMessage();

    this->unknown10C_ = 0;
    this->actionDefenceValue_ = 0;
    this->effectValue_ = 0;
    this->playerEffectValue_ = 0;
    this->monsterEffectValue_ = 0;
    this->unknown650_ = 0;
    this->unknown654_ = 0;
    this->unknown658_ = 0;
    this->unknown65C_ = 0;

    clearMessage();
}

THUMB __declspec(noinline) void status::UseActionParam::clearTargetCharacterStatus()
{
    for (int i = 0; i < 18; i++) {
        this->targetCharacterStatus_[i] = 0;
    }
}

THUMB void status::UseActionParam::clearMessage()
{
    for (int i = 0; i < 18; i++) {
        this->message_[i].clear();
    }
}

THUMB void status::UseActionParam::setTargetCharacterStatus(int index, CharacterStatus* info)
{
    this->targetCharacterStatus_[index] = info;
}

THUMB void status::UseActionParam::setPlayerEffectValue(int value)
{
    this->playerEffectValue_ = value;
    if (this->playerEffectValue_ < 0) {
        this->playerEffectValue_ = 0;
    }
}

THUMB void status::UseActionParam::setMonsterEffectValue(int value)
{
    this->monsterEffectValue_ = value;
    if (this->monsterEffectValue_ < 0) {
        this->monsterEffectValue_ = 0;
    }
}

THUMB void status::UseActionParam::setActionIndex(int index)
{
    this->actionIndex_ = index;
}

THUMB void status::UseActionParam::setAddActionIndex(int actionIndex)
{
    this->preActionIndex_ = this->actionIndex_;
    this->addActionIndex_ = actionIndex;
}

THUMB void status::UseActionParam::setPreviousAction()
{
    CharacterStatus* actor = this->actorCharacterStatus_;
    this->prevActorCharacterStatus_ = actor;
    for (int i = 0; i < 18; i++) {
        this->saveTargetCharacterStatus_[i] = this->targetCharacterStatus_[i];
    }
    this->saveTargetCount_ = this->targetCount_;
    this->unknown0F4_ = this->actionIndex_;
    actor->haveStatusInfo_.execStartOfActor();
    this->actorCharacterStatus_->haveStatusInfo_.clearUseActionEffectValue();
    for (int i = 0; i < this->targetCount_; i++) {
        CharacterStatus* target = this->targetCharacterStatus_[i];
        target->haveStatusInfo_.clearUseActionEffectValue();
        if (!target->haveStatusInfo_.isDeath()) {
            target->haveStatusInfo_.setConditionAliveAction(true);
        } else {
            target->haveStatusInfo_.setConditionAliveAction(false);
        }
    }
    this->setTargetForBakuretsuken();
}

THUMB void status::UseActionParam::setPostAction()
{
    CharacterStatus* actor = this->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isManeMane()) {
        actor->haveStatusInfo_.setManeMane(false);
        actor->haveStatusInfo_.maneManeActionIndex_ = 0;
        actor->selectedGroup_ = UseActionFlag::maneManeGroup_;
    }
    if (this->actorCharacterStatus_->getSelectCommand() == 3 || this->actorCharacterStatus_->getSelectCommand() == 4) {
        BaseHaveItem* bag = this->useBaseHaveItem_;
        if (bag) {
            int index = this->actorCharacterStatus_->selectIndex_;
            if (UseItem::isLost(bag->getItem(index)) && this->unknown658_) {
                this->useBaseHaveItem_->del(index);
            }
        } else {
            int index = this->actorCharacterStatus_->sortIndex_;
            if (UseItem::isLost(this->actorCharacterStatus_->haveStatusInfo_.haveItem_.getItem(index)) && this->unknown658_) {
                BaseHaveItem& haveItem = this->actorCharacterStatus_->haveStatusInfo_.haveItem_;
                haveItem.del(index);
            }
        }
    }
}

THUMB void status::UseActionParam::setTargetForBakuretsuken()
{
    bool flag = false;
    int actionIndex = this->actionIndex_;
    if (actionIndex == 0x84) {
        flag = true;
    }
    if (actionIndex == 0x1b9) {
        flag = true;
    }
    if (actionIndex == 0xdd) {
        flag = true;
    }
    if (actionIndex == 0x104) {
        flag = true;
    }
    if (actionIndex == 0x98) {
        flag = true;
    }
    if (flag) {
        DssRand::rand(this->targetCount_);
        CharacterStatus* target;
        if (this->actorCharacterStatus_->characterType_ == PLAYER) {
            target = g_Monster.getMonsterStatusRandomForAlive();
        } else {
            target = PartyStatusUtility::getPlayerStatusRandomForAlive();
        }
        this->clearTargetCharacterStatus();
        this->targetCharacterStatus_[0] = target;
        this->targetCount_ = 1;
        this->saveTargetCharacterStatus_[this->currentTarget_] = this->targetCharacterStatus_[this->currentTarget_];
    }
}

THUMB void status::UseActionParam::setTargetForSpecialAll()
{
}
