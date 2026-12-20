#include "main/status/ContestData.hpp"

#pragma always_inline off

status::ContestData status::g_ContestData;

THUMB status::ContestData::ContestData()
{
}

THUMB status::ContestData::~ContestData()
{
}

THUMB void status::ContestData::initialize()
{
    setupCharacter();
    setupJudgement();
    setupJudge();
    setupRandomJudge();
    entry_ = 1;
    otherContestMacro_ = 0;
}

THUMB void status::ContestData::setupCharacter()
{
    for (int i = 0; i < 4; i++) {
        character_[i].messageNo_ = 0;
        character_[i].cgNo_ = 0;
        character_[i].nameNo_ = 0;
    }
}

THUMB void status::ContestData::setupJudgement()
{
    playerWin_ = 0;
    contestPlayer_ = 0;
    bonusEquipIndex_ = 0;
    npcPoint_ = 0;
    winnerNpc_ = 0;
    for (int i = 0; i < 4; i++) {
        bonusEquip_[i] = 0;
    }
}

THUMB void status::ContestData::setupJudge()
{
    adjudicator_ = 0;
    adjudicatorMessageCount_ = 0;
    for (int i = 0; i < 5; i++) {
        adjudicatorMessage_[i] = 0;
    }
}

THUMB void status::ContestData::setupRandomJudge()
{
    randomJudgeMessageNo_[0] = 0;
    randomJudgeMessageNo_[1] = 0;
    randomJudgeCgNo_ = 0;
}

THUMB void status::ContestData::setRandomJudgeMessageNo(bool flag, int no)
{
    if (flag == true) {
        randomJudgeMessageNo_[0] = no;
    } else {
        randomJudgeMessageNo_[1] = no;
    }
}
