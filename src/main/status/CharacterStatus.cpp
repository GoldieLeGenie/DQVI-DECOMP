#include "main/status/CharacterStatus.hpp"
#include "main/leveldata/CharacterInitData.hpp"


#pragma always_inline off
inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

#pragma thumb on
inline bool status::HaveStatus::isBattleNpc() const
{
    int flag = (playerType_ == TYPE_BATTLENPC || playerType_ == TYPE_CALLBACKMONSTER);
    if (flag) {
        return true;
    }
    return false;
}

THUMB status::CharacterStatus::CharacterStatus() : characterIndex_(-1), unused_598(0)
{
}

THUMB status::CharacterStatus::~CharacterStatus()
{
}

THUMB bool status::CharacterStatus::isActionEnable()
{
    return haveStatusInfo_.isActionEnable();
}

THUMB bool status::CharacterStatus::isActionEnableWithoutDragoram()
{
    return haveStatusInfo_.isActionEnableWithoutDragoram();
}

THUMB void status::CharacterStatus::setup(CharacterType type, int group, int index)
{
    characterIndex_ = (short)index;
    characterGroup_ = (short)group;
    characterType_ = type;
    maneManePartner_ = 0;
    if (type == PLAYER) {
        haveStatusInfo_.setup(index, true);
        haveBattleStatus_.setup(PLAYER, characterIndex_);
        haveBattleStatus_.haveStatusInfo_ = &haveStatusInfo_;
        haveMonsterAction_.haveStatusInfo_ = &haveStatusInfo_;
        if (haveStatusInfo_.haveStatus_.isBattleNpc()) {
            haveMonsterAction_.setup(MONSTER, 0, dq6::level::CharacterInitData::getRecord(characterIndex_)->actionMonsterID);
        } else {
            haveMonsterAction_.setup(PLAYER, 0, characterIndex_);
        }
        if (index == 8) {
            haveBattleStatus_.dragon_ = 1;
        }
        if (!haveStatusInfo_.haveStatus_.isBattleNpc() && haveStatusInfo_.haveStatus_.playerType_ != HaveStatus::TYPE_CALLBACKMONSTER) {
            haveBattleStatus_.brains_ = 0;
        }
        arrayIndex_ = index;
    }
    if (type == MONSTER) {
        haveStatusInfo_.setup(index, false);
        haveBattleStatus_.setup(MONSTER, index);
        haveBattleStatus_.haveStatusInfo_ = &haveStatusInfo_;
        haveMonsterAction_.haveStatusInfo_ = &haveStatusInfo_;
        haveMonsterAction_.setup(MONSTER, group, index);
    }
}

THUMB void status::CharacterStatus::changeMonster(int index)
{
    haveBattleStatus_.newBaseChangeMonster(index);
    haveMonsterAction_.setup(characterType_, characterGroup_, index);
}

THUMB void status::CharacterStatus::newBaseChangeMonsterWithHpMp(int index)
{
    int hp = haveStatusInfo_.getHp();
    int mp = haveStatusInfo_.getMp();
    haveBattleStatus_.newBaseChangeMonster(index);
    haveStatusInfo_.setHp(hp);
    haveStatusInfo_.setMp(mp);
    haveMonsterAction_.setup(characterType_, characterGroup_, index);
}

THUMB void status::CharacterStatus::changeMonsterFromPlayer(int index)
{
    dragoram_ = 1;
    int hp = haveStatusInfo_.getHp();
    int mp = haveStatusInfo_.getMp();
    haveBattleStatus_.newBaseChangeMonsterDragoram(index);
    haveStatusInfo_.setHp(hp);
    haveStatusInfo_.setMp(mp);
    haveMonsterAction_.setup(MONSTER, characterGroup_, index);
}

