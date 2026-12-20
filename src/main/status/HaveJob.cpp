#include "main/status/HaveJob.hpp"
#include "main/status/PlayerData.hpp"
#include "main/leveldata/PlayerJob.hpp"
#pragma always_inline off

inline dq6::level::PlayerJob* dq6::level::PlayerJob::getRecord(int index)
{
    return (PlayerJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB void status::HaveJob::setup(int index)
{
    clear();
    *this = PlayerDataAll::playerData_[index].haveJob_;
    playerIndex_ = index;
}

THUMB void status::HaveJob::cleanup()
{
    PlayerDataAll::playerData_[playerIndex_].haveJob_ = *this;
}

THUMB void status::HaveJob::clear()
{
    job_ = JOB_NONE;
    for (int i = 0; i < JOB_MAX; i++) {
        level_[i] = 0;
        battleCount_[i] = 0;
    }
}

THUMB void status::HaveJob::change(DQ6_PLAYER_JOB job)
{
    job_ = job;
    if (level_[job_] == 0) {
        level_[job] = 1;
        battleCount_[job] = 0;
    }
}

THUMB bool status::HaveJob::levelup(int level)
{
    if (level == 0) {
        if (isLevelup()) {
            level_[job_]++;
            return true;
        }
    } else if (level != level_[job_] && level_[job_] < LEVEL_MAX) {
        battleCount_[job_] = getNextLevelExp();
        level_[job_]++;
        return true;
    }
    return false;
}

THUMB bool status::HaveJob::isLevelup()
{
    if (job_ != JOB_NONE && level_[job_] < LEVEL_MAX) {
        unsigned short exp = getExp(job_, level_[job_] + 1);
        if (battleCount_[job_] >= exp) {
            return true;
        }
    }
    return false;
}

THUMB void status::HaveJob::setJobLevel(DQ6_PLAYER_JOB job, int level)
{
    level_[job] = level;
    battleCount_[job] = (unsigned char)getExp(job, level);
}

THUMB int status::HaveJob::getJobLevel(DQ6_PLAYER_JOB job)
{
    if (job == JOB_NONE) {
        return level_[job_];
    } else {
        return level_[job];
    }
}

THUMB int status::HaveJob::getJobLevel(DQ6_PLAYER_JOB job) const
{
    if (job == JOB_NONE) {
        return level_[job_];
    } else {
        return level_[job];
    }
}

THUMB int status::HaveJob::getBattleCountJobLevelup()
{
    int level = level_[job_] + 1;
    if (level <= 1) level = 1;
    if (level >= LEVEL_MAX) level = LEVEL_MAX;
    return getExp(job_, level) - battleCount_[job_];
}

THUMB int status::HaveJob::getNextLevelExp()
{
    int level = level_[job_] + 1;
    if (level <= 1) level = 1;
    if (level >= LEVEL_MAX) level = LEVEL_MAX;
    return getExp(job_, level);
}

THUMB int status::HaveJob::getExp(DQ6_PLAYER_JOB job, int level)
{
    using dq6::level::PlayerJob;
    switch (level) {
    case 1: return 0;
    case 2: return PlayerJob::getRecord(job)->expLevel2;
    case 3: return PlayerJob::getRecord(job)->expLevel3;
    case 4: return PlayerJob::getRecord(job)->expLevel4;
    case 5: return PlayerJob::getRecord(job)->expLevel5;
    case 6: return PlayerJob::getRecord(job)->expLevel6;
    case 7: return PlayerJob::getRecord(job)->expLevel7;
    case 8: return PlayerJob::getRecord(job)->expLevel8;
    }
    return 0;
}

THUMB short status::HaveJob::getEffectStrength(short value)
{
    if (job_ != JOB_NONE) {
        value = value * dq6::level::PlayerJob::getRecord(job_)->strengthRate / 100;
        if (value <= 0) value = 0;
        if (value >= 500) value = 500;
    }
    return value;
}

THUMB short status::HaveJob::getEffectAgility(short value)
{
    if (job_ != JOB_NONE) {
        value = value * dq6::level::PlayerJob::getRecord(job_)->agilityRate / 100;
        if (value <= 0) value = 0;
        if (value >= 500) value = 500;
    }
    return value;
}

THUMB short status::HaveJob::getEffectProtection(short value)
{
    if (job_ != JOB_NONE) {
        value = value * dq6::level::PlayerJob::getRecord(job_)->protectionRate / 100;
        if (value <= 0) value = 0;
        if (value >= 500) value = 500;
    }
    return value;
}

THUMB short status::HaveJob::getEffectWisdom(short value)
{
    if (job_ != JOB_NONE) {
        value = value * dq6::level::PlayerJob::getRecord(job_)->wisdomRate / 100;
        if (value <= 0) value = 0;
        if (value >= 500) value = 500;
    }
    return value;
}

THUMB short status::HaveJob::getEffectCool(short value)
{
    if (job_ != JOB_NONE) {
        value = value * dq6::level::PlayerJob::getRecord(job_)->coolRate / 100;
        if (value <= 0) value = 0;
        if (value >= 500) value = 500;
    }
    return value;
}
