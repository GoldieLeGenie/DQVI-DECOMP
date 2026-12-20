#include "main/status/HaveEquipment.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/UseItem.hpp"
#pragma always_inline off

// the items that change a stat in their own way instead of a bonus
static const int ITEM_DEFENCE_ZERO = 0x22;      // defence becomes 0
static const int ITEM_AGILITY_DOUBLE = 0xBD;    // agility doubled
static const int ITEM_AGILITY_ZERO = 0x68;      // agility becomes 0
static const int ITEM_WISDOM_PLUS = 0xB0;       // wisdom + 15

THUMB status::HaveEquipment::HaveEquipment()
{
    strength_ = 0;
    agility_ = 0;
    protection_ = 0;
    wisdom_ = 0;
    cool_ = 0;
    attack_ = 0;
    defence_ = 0;
}

THUMB status::HaveEquipment::~HaveEquipment()
{
}

THUMB void status::HaveEquipment::setup(HaveItem* haveItem)
{
    haveItem_ = haveItem;
    calcNoEquipmentItemIndex_ = EQUIP_NONE;
    calcEquipmentItemIndex_ = EQUIP_NONE;
}

THUMB void status::HaveEquipment::clear()
{
    strength_ = 0;
    agility_ = 0;
    protection_ = 0;
    wisdom_ = 0;
    cool_ = 0;
    attack_ = 0;
    defence_ = 0;
}

THUMB void status::HaveEquipment::resetEquipment(int itemIndex)
{
}

THUMB int status::HaveEquipment::getEquipment(ItemType type, int index) const
{
    return haveItem_->getEquipmentItem(type, index);
}

THUMB int status::HaveEquipment::isEquipment(int itemIndex) const
{
    return haveItem_->isEquipmentInAllItem(itemIndex);
}

THUMB void status::HaveEquipment::calcEffect()
{
    int itemIndex;

    strength_ = 0;
    agility_ = 0;
    wisdom_ = 0;
    cool_ = 0;
    attack_ = 0;
    defence_ = 0;

    itemIndex = haveItem_->getEquipmentItem(ITEM_WEAPON, 0);
    calcEffect(itemIndex, ITEM_WEAPON);
    itemIndex = haveItem_->getEquipmentItem(ITEM_ARMOR, 0);
    calcEffect(itemIndex, ITEM_ARMOR);
    itemIndex = haveItem_->getEquipmentItem(ITEM_SHIELD, 0);
    calcEffect(itemIndex, ITEM_SHIELD);
    itemIndex = haveItem_->getEquipmentItem(ITEM_HELMET, 0);
    calcEffect(itemIndex, ITEM_HELMET);
    itemIndex = haveItem_->getEquipmentItem(ITEM_ACCESSORY, 0);
    calcEffect(itemIndex, ITEM_ACCESSORY);
}

THUMB void status::HaveEquipment::calcEffect(int itemIndex, ItemType type)
{
    if (calcNoEquipmentItemIndex_ != EQUIP_NONE && calcNoEquipmentItemIndex_ == itemIndex) {
        calcNoEquipmentItemIndex_ = EQUIP_NONE;
        return;
    }
    if (calcEquipmentItemIndex_ != EQUIP_NONE) {
        if (UseItem::getEquipItemType(itemIndex) == UseItem::getEquipItemType(calcEquipmentItemIndex_)) {
            itemIndex = calcEquipmentItemIndex_;
            calcEquipmentItemIndex_ = EQUIP_NONE;
        }
        if (itemIndex == EQUIP_NONE && type == UseItem::getEquipItemType(calcEquipmentItemIndex_)) {
            itemIndex = calcEquipmentItemIndex_;
            calcEquipmentItemIndex_ = EQUIP_NONE;
        }
    }
    if (itemIndex != EQUIP_NONE) {
        EquipType equipType = UseItem::getEquipType(itemIndex);
        int value = UseItem::getEquipValue(itemIndex);
        switch (equipType) {
        case Strength:
            strength_ += value;
            break;
        case Agility:
            agility_ += value;
            break;
        case Wisdom:
            wisdom_ += value;
            break;
        case Attack:
            attack_ += value;
            break;
        case Defence:
            defence_ += value;
            break;
        }
        EquipType equipType2 = UseItem::getEquipType2(itemIndex);
        int cool = UseItem::getEquipValueCool(itemIndex);
        if (equipType2 == Cool) {
            cool_ += cool;
        }
    }
}

THUMB bool status::HaveEquipment::isEquipmentSpecialEquipmentForDefence()
{
    if (haveItem_->isEquipmentInAllItem(ITEM_DEFENCE_ZERO)) {
        return true;
    }
    return false;
}

THUMB bool status::HaveEquipment::isEquipmentSpecialEquipmentForAgility()
{
    if (haveItem_->isEquipmentInAllItem(ITEM_AGILITY_DOUBLE)) {
        return true;
    }
    if (haveItem_->isEquipmentInAllItem(ITEM_AGILITY_ZERO)) {
        return true;
    }
    return false;
}

THUMB bool status::HaveEquipment::isEquipmentSpecialEquipmentForWisdom()
{
    if (haveItem_->isEquipmentInAllItem(ITEM_WISDOM_PLUS)) {
        return true;
    }
    return false;
}

THUMB short status::HaveEquipment::getEquipmentSpecialEquipmentForDefence(short defence)
{
    if (haveItem_->isEquipmentInAllItem(ITEM_DEFENCE_ZERO)) {
        defence = 0;
    }
    return defence;
}

THUMB short status::HaveEquipment::getEquipmentSpecialEquipmentForAgility(short agility)
{
    if (haveItem_->isEquipmentInAllItem(ITEM_AGILITY_DOUBLE)) {
        agility *= 2;
    }
    if (haveItem_->isEquipmentInAllItem(ITEM_AGILITY_ZERO)) {
        agility = 0;
    }
    return agility;
}

THUMB short status::HaveEquipment::getEquipmentSpecialEquipmentForWisdom(short wisdom)
{
    if (haveItem_->isEquipmentInAllItem(ITEM_WISDOM_PLUS)) {
        wisdom += 15;
    }
    return wisdom;
}

THUMB bool status::HaveEquipment::isSpecialEquipmentForAgility(int itemIndex)
{
    if (itemIndex == ITEM_AGILITY_DOUBLE) {
        return true;
    }
    if (itemIndex == ITEM_AGILITY_ZERO) {
        return true;
    }
    return false;
}

THUMB bool status::HaveEquipment::isSpecialEquipmentForWisdom(int itemIndex)
{
    if (itemIndex == ITEM_WISDOM_PLUS) {
        return true;
    }
    return false;
}

THUMB short status::HaveEquipment::getSpecialEquipmentForAgility(int itemIndex, short agility)
{
    if (itemIndex == ITEM_AGILITY_DOUBLE) {
        agility *= 2;
    }
    if (itemIndex == ITEM_AGILITY_ZERO) {
        agility = 0;
    }
    return agility;
}

THUMB short status::HaveEquipment::getSpecialEquipmentForWisdom(int itemIndex, short wisdom)
{
    if (itemIndex == ITEM_WISDOM_PLUS) {
        wisdom += 15;
    }
    return wisdom;
}