THUMB void status::CharacterStatus::changeMonsterReverse()
{
    if (dragoram_) {
        dragoram_ = 1;
        haveBattleStatus_.newBaseChangeMonsterDragoramReverse();
        if (characterType_ == PLAYER) {
            haveStatusInfo_.setupActionDefence();
        } else if (characterType_ == MONSTER) {
            haveStatusInfo_.setupActionDefence(characterIndex_, false);
        }
        if (haveStatusInfo_.haveStatus_.isBattleNpc()) {
            haveMonsterAction_.setup(MONSTER, characterGroup_, dq6::level::CharacterInitData::getRecord(characterIndex_)->actionMonsterID);
        } else {
            haveMonsterAction_.setup(PLAYER, characterGroup_, characterIndex_);
        }
    }
}

THUMB void status::CharacterStatus::execEndOfRound()
{
    setActionCommand(NoSelect, 0, 0, 0);
    selectedGroup_ = 0;
    selectedTargetStatus_ = NULL;
    maneManePartner_ = 0;
    haveStatusInfo_.execEndOfRound();
}

THUMB void status::CharacterStatus::execEndOfTurn()
{
}

THUMB void status::CharacterStatus::execEndOfBattle()
{
    if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        changeMonsterReverse();
        haveStatusInfo_.statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM);
    }
    if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
        haveStatusInfo_.statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_ASTORON2);
    }
    if (haveStatusInfo_.isCloseDoor()) {
        haveStatusInfo_.setCloseDoor(false);
        StatusChange::cleanupCloseDoor();
    }
    haveStatusInfo_.statusChange_.execEndOfBattle();
    haveStatusInfo_.execEndOfBattle();
    selectCommand_ = NoSelect;
    selectIndex_ = 0;
    selectedGroup_ = 0;
    selectedTargetStatus_ = NULL;
    actionIndex_ = 0;
    selectItemIndex_ = 0;
    sortIndex_ = 0;
    maneManePartner_ = 0;
}

THUMB void status::CharacterStatus::execDeath()
{
    if (haveStatusInfo_.isDeath()) {
        if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
            changeMonsterReverse();
            haveStatusInfo_.statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM);
        }
        if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
            haveStatusInfo_.statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_ASTORON2);
        }
        if (haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            haveStatusInfo_.statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_ASTORON);
        }
        if (haveStatusInfo_.isCloseDoor()) {
            haveStatusInfo_.setCloseDoor(false);
            StatusChange::cleanupCloseDoor();
        }
        haveStatusInfo_.execDeath();
        selectCommand_ = NoSelect;
        selectIndex_ = 0;
        selectedGroup_ = 0;
        selectedTargetStatus_ = NULL;
        actionIndex_ = 0;
        selectItemIndex_ = 0;
        sortIndex_ = 0;
        haveStatusInfo_.setStrawOneTarget(false);
        maneManePartner_ = 0;
    }
}

THUMB void status::CharacterStatus::execDeathAfterAction()
{
    haveStatusInfo_.execDeathAfterAction();
}

THUMB void status::CharacterStatus::setActionCommand(SelectCommand command, int index, int actionIndex, int itemIndex)
{
    selectCommand_ = command;
    selectIndex_ = index;
    sortIndex_ = index;
    actionIndex_ = actionIndex;
    selectItemIndex_ = itemIndex;
    haveMonsterAction_.setActionIndex(actionIndex);
}

THUMB void status::CharacterStatus::setActionCommandTarget(int group, int target)
{
    selectedGroup_ = group;
    selectedTarget_ = target;
}

THUMB void status::CharacterStatus::setActionCommandTarget(int group, CharacterStatus* target)
{
    selectedGroup_ = group;
    selectedTargetStatus_ = target;
}

THUMB void status::CharacterStatus::setSelectCommand(SelectCommand command, int index)
{
    selectCommand_ = command;
    selectIndex_ = index;
}

THUMB SelectCommand status::CharacterStatus::getSelectCommand()
{
    return selectCommand_;
}

THUMB void status::CharacterStatus::clearSelectCommand()
{
    selectCommand_ = NoSelect;
    selectedTarget_ = -1;
    selectedGroup_ = -1;
}
