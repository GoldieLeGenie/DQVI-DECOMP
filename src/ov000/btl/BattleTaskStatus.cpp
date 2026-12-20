#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskEncount.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextAPI.hpp"

inline int btl::Encount::getMonsterCount(int group) { return monsterCount_[group]; }

void btl::BattleExecStatus::initialize()
{
    message_ = 0;
    setupLast();
    group_ = 0;
    end_ = 0;
}

int btl::BattleExecStatus::isEnd()
{
    if ((BattleAutoFeed::isEndMessage() || message_ == 0) && isNext()) {
        return true;
    }
    return false;
}

void btl::BattleExecStatus::setupLast()
{
    index_ = 0;
    count_ = status::g_Monster.getCount();
}

bool btl::BattleExecStatus::isNext()
{
    message_ = 0;
    bool all = true;
    for (int i = 0; i < count_; i++) {
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
            all = false;
        }
    }
    if (all) {
        if (end_ != 0) {
            return true;
        }
        if (Encount::getSingleton()->getMonsterCount(1) != 0) {
            TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
            BattleMessage::openEncountMessage();
            BattleMessage::addEncountMessage(0xc390e);
            message_ = 1;
        } else {
            TextAPI::setMACRO0(0xd, 0x60000000, status::g_Monster.getMonsterStatus(0).characterIndex_);
            BattleMessage::openEncountMessage();
            if (count_ == 1) {
                BattleMessage::addEncountMessage(0xc390a);
            } else {
                BattleMessage::addEncountMessage(0xc390c);
            }
            message_ = 1;
        }
        end_ = 1;
        return false;
    }
    int monster = 0;
    for (int group = group_; group < 4; group++) {
        if (status::g_Monster.getMonsterCountInGroup(group) == 0) {
            continue;
        }
        int allInGroup = true;
        int sleep = 0;
        for (int i = 0; i < count_; i++) {
            if (group == status::g_Monster.getMonsterStatus(i).characterGroup_) {
                if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                    allInGroup = false;
                } else {
                    sleep++;
                }
                monster = status::g_Monster.getMonsterStatus(i).characterIndex_;
            }
        }
        if (allInGroup && sleep > 1) {
            TextAPI::setMACRO0(0xd, 0x60000000, monster);
            BattleMessage::openEncountMessage();
            BattleMessage::addEncountMessage(0xc390c);
            message_ = 1;
            group_ = group + 1;
            return false;
        }
        for (int i = index_; i < count_; i++) {
            if (group == status::g_Monster.getMonsterStatus(i).characterGroup_ &&
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                int index = status::g_Monster.getMonsterStatus(i).characterIndex_;
                if (status::g_Monster.isSingled(index)) {
                    TextAPI::setMACRO0(0xd, 0x60000000, index);
                } else {
                    TextAPI::setMACRO0(0xd, 0x60000000, index, status::g_Monster.getMonsterStatus(i).sortIndex_);
                }
                BattleMessage::openEncountMessage();
                BattleMessage::addEncountMessage(0xc390a);
                message_ = 1;
                index_ = i + 1;
                return false;
            }
        }
    }
    return true;
}

void btl::BattleTaskStatus::initialize_user()
{
    status::g_Party.reflectBattleGold();
    resister(0, &exec_);
}

void btl::BattleTaskStatus::terminate_user()
{
    status::g_Party.battleGold_ = 0;
}

int btl::BattleTaskStatus::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
