#include "main/status/ShopList.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/leveldata/ShopData.hpp"
#pragma always_inline off

THUMB status::ShopList::ShopList()
{
}

THUMB status::ShopList::~ShopList()
{
}

THUMB void status::ShopList::initialize()
{

}

THUMB int status::ShopList::getDataIndex(int shop) const
{
    int index = g_StageAttribute.shopDataIndex_ * SHOP_DATA_OFFSET;
    switch (shop) {
    case SHOP_HOTEL:
        index += HOTEL_OFFSET;
        break;
    case SHOP_CHURCH:
        index += CHURCH_OFFSET;
        break;
    case SHOP_WEAPON:
        index += WEAPON_SHOP_OFFSET;
        break;
    case SHOP_PROTECTOR:
        index += PROTECTOR_SHOP_OFFSET;
        break;
    case SHOP_ITEM:
        index += ITEM_SHOP_OFFSET;
        break;
    case SHOP_YOROZU:
        index += YOROZU_SHOP_OFFSET;
        break;
    case SHOP_CASINO:
        index += CASINO_SHOP_OFFSET;
        break;
    case SHOP_HOTEL_SECOND:
        index += SECOND_SHOP_OFFSET + HOTEL_OFFSET;
        break;
    case SHOP_CHURCH_SECOND:
        index += SECOND_SHOP_OFFSET + CHURCH_OFFSET;
        break;
    case SHOP_WEAPON_SECOND:
        index += SECOND_SHOP_OFFSET + WEAPON_SHOP_OFFSET;
        break;
    case SHOP_PROTECTOR_SECOND:
        index += SECOND_SHOP_OFFSET + PROTECTOR_SHOP_OFFSET;
        break;
    case SHOP_ITEM_SECOND:
        index += SECOND_SHOP_OFFSET + ITEM_SHOP_OFFSET;
        break;
    case SHOP_YOROZU_SECOND:
        index += SECOND_SHOP_OFFSET + YOROZU_SHOP_OFFSET;
        break;
    case SHOP_CASINO_SECOND:
        index += SECOND_SHOP_OFFSET + CASINO_SHOP_OFFSET;
        break;
    }
    return index;
}

THUMB int status::ShopList::getShopCount(int shop) const
{
    int count = 0;
    int dataIndex = getDataIndex(shop);
    int max;
    switch (shop) {
    case SHOP_WEAPON:
        max = WEAPON_COUNT;
        break;
    case SHOP_WEAPON_SECOND:
        max = WEAPON_COUNT;
        break;
    case SHOP_PROTECTOR:
        max = PROTECTOR_COUNT;
        break;
    case SHOP_PROTECTOR_SECOND:
        max = PROTECTOR_COUNT;
        break;
    case SHOP_ITEM:
        max = ITEM_COUNT;
        break;
    case SHOP_ITEM_SECOND:
        max = ITEM_COUNT;
        break;
    case SHOP_YOROZU:
    case SHOP_YOROZU_SECOND:
        max = YOROZU_COUNT;
        break;
    case SHOP_CASINO:
    case SHOP_CASINO_SECOND:
        max = CASINO_COUNT;
        break;
    }
    for (int i = 0; i < max; i++) {
        if (dq6::level::ShopData::getRecord(dataIndex + i)->getItem() != 0) {
            count++;
        }
    }
    return count;
}

THUMB int status::ShopList::getShopItem(int shop, int index) const
{
    int dataIndex = getDataIndex(shop);
    return dq6::level::ShopData::getRecord(dataIndex + index)->getItem();
}

THUMB int status::ShopList::getHotelPrice(bool second) const
{
    int dataIndex;
    if (second == false) {
        dataIndex = g_StageAttribute.shopDataIndex_ * SHOP_DATA_OFFSET;
    }
    else {
        dataIndex = getDataIndex(SHOP_HOTEL_SECOND);
    }
    return dq6::level::ShopData::getRecord(dataIndex)->getPrice();
}

THUMB status::ShopList::ChurchType status::ShopList::getChurchType(bool second) const
{
    int dataIndex;
    int type;
    if (second == false) {
        dataIndex = getDataIndex(SHOP_CHURCH);
    }
    else {
        dataIndex = getDataIndex(SHOP_CHURCH_SECOND);
    }
    type = dq6::level::ShopData::getRecord(dataIndex)->getPrice();
    switch (type) {
    case 0:
        return NoExist;
    case 1:
        return Exist;
    case 2:
        return NoPray;
    default:
        return Exist;
    }
}
