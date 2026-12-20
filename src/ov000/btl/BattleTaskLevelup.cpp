#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskLevelup.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/text/TextAPI.hpp"

btl::BattleTaskLevelup btl::g_BattleTaskLevelup;

static status::BaseStatus& getDiffStatus(status::PlayerStatus& player);

void btl::BattleExecLevelup::initialize()
{
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
    TextAPI::setMACRO0(0x50, 0xf0000000, level_);
    BattleMessage::setMessageBattleEnd(0xc3940, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
}

int btl::BattleExecLevelup::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupMaxHp::initialize()
{
    if (value_ != 0) {
        TextAPI::setMACRO0(0x4d, 0xf0000000, value_);
        BattleMessage::setMessageBattleEnd(0xc3942, 0, 0, 0, true);
        BattleAutoFeed::setMessageSend();
    }
}

int btl::BattleExecLevelupMaxHp::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupMaxMp::initialize()
{
    if (value_ != 0) {
        TextAPI::setMACRO0(0x51, 0xf0000000, value_);
        BattleMessage::setMessageBattleEnd(0xc3944, 0, 0, 0, true);
        BattleAutoFeed::setMessageSend();
    }
}

int btl::BattleExecLevelupMaxMp::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupAbility::initialize()
{
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
    BattleMessage::setMessageBattleEnd(0xc3946, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
}

int btl::BattleExecLevelupAbility::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupStatus::initialize()
{
    TextAPI::setMACRO1(0x52, 0xf0000000, strength_);
    TextAPI::setMACRO2(0x52, 0xf0000000, agility_);
    TextAPI::setMACRO3(0x52, 0xf0000000, protection_);
    TextAPI::setMACRO4(0x52, 0xf0000000, wisdom_);
    TextAPI::setMACRO5(0x52, 0xf0000000, cool_);
    if (status::HaveAction::isBattleMode()) {
        BattleMessage::setMessageBattleEnd(0xc3948, 0, 0, 0, true);
    }
    BattleAutoFeed::setMessageSend();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleExecLevelupStatus::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupSpell::initialize()
{
    index_ = 0;
    BattleAutoFeed::setMessageSend();
}

int btl::BattleExecLevelupSpell::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend() && action_[index_] == 0) {
        return true;
    }
    return false;
}

void btl::BattleExecLevelupSpell::execute()
{
    if (action_[index_] != 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
        int word = status::UseAction::getWordDBIndex(action_[index_]);
        TextAPI::setMACRO0(0x11, 0x70000000, word);
        TextAPI::setMACRO0(0, 0x70000000, word);
        switch (status::UseAction::getActionType(action_[index_])) {
        case 1:
        case 3:
            BattleMessage::setMessageBattleEnd(0xc394a, 0, 0, 0, true);
            break;
        case 2:
        case 4:
            BattleMessage::setMessageBattleEnd(0xc394c, 0, 0, 0, true);
            break;
        }
        index_++;
    }
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

void btl::BattleExecLevelupBgm::initialize()
{
    count_ = 1;
    SoundManager::interrupt_ = 1;
    SoundManager::playBgm(0x2a, 0);
}

int btl::BattleExecLevelupBgm::isEnd()
{
    if (count_ > 180) {
        return true;
    }
    count_++;
    return false;
}

void btl::BattleTaskLevelup::initialize_user()
{
    setParameter();
}

void btl::BattleTaskLevelup::terminate_user()
{
}

void btl::BattleTaskLevelup::interruptResister(int index)
{
    if (status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.isLevelup()) {
        rewind();
        setParameter();
    }
}

void btl::BattleTaskLevelup::setParameter()
{
    status::g_Party.getPlayerStatus(player_).haveStatusInfo_.levelup(0);
    getDiffStatus(status::g_Party.getPlayerStatus(player_));
    levelup_.playerIndex_ = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.playerIndex_;
    levelup_.level_ = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.level_;
    int spell = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveAction_.getRememberingAction();
    resister(0, &bgm_);
    resister(1, &levelup_);
    resister(2, &maxHp_);
    resister(3, &maxMp_);
    resister(4, &ability_);
    resister(5, &status_);
    spell_.nextMessage_ = 1;
    status_.nextMessage_ = 1;
    if (!status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.isLevelup()) {
        if (spell != 0) {
            spell_.nextMessage_ = nextMessage_;
        } else {
            status_.nextMessage_ = nextMessage_;
        }
    }
    int playerIndex = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.playerIndex_;
    status::BaseStatus& diff = getDiffStatus(status::g_Party.getPlayerStatus(player_));
    maxHp_.value_ = diff.hpMax_;
    maxMp_.value_ = diff.mpMax_;
    ability_.playerIndex_ = playerIndex;
    status_.setStatus(diff.strength_, diff.agility_, diff.protection_, diff.wisdom_, diff.cool_);
    if (spell != 0) {
        resister(6, &spell_);
        spell_.playerIndex_ = playerIndex;
        spell_.action_[0] = spell;
        spell_.action_[1] = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveAction_.getRememberingAction();
        spell_.action_[2] = 0;
        spell_.action_[3] = 0;
        spell_.action_[4] = 0;
    }
}

static status::BaseStatus& getDiffStatus(status::PlayerStatus& player)
{
    return status::HaveStatus::diffStatus_;
}

int btl::BattleTaskLevelup::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

void btl::BattleTaskLevelupAll::initialize_user()
{
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCount();
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.isLevelup()) {
            levelup_[index].player_ = i;
            resister(index, &levelup_[index]);
            levelup_[index].nextMessage_ = 1;
            index++;
        }
    }
    if (index != 0) {
        levelup_[index - 1].nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskLevelupAll::terminate_user()
{
}

int btl::BattleTaskLevelupAll::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
