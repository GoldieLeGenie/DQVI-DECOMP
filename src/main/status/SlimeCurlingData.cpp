#include "main/status/SlimeCurlingData.hpp"

#pragma always_inline off

THUMB inline status::SlimeCurlingData::SlimeCurlingData() : playFlag_(0) {}

status::SlimeCurlingData status::g_SlimeCurlingData;

THUMB void status::SlimeCurlingData::initialize()
{
    playFlag_ = 0;
    playFlag_ |= 1;
    stage_ = 1;
    for (int i = 0; i < STAGE_MAX; i++) {
        maxScore_[i] = 0;
        playCount_ = 0;
    }
}

THUMB void status::SlimeCurlingData::setPlayFlag(int stage)
{
    playFlag_ |= 1 << stage;
}

THUMB bool status::SlimeCurlingData::isPlayFlag(int stage)
{
    return (playFlag_ & (1 << stage)) ? true : false;
}

THUMB unsigned short status::SlimeCurlingData::getMaxScore(int stage)
{
    return maxScore_[stage];
}

THUMB void status::SlimeCurlingData::setScore(unsigned short score)
{
    score_ = score;
    if (score_ > maxScore_[stage_]) {
        maxScore_[stage_] = score_;
    }
}

THUMB void status::SlimeCurlingData::setMaxScore(int stage, unsigned short score)
{
    maxScore_[stage] = score;
}

THUMB void status::SlimeCurlingData::addPlayCount()
{
    playCount_++;
}
