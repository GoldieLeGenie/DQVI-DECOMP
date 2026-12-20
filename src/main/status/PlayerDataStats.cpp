#include "main/status/PlayerData.hpp"
#include "main/status/HaveStatusInfo.hpp"
#pragma always_inline off

#pragma dont_inline on
THUMB int status::PlayerData::getAttack()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.attack_;
    int computed = getStrength();
    computed = (short)(computed + bonus);
    return computed;
}

THUMB short status::PlayerData::getStrength()
{
    if (HaveStatusInfo::apathy_) return 0;
    return baseStatus_.strength_;
}

THUMB int status::PlayerData::getDefence()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.defence_;
    int computed = getProtection();
    computed = (short)(computed + bonus);
    return computed;
}

THUMB short status::PlayerData::getProtection()
{
    if (HaveStatusInfo::apathy_) return 0;
    return baseStatus_.protection_;
}

THUMB int status::PlayerData::getBaseStrength()
{
    int result = haveJob_.getEffectStrength(getStrength());
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getBaseAgility()
{
    short value;
    if (HaveStatusInfo::apathy_) value = 0;
    else value = baseStatus_.agility_;
    int result = haveJob_.getEffectAgility(value);
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getBaseProtection()
{
    int result = haveJob_.getEffectProtection(getProtection());
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getBaseWisdom()
{
    short value;
    if (HaveStatusInfo::apathy_) value = 0;
    else value = baseStatus_.wisdom_;
    int result = haveJob_.getEffectWisdom(value);
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getBaseCool()
{
    short value;
    if (HaveStatusInfo::apathy_) value = 0;
    else value = baseStatus_.cool_;
    int result = haveJob_.getEffectCool(value);
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipStrength()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.strength_;
    int computed = getBaseStrength();
    computed = (short)(computed + bonus);
    int result = computed;
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipAgility()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.agility_;
    int computed = getBaseAgility();
    computed += bonus;
    short value = computed;
    if (haveEquipment_.isEquipmentSpecialEquipmentForAgility()) {
        value = haveEquipment_.getEquipmentSpecialEquipmentForAgility(value);
    } else {
        haveEquipment_.calcEffect();
        short bonus = haveEquipment_.agility_;
        int computed = getBaseAgility();
        computed += bonus;
        value = computed;
    }
    int result = value;
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipProtection()
{
    int result = getBaseProtection();
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipWisdom()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.wisdom_;
    int computed = getBaseWisdom();
    computed += bonus;
    short value = computed;
    if (haveEquipment_.isEquipmentSpecialEquipmentForWisdom()) {
        value = haveEquipment_.getEquipmentSpecialEquipmentForWisdom(value);
    } else {
        haveEquipment_.calcEffect();
        short bonus = haveEquipment_.wisdom_;
        int computed = getBaseWisdom();
        computed += bonus;
        value = computed;
    }
    int result = value;
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipCool()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.cool_;
    int computed = getBaseCool();
    computed = (short)(computed + bonus);
    int result = computed;
    if (result <= 0) result = 0;
    if (result >= 500) result = 500;
    return result;
}

THUMB int status::PlayerData::getEquipAttack()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.attack_;
    int computed = getBaseStrength();
    computed = (short)(computed + bonus);
    int result = computed;
    if (result <= 0) result = 0;
    if (result >= 9999) result = 9999;
    return result;
}

THUMB int status::PlayerData::getEquipDefence()
{
    haveEquipment_.calcEffect();
    short bonus = haveEquipment_.defence_;
    int computed = getBaseProtection();
    computed += bonus;
    short value = computed;
    if (haveEquipment_.isEquipmentSpecialEquipmentForDefence()) {
        value = haveEquipment_.getEquipmentSpecialEquipmentForDefence(value);
    } else {
        haveEquipment_.calcEffect();
        short bonus = haveEquipment_.defence_;
        int computed = getBaseProtection();
        computed += bonus;
        value = computed;
    }
    int result = value;
    if (result <= 0) result = 0;
    if (result >= 9999) result = 9999;
    return result;
}

