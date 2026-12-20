#pragma once
#include <globaldefs.h>
#include "ov016/materielmenu/shop/MaterielMenuShopMessage.hpp"

// shop item list and the selection of the shop menus (ov013)
struct MaterielMenu_SHOP_MANAGER {
    enum SHOP_TYPE {
        SHOP_TYPE_NONE = -1,
        SHOP_TYPE_WEAPON = 2,
        SHOP_TYPE_PROTECTOR = 3,
        SHOP_TYPE_ITEM = 4,
        SHOP_TYPE_YOROZU = 5,
        SHOP_TYPE_GIFT = 6,
        SHOP_TYPE_WEAPON_SECOND = 9,
        SHOP_TYPE_PROTECTOR_SECOND = 10,
        SHOP_TYPE_ITEM_SECOND = 11,
        SHOP_TYPE_YOROZU_SECOND = 12,
        SHOP_TYPE_GIFT_SECOND = 13,
    };

    struct ShopItem {
        int price_;                             // 0x00
        short item_;                            // 0x04
        signed char quantity_;                  // 0x06
    };

    menu::MaterielMenuShopMessage message_;     // 0x00 (empty)
    ShopItem items_[6];                         // 0x04
    int shopType_;                              // 0x34
    signed char sellItemCount_;                 // 0x38
    signed char shopAction_;                    // 0x39
    signed char sellQuantity_;                  // 0x3A
    int lostQuantity_;                          // 0x3C items put in the bag when the bearer's bag is full (buyItem)

    static MaterielMenu_SHOP_MANAGER* getSingleton();
    menu::MaterielMenuShopMessage& getMessage() { return message_; }
    char getShopAction() { return shopAction_; }
    void setShopAction(char action) { shopAction_ = action; }
    short getItem(int index) { return items_[index].item_; }
    int getItemPrice(int index) { return items_[index].price_; }
    signed char getItemQuantity(int index) { return items_[index].quantity_; }
    void setItemQuantity(int index, signed char quantity) { items_[index].quantity_ = quantity; }
    signed char getSellItemCount() { return sellItemCount_; }
    signed char getSellQuantity() { return sellQuantity_; }
    void setSellQuantity(signed char quantity) { sellQuantity_ = quantity; }
    int getItemPriceSum(int index) { return items_[index].price_ * items_[index].quantity_; }
    void initialize();
    void initializeShopItem();
    void setShopType(int type);
    int getMinimumPrice();
    bool buyItem(int index, int activeChara);
    bool sellItem(int activeItem, int activeChara, int page);
    void resetItemQuantity();
    void addItem(int index);
    void subItem(int index);
    bool sellOK();
    int getShopListType();
    void payOut(int index);
    bool sellOut(int price);
};
