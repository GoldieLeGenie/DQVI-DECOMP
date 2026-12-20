#include "main/status/PlayerData.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/PlayerJob.hpp"
#include "main/leveldata/PlayerData1.hpp"
#include "main/text/TextAPI.hpp"
#pragma always_inline off

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}
inline dq6::level::PlayerJob* dq6::level::PlayerJob::getRecord(int index)
{
    return (PlayerJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB void status::PlayerData::setup(bool flag, int kind, int index, int offset)
{
    if (kind == 0) return;
    flag_.clear();
    index_ = index;
    kindIndex_ = kind;
    dq6::level::CharacterInitData* data = dq6::level::CharacterInitData::getRecord(kindIndex_);
    baseStatus_.clear();
    int level = data->level;
    baseStatus_.level_ = level;
    baseStatus_.setStrength(data->strength);
    baseStatus_.setAgility(data->agility);
    baseStatus_.setProtection(data->vitality);
    baseStatus_.setWisdom(data->intelligence);
    baseStatus_.setCool(data->cool);
    int hp = data->HP;
    baseStatus_.setHp(hp);
    baseStatus_.setHpMax(hp);
    baseStatus_.setHpMaxOrg(hp);
    short mp = data->MP;
    if (mp == 255) {
        baseStatus_.mp_ = 1000;
        baseStatus_.mpMax_ = 1000;
        baseStatus_.mpMaxOrg_ = 1000;
    } else {
        baseStatus_.setMp(mp);
        baseStatus_.setMpMax(mp);
        baseStatus_.setMpMaxOrg(mp);
    }
    baseStatus_.exp_ = data->exp;
    int characterKind = getCharacterKind();
    if (characterKind == 1 || characterKind == 2 || characterKind == 5) {
        nextLevelExp_ = HaveStatus::getLevelupData(index, level + 1)->exp;
    }
    haveItem_.clear();
    if (data->weapon != 0) {
        haveItem_.setEquipment(haveItem_.add(data->weapon));
    }
    if (data->armor != 0) {
        haveItem_.setEquipment(haveItem_.add(data->armor));
    }
    if (data->shield != 0) {
        haveItem_.setEquipment(haveItem_.add(data->shield));
    }
    if (data->hat != 0) {
        haveItem_.setEquipment(haveItem_.add(data->hat));
    }
    haveAction_.clear();
    haveAction_.setup(index_, 1);
    haveAction_.level_ = level;
    {
        int battle = data->battle1;
        int normal = data->normal1;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle2;
        int normal = data->normal2;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle3;
        int normal = data->normal3;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle4;
        int normal = data->normal4;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle5;
        int normal = data->normal5;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle6;
        int normal = data->normal6;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle7;
        int normal = data->normal7;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    {
        int battle = data->battle8;
        int normal = data->normal8;
        if (battle != 0 || normal != 0) haveAction_.add(battle, normal, true);
    }
    if (data->battle9 != 0) haveAction_.add(data->battle9, 0, true);
    if (data->battle10 != 0) haveAction_.add(data->battle10, 0, true);
    if (data->battle11 != 0) haveAction_.add(data->battle11, 0, true);
    if (data->battle12 != 0) haveAction_.add(data->battle12, 0, true);
    if (data->battle13 != 0) haveAction_.add(data->battle13, 0, true);
    if (data->battle14 != 0) haveAction_.add(data->battle14, 0, true);
    if (data->battle15 != 0) haveAction_.add(data->battle15, 0, true);
    haveEquipment_.setup(&haveItem_);
    haveJob_.clear();
    {
        int jobLevel = (char)((data->byte_1 & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)1);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[0] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)2);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[0] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)3);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[1] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)4);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[1] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)5);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[2] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)6);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[2] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)7);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[3] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)8);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[3] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)9);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[4] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)10);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[4] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)11);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[5] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)12);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[5] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)13);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[6] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)14);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[6] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)15);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[7] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)16);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[7] & 0xf0) >> 4);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)17);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    {
        int jobLevel = (char)((data->jobLevelBytes_[8] & 0x0f) >> 0);
        if (jobLevel != 0) {
            haveJob_.change((DQ6_PLAYER_JOB)18);
            for (int i = 1; i < jobLevel + 1; i++) haveJob_.levelup(i);
        }
    }
    if (haveJob_.job_ != JOB_NONE) {
        baseStatus_.setHpMax(dq6::level::PlayerJob::getRecord(haveJob_.job_)->hpMaxRate * baseStatus_.hpMaxOrg_ / 100);
        baseStatus_.setMpMax(dq6::level::PlayerJob::getRecord(haveJob_.job_)->mpMaxRate * baseStatus_.mpMaxOrg_ / 100);
    }
    command_ = 5;
    if (flag) {
        dss::memset(name_, 0, 26);
        TextAPI::extractText(name_, 512, 0x50000000, index + 500);
        int macro = TextAPI::getMacroStat();
        if (macro & MST_MALE) nameBasedSex_ = 0;
        if (macro & MST_FEMALE) nameBasedSex_ = 1;
    }
    nameChanged_ = 0;
}

THUMB void status::PlayerData::setNameString(char* name)
{
    dss::strcpy(name_, name);
}
