#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

using menu::MenuStatusInfo;

#pragma thumb on

MaterielMenu_SHOP_MANAGER* MaterielMenu_SHOP_MANAGER::getSingleton()
{
    static MaterielMenu_SHOP_MANAGER shopManager;
    return &shopManager;
}

void MaterielMenu_SHOP_MANAGER::initialize()
{
    for (int i = 0; i < 6; i++) {
        items_[i].item_ = 0;
        items_[i].price_ = 0;
        items_[i].quantity_ = 0;
    }
    shopType_ = SHOP_TYPE_NONE;
    sellItemCount_ = 0;
    shopAction_ = 0;
    sellQuantity_ = 0;
}

void MaterielMenu_SHOP_MANAGER::initializeShopItem()
{
    int type = getShopListType();
    sellItemCount_ = status::g_Shop.getShopCount(type);
    for (int i = 0; i < sellItemCount_; i++) {
        items_[i].item_ = status::g_Shop.getShopItem(type, i);
        if (shopType_ == SHOP_TYPE_GIFT || shopType_ == SHOP_TYPE_GIFT_SECOND) {
            items_[i].price_ = status::UseItem::getCasino(items_[i].item_);
        } else {
            items_[i].price_ = status::UseItem::getBuyPrice(items_[i].item_);
        }
        items_[i].quantity_ = 1;
    }
}

void MaterielMenu_SHOP_MANAGER::setShopType(int type)
{
    shopType_ = type;
    initializeShopItem();
}

int MaterielMenu_SHOP_MANAGER::getMinimumPrice()
{
    int price = items_[0].price_;
    for (int i = 0; i < sellItemCount_; i++) {
        if (price > items_[i].price_) {
            price = items_[i].price_;
        }
    }
    return price;
}

bool MaterielMenu_SHOP_MANAGER::buyItem(int index, int activeChara)
{
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    payOut(index);
    if (activeChara == partyCount) {
        MenuStatusInfo::addFukuroItem(items_[index].item_, items_[index].quantity_);
        return true;
    }
    for (int i = 0; i < items_[index].quantity_; i++) {
        if (MenuStatusInfo::getPlayerItemCount(activeChara) == 12) {
            items_[index].quantity_ -= i;
            MenuStatusInfo::addFukuroItem(items_[index].item_, items_[index].quantity_);
            TextAPI::setMACRO0(0x58, 0xF0000000, items_[index].quantity_);
            lostQuantity_ = items_[index].quantity_;
            items_[index].quantity_ = 1;
            return false;
        }
        MenuStatusInfo::addPlayerItem(activeChara, items_[index].item_);
    }
    items_[index].quantity_ = 1;
    return true;
}

bool MaterielMenu_SHOP_MANAGER::sellItem(int activeItem, int activeChara, int page)
{
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int itemID;
    if (activeChara == partyCount) {
        itemID = MenuStatusInfo::getFukuroItemID(activeItem, page);
    } else {
        itemID = MenuStatusInfo::getPlayerItemID(activeChara, activeItem + page * 6);
    }
    int price = status::UseItem::getSellPrice(itemID);
    if (activeChara == partyCount) {
        if (sellOut(price)) {
            for (int i = 0; i < sellQuantity_; i++) {
                MenuStatusInfo::throwFukuroItem(activeItem, page);
            }
            return true;
        }
    } else if (sellOut(price)) {
        for (int i = 0; i < sellQuantity_; i++) {
            MenuStatusInfo::throwPlayerItem(activeChara, activeItem + page * 6);
        }
        return true;
    }
    return false;
}

void MaterielMenu_SHOP_MANAGER::resetItemQuantity()
{
    for (int i = 0; i < sellItemCount_; i++) {
        items_[i].quantity_ = 1;
    }
}

void MaterielMenu_SHOP_MANAGER::addItem(int index)
{
    items_[index].quantity_++;
    if (items_[index].quantity_ > 9) {
        items_[index].quantity_ = 1;
    }
}

void MaterielMenu_SHOP_MANAGER::subItem(int index)
{
    items_[index].quantity_--;
    if (items_[index].quantity_ < 1) {
        items_[index].quantity_ = 9;
    }
}

bool MaterielMenu_SHOP_MANAGER::sellOK()
{
    if (MenuStatusInfo::getGold() == 999999) {
        return false;
    }
    int itemCount;
    int count = 0;
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < partyCount; i++) {
        itemCount = MenuStatusInfo::getPlayerItemCount(i);
        if (itemCount != 0) {
            for (int j = 0; j < itemCount; j++) {
                if (status::UseItem::getSellType(MenuStatusInfo::getPlayerItemID(i, j)) == status::UseItem::SELL_NG) {
                    count++;
                }
            }
            if (itemCount != count) {
                return true;
            }
        }
    }
    itemCount = MenuStatusInfo::getFukuroItemCount();
    if (itemCount != 0) {
        for (int j = 0; j < itemCount; j++) {
            if (status::UseItem::getSellType(MenuStatusInfo::getFukuroItemID(j, 0)) == status::UseItem::SELL_NG) {
                count++;
            }
        }
        if (itemCount != count) {
            return true;
        }
    }
    return false;
}

int MaterielMenu_SHOP_MANAGER::getShopListType()
{
    int type = 0;
    switch (shopType_) {
    case SHOP_TYPE_WEAPON:
        type = 2;
        break;
    case SHOP_TYPE_PROTECTOR:
        type = 3;
        break;
    case SHOP_TYPE_ITEM:
        type = 4;
        break;
    case SHOP_TYPE_YOROZU:
        type = 5;
        break;
    case SHOP_TYPE_GIFT:
        type = 6;
        break;
    case SHOP_TYPE_WEAPON_SECOND:
        type = 9;
        break;
    case SHOP_TYPE_PROTECTOR_SECOND:
        type = 10;
        break;
    case SHOP_TYPE_ITEM_SECOND:
        type = 11;
        break;
    case SHOP_TYPE_YOROZU_SECOND:
        type = 12;
        break;
    case SHOP_TYPE_GIFT_SECOND:
        type = 13;
        break;
    }
    return type;
}

void MaterielMenu_SHOP_MANAGER::payOut(int index)
{
    int gold = MenuStatusInfo::getGold();
    gold -= items_[index].price_ * items_[index].quantity_;
    if (gold < 0) {
        gold = 0;
    }
    MenuStatusInfo::setGold(gold);
}

bool MaterielMenu_SHOP_MANAGER::sellOut(int price)
{
    unsigned int gold = MenuStatusInfo::getGold();
    gold += price * sellQuantity_;
    if (gold > 999999) {
        return false;
    }
    MenuStatusInfo::setGold(gold);
    return true;
}
