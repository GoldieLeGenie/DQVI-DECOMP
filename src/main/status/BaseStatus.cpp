#include "main/status/BaseStatus.hpp"

THUMB status::BaseStatus::BaseStatus()
{
    exp_ = 0;
    strength_ = 0;
    protection_ = 0;
    hp_ = 0;
    hpMax_ = 0;
    hpMaxOrg_ = 0;
    mp_ = 0;
    mpMax_ = 0;
    mpMaxOrg_ = 0;
    agility_ = 0;
    wisdom_ = 0;
    cool_ = 0;
}

THUMB status::BaseStatus::~BaseStatus()
{
}

THUMB void status::BaseStatus::clear()
{
    exp_ = 0;
    strength_ = 0;
    agility_ = 0;
    protection_ = 0;
    wisdom_ = 0;
    hp_ = 0;
    hpMax_ = 0;
    hpMaxOrg_ = 0;
    mp_ = 0;
    mpMax_ = 0;
    mpMaxOrg_ = 0;
    cool_ = 0;
}

THUMB void status::BaseStatus::setStrength(short strength)
{
    short result = strength;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    strength_ = result;
}

THUMB void status::BaseStatus::addStrength(short value)
{
    int result = strength_ + value;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    strength_ = result;
}

THUMB void status::BaseStatus::setAgility(short agility)
{
    short result = agility;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    agility_ = result;
}

THUMB void status::BaseStatus::addAgility(short value)
{
    int result = agility_ + value;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    agility_ = result;
}

THUMB void status::BaseStatus::setProtection(short protection)
{
    short result = protection;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    protection_ = result;
}

THUMB void status::BaseStatus::addProtection(short value)
{
    int result = protection_ + value;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    protection_ = result;
}

THUMB void status::BaseStatus::setWisdom(short wisdom)
{
    short result = wisdom;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    wisdom_ = result;
}

THUMB void status::BaseStatus::addWisdom(short value)
{
    int result = wisdom_ + value;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    wisdom_ = result;
}

THUMB void status::BaseStatus::setCool(short cool)
{
    short result = cool;
    if (result <= 0) {
        result = 0;
    }
    if (result >= PARAM_MAX) {
        result = PARAM_MAX;
    }
    cool_ = result;
}

THUMB void status::BaseStatus::setHp(short hp)
{
    short result = hp;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    hp_ = result;
}

THUMB void status::BaseStatus::setHpMax(short hpMax)
{
    short result = hpMax;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    hpMax_ = result;
}

THUMB void status::BaseStatus::setHpMaxOrg(short hpMax)
{
    short result = hpMax;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    hpMaxOrg_ = result;
}

THUMB void status::BaseStatus::addHpMax(short value)
{
    hpMax_ += value;
    short result = hpMax_;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    hpMax_ = result;
}

THUMB void status::BaseStatus::addHpMaxOrg(short value)
{
    hpMaxOrg_ += value;
    short result = hpMaxOrg_;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    hpMaxOrg_ = result;
}

THUMB void status::BaseStatus::setMp(short mp)
{
    if (mp == MP_INFINITE) {
        mp_ = mp;
        return;
    }
    short result = mp;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    mp_ = result;
}

THUMB void status::BaseStatus::setMpMax(short mpMax)
{
    if (mpMax == MP_INFINITE) {
        mpMax_ = mpMax;
        return;
    }
    short result = mpMax;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    mpMax_ = result;
}

THUMB void status::BaseStatus::setMpMaxOrg(short mpMax)
{
    if (mpMax == MP_INFINITE) {
        mpMaxOrg_ = mpMax;
        return;
    }
    short result = mpMax;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    mpMaxOrg_ = result;
}

THUMB void status::BaseStatus::addMpMax(short value)
{
    if (mpMax_ != MP_INFINITE) {
        mpMax_ += value;
        short result = mpMax_;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    mpMax_ = result;
    }
}

THUMB void status::BaseStatus::addMpMaxOrg(short value)
{
    if (mpMaxOrg_ != MP_INFINITE) {
        mpMaxOrg_ += value;
        short result = mpMaxOrg_;
    if (result <= 0) {
        result = 0;
    }
    if (result >= HP_MAX) {
        result = HP_MAX;
    }
    mpMaxOrg_ = result;
    }
}
