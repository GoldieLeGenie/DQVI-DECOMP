#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskJobLevelup.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/UseAction.hpp"
#include "main/text/TextAPI.hpp"

btl::BattleTaskJobLevelup btl::g_BattleTaskJobLevelup;
btl::BattleTaskJobLv1 btl::g_BattleTaskJobLv1;

void btl::BattleExecJobLevelup00::initialize()
{
    TextAPI::setMACRO0(0xd8, 0xa0000000, job_);
    TextAPI::setMACRO1(0xd8, 0xa0000000, job_);
    TextAPI::setMACRO2(0xd8, 0xa0000000, job_ + 0xc8);
    TextAPI::setMACRO0(0x109, 0xa0000000, (job_ - 1) * 8 + 0x18 + jobLevel_);
    TextAPI::setMACRO1(0x109, 0xa0000000, (job_ - 1) * 8 + 0x18 + jobLevel_);
    TextAPI::setMACRO2(0x109, 0xa0000000, (job_ - 1) * 8 + 0xe0 + jobLevel_);
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
    if (job_ == JOB_GADABOUT) {
        BattleMessage::setMessageBattleEnd(0xc3951, 0xc394f, 0, 0, true);
    } else {
        BattleMessage::setMessageBattleEnd(0xc3951, 0, 0, 0, true);
    }
    BattleAutoFeed::setMessageSend();
}

int btl::BattleExecJobLevelup00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecJobLevelup01::initialize()
{
    index_ = 0;
    nextAction();
}

int btl::BattleExecJobLevelup01::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        if (action_[index_] == 0) {
            return true;
        }
        nextAction();
    }
    return false;
}

void btl::BattleExecJobLevelup01::nextAction()
{
    if (action_[index_] != 0) {
        int word = status::UseAction::getWordDBIndex(action_[index_]);
        TextAPI::setMACRO0(0x11, 0x70000000, word);
        TextAPI::setMACRO0(0, 0x70000000, word);
        TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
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
        BattleAutoFeed::setMessageSend();
        index_++;
    }
    if (action_[index_] != 0) {
        if (nextMessage_ == 0) {
            BattleAutoFeed::setDisableCursor(true);
        } else {
            BattleAutoFeed::setDisableCursor(false);
        }
    }
}

void btl::BattleExecJobLevelup01b::initialize()
{
    index_ = 0;
}

int btl::BattleExecJobLevelup01b::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        if (action_[index_] == 0) {
            return true;
        }
        nextAction();
    }
    return false;
}

void btl::BattleExecJobLevelup01b::nextAction()
{
    if (action_[index_] != 0) {
        int word = status::UseAction::getWordDBIndex(action_[index_]);
        TextAPI::setMACRO0(0x11, 0x70000000, word);
        TextAPI::setMACRO0(0, 0x70000000, word);
        TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
        switch (status::UseAction::getActionType(action_[index_])) {
        case 1:
        case 3:
            BattleMessage::setMessageBattleEnd(0xc3eba, 0, 0, 0, true);
            break;
        case 2:
        case 4:
            BattleMessage::setMessageBattleEnd(0xc3ebc, 0, 0, 0, true);
            break;
        }
        BattleAutoFeed::setMessageSend();
        if (nextMessage_ == 0) {
            BattleAutoFeed::setDisableCursor(true);
        } else {
            BattleAutoFeed::setDisableCursor(false);
        }
        index_++;
    }
}

void btl::BattleTaskJobLevelup::initialize_user()
{
    setParameter();
}

void btl::BattleTaskJobLevelup::terminate_user()
{
}

void btl::BattleTaskJobLevelup::interruptResister(int index)
{
    if (status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveJob_.isLevelup()) {
        rewind();
        setParameter();
    }
}

int btl::BattleTaskJobLevelup::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

void btl::BattleTaskJobLevelup::setParameter()
{
    status::g_Party.getPlayerStatus(player_).haveStatusInfo_.levelupJob(0);
    int spell = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveAction_.getRememberingAction();
    resister(0, &exec00_);
    int playerIndex = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveStatus_.playerIndex_;
    exec00_.playerIndex_ = playerIndex;
    exec00_.job_ = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveJob_.job_;
    exec00_.jobLevel_ = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveJob_.getJobLevel(JOB_NONE);
    if (spell != 0) {
        resister(1, &exec01_);
        exec01_.action_[0] = spell;
        exec01_.action_[1] = status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveAction_.getRememberingAction();
        exec01_.action_[2] = 0;
        exec01_.playerIndex_ = playerIndex;
    }
    exec01_.nextMessage_ = nextMessage_;
    if (!status::g_Party.getPlayerStatus(player_).haveStatusInfo_.haveJob_.isLevelup()) {
        exec01_.nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskJobLevelupAll::initialize_user()
{
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCount();
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveJob_.isLevelup()) {
            jobLevelup_[index].player_ = i;
            resister(index, &jobLevelup_[index]);
            jobLevelup_[index].nextMessage_ = 1;
            index++;
        }
    }
    if (index != 0) {
        jobLevelup_[index - 1].nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskJobLevelupAll::terminate_user()
{
}

int btl::BattleTaskJobLevelupAll::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

void btl::BattleTaskJobLv1::initialize_user()
{
    int player = status::PartyStatusJobUtility::getFirstJobChangePlayer();
    int spell = status::g_Party.getPlayerStatus(player).haveStatusInfo_.haveAction_.getRememberingAction();
    if (spell != 0) {
        resister(0, &exec_);
        exec_.action_[0] = spell;
        exec_.action_[1] = status::g_Party.getPlayerStatus(player).haveStatusInfo_.haveAction_.getRememberingAction();
        exec_.action_[2] = 0;
        exec_.playerIndex_ = status::g_Party.getPlayerStatus(player).haveStatusInfo_.haveStatus_.playerIndex_;
        exec_.nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskJobLv1::terminate_user()
{
}

int btl::BattleTaskJobLv1::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

void btl::BattleTaskJobLv1All::initialize_user()
{
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCount();
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isRemembering()) {
            jobLv1_[index].player_ = i;
            resister(index, &jobLv1_[index]);
            jobLv1_[index].nextMessage_ = 1;
            jobLv1_[index].nextMessage_ = nextMessage_;
            index++;
        }
    }
}

void btl::BattleTaskJobLv1All::terminate_user()
{
}

int btl::BattleTaskJobLv1All::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
