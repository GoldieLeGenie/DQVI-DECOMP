#pragma ipa file
#include "ov000/btl/BattleFinishTask.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/SlimeArenaData.hpp"

#pragma thumb on

void btl::BattleFinishTask::initialize_user()
{
    status::PartyStatusJobUtility::setJobSteal();
    int escape = status::DeadMonsterCollection::getSingleton()->escapeCount_;
    int beat = status::DeadMonsterCollection::getSingleton()->beatCount_;
    int type;
    if (status::DeadMonsterCollection::getSingleton()->takeUpCount_ != 0 && beat == 0) {
        type = 1;
    } else if (escape != 0 && beat == 0) {
        type = 2;
    } else {
        type = 0;
    }
    int index = 0;
    int last = LastDefeat;
    if (type == 0) {
        resister(index, &defeatMonster_);
        defeatMonster_.nextMessage_ = last;
        index++;
    } else if (type == 1) {
        resister(index, &monsterDisappear_);
        monsterDisappear_.nextMessage_ = last;
        index++;
    } else if (type == 2) {
        resister(index, &monsterEscape_);
        index++;
    }
    if (status::g_SlimeArenaData.arenaBattle_ != 0) {
        status::g_SlimeArenaData.checkArenaVictory();
        defeatMonster_.nextMessage_ = 0;
        return;
    }
    if (type == 0) {
        status::PartyStatusUtility::reflectBattleExp(true);
    } else {
        status::PartyStatusUtility::reflectBattleExp(false);
    }
    if (status::g_Party.getBattleExp() != 0) {
        last = LastExp;
        resister(index, &exp_);
        exp_.nextMessage_ = 1;
        index++;
    }
    if (status::PartyStatusUtility::getLevelupPlayer() != -1) {
        last = LastLevelup;
        resister(index, &levelup_);
        levelup_.nextMessage_ = 1;
        index++;
    }
    if (status::PartyStatusJobUtility::getJobLevelupPlayer() != -1) {
        last = LastJobLevelup;
        resister(index, &jobLevelup_);
        jobLevelup_.nextMessage_ = 1;
        index++;
    }
    if (status::PartyStatusJobUtility::getFirstJobChangePlayer() != -1) {
        last = LastJobLv1;
        resister(index, &jobLv1_);
        jobLv1_.nextMessage_ = 1;
        index++;
    }
    if (status::g_Party.getBattleGold() != 0) {
        last = LastGold;
        resister(index, &gold_);
        gold_.nextMessage_ = 1;
        index++;
    }
    if (type == 0) {
        if (status::PartyStatusJobUtility::isJobSteal()) {
            last = LastStealItem;
            resister(index, &stealItem_);
            stealItem_.nextMessage_ = 1;
        } else if (status::g_Monster.getDropItem() != 0) {
            last = LastItem;
            resister(index, &item_);
            item_.nextMessage_ = 1;
        }
    }
    switch (last) {
    case LastDefeat:
        defeatMonster_.nextMessage_ = 0;
        monsterDisappear_.nextMessage_ = 0;
        break;
    case LastExp:
        exp_.nextMessage_ = 0;
        break;
    case LastLevelup:
        levelup_.nextMessage_ = 0;
        break;
    case LastJobLevelup:
        jobLevelup_.nextMessage_ = 0;
        break;
    case LastJobLv1:
        jobLv1_.nextMessage_ = 0;
        break;
    case LastGold:
        gold_.nextMessage_ = 0;
        break;
    case LastStealItem:
        stealItem_.nextMessage_ = 0;
        break;
    case LastItem:
        item_.nextMessage_ = 0;
        break;
    }
}

void btl::BattleFinishTask::terminate_user()
{
}
