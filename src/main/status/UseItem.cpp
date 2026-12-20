#include "main/status/UseItem.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/GameStatus.hpp"
#include "main/leveldata/AppriseItem.hpp"

inline unsigned long dq6::level::ItemData::getCasino()
{
    return casino;
}

inline unsigned long dq6::level::ItemData::getMenuMes()
{
    return menuMes;
}

inline unsigned short dq6::level::ItemData::getBuyPrice()
{
    return BuyPrice;
}

inline unsigned short dq6::level::ItemData::getSellPrice()
{
    return SellPrice;
}

inline short dq6::level::ItemData::getEffect()
{
    return effect;
}

inline unsigned short dq6::level::ItemData::getAction()
{
    return action;
}

inline unsigned short dq6::level::ItemData::getBattleAction()
{
    return battleAction;
}

inline unsigned short dq6::level::ItemData::getTypeSort()
{
    return typeSort;
}

inline unsigned short dq6::level::ItemData::getBlacksmithItem()
{
    return blacksmithItem;
}

inline unsigned short dq6::level::ItemData::getBlacksmithPrice()
{
    return blacksmithPrice;
}

inline unsigned char dq6::level::ItemData::getEquipType()
{
    return equipType;
}

inline unsigned char dq6::level::ItemData::getCommentType()
{
    return CommentType;
}

inline unsigned char dq6::level::ItemData::getType()
{
    return type;
}

inline char dq6::level::ItemData::getCool()
{
    return cool;
}

inline char dq6::level::ItemData::getEquip1()
{
    return byte_27 & 0x1;
}

inline char dq6::level::ItemData::getEquip2()
{
    return (byte_27 & 0x20) >> 5;
}

inline char dq6::level::ItemData::getEquip3()
{
    return (byte_27 & 0x40) >> 6;
}

inline char dq6::level::ItemData::getEquip4()
{
    return (byte_27 & 0x80) >> 7;
}

inline char dq6::level::ItemData::getEquip5()
{
    return byte_28 & 0x1;
}

inline char dq6::level::ItemData::getEquip6()
{
    return (byte_28 & 0x2) >> 1;
}

inline char dq6::level::ItemData::getEquip7()
{
    return (byte_28 & 0x4) >> 2;
}

inline char dq6::level::ItemData::getEquip8()
{
    return (byte_29 & 0x10) >> 4;
}

inline char dq6::level::ItemData::getEquip9()
{
    return (byte_29 & 0x20) >> 5;
}

inline char dq6::level::ItemData::getEquip10()
{
    return (byte_2A & 0x20) >> 5;
}

inline char dq6::level::ItemData::getLost()
{
    return (byte_27 & 0x2) >> 1;
}

inline char dq6::level::ItemData::getCurse()
{
    return (byte_27 & 0x4) >> 2;
}

inline char dq6::level::ItemData::getSell()
{
    return (byte_2A & 0xC0) >> 6;
}

inline char dq6::level::ItemData::getThrow()
{
    return byte_2B & 0x3;
}

inline char dq6::level::ItemData::getOrderby()
{
    return (byte_2B & 0xC) >> 2;
}

inline int dq6::level::ItemData::getEquipKind()
{
    return (byte_2B & 0x30) >> 4;
}

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index)
{
    return (ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned long dq6::level::AppriseItem::getMessage1()
{
    return message1;
}

inline unsigned long dq6::level::AppriseItem::getMessage2()
{
    return message2;
}

inline unsigned long dq6::level::AppriseItem::getMessage3()
{
    return message3;
}

inline unsigned long dq6::level::AppriseItem::getMessage4()
{
    return message4;
}

inline unsigned long dq6::level::AppriseItem::getMessage5()
{
    return message5;
}

inline unsigned long dq6::level::AppriseItem::getMessage6()
{
    return message6;
}

inline unsigned long dq6::level::AppriseItem::getMessage7()
{
    return message7;
}

inline unsigned long dq6::level::AppriseItem::getMessage8()
{
    return message8;
}

inline unsigned long dq6::level::AppriseItem::getMessage9()
{
    return message9;
}

inline dq6::level::AppriseItem* dq6::level::AppriseItem::getRecord(int index)
{
    return (AppriseItem*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static unsigned short de_tbl[260] = {
    0, 258, 6, 31, 11, 114, 101, 43, 224, 104, 69, 219,
    4, 27, 203, 230, 46, 244, 256, 66, 158, 140, 77, 52,
    21, 100, 146, 221, 80, 126, 143, 206, 13, 103, 130, 234,
    8, 76, 217, 128, 215, 216, 243, 54, 37, 51, 44, 225,
    220, 153, 105, 79, 162, 34, 97, 109, 84, 204, 175, 70,
    48, 15, 116, 169, 192, 193, 194, 28, 47, 245, 257, 53,
    205, 248, 207, 55, 235, 110, 176, 16, 117, 78, 125, 32,
    161, 181, 122, 119, 188, 154, 121, 99, 38, 10, 41, 165,
    22, 218, 197, 250, 198, 56, 173, 87, 172, 209, 138, 186,
    115, 30, 133, 237, 185, 163, 249, 195, 228, 129, 62, 102,
    182, 45, 156, 232, 160, 24, 190, 196, 167, 85, 23, 166,
    251, 199, 57, 164, 191, 134, 174, 123, 189, 12, 42, 252,
    25, 58, 108, 226, 201, 229, 135, 200, 180, 149, 139, 179,
    157, 253, 26, 227, 59, 136, 150, 212, 120, 94, 147, 50,
    35, 39, 83, 202, 91, 89, 131, 49, 17, 75, 81, 137,
    107, 86, 183, 155, 36, 40, 90, 132, 82, 141, 63, 111,
    96, 151, 184, 71, 72, 168, 148, 60, 170, 98, 67, 74,
    171, 2, 92, 113, 3, 88, 68, 240, 14, 246, 247, 144,
    255, 177, 223, 222, 64, 241, 5, 118, 127, 214, 18, 20,
    112, 145, 33, 231, 9, 210, 208, 106, 236, 142, 61, 73,
    213, 124, 187, 1, 178, 152, 93, 242, 159, 238, 239, 19,
    254, 233, 29, 65, 211, 95, 7, 0,
};
static unsigned short fr_tbl[260] = {
    0, 36, 197, 211, 233, 125, 138, 40, 174, 227, 232, 131,
    120, 143, 128, 130, 195, 118, 145, 192, 121, 133, 253, 190,
    154, 152, 142, 151, 153, 149, 135, 136, 46, 47, 129, 147,
    37, 42, 35, 41, 38, 39, 43, 48, 170, 171, 114, 108,
    107, 105, 169, 106, 202, 210, 173, 205, 207, 193, 126, 2,
    115, 198, 167, 132, 122, 123, 124, 144, 196, 119, 146, 191,
    194, 150, 137, 49, 148, 206, 127, 199, 168, 254, 172, 256,
    250, 81, 188, 24, 11, 79, 239, 102, 230, 20, 25, 21,
    113, 19, 229, 17, 109, 26, 12, 31, 28, 29, 30, 157,
    78, 249, 22, 14, 9, 7, 187, 240, 100, 203, 241, 1,
    237, 45, 111, 235, 238, 204, 15, 101, 200, 99, 112, 10,
    18, 110, 27, 8, 16, 23, 13, 53, 56, 63, 66, 61,
    57, 67, 64, 59, 52, 104, 65, 231, 72, 70, 73, 55,
    54, 62, 58, 60, 68, 69, 71, 87, 85, 84, 44, 80,
    182, 208, 116, 251, 89, 178, 180, 88, 98, 252, 165, 184,
    86, 218, 176, 177, 183, 209, 179, 181, 166, 77, 32, 117,
    76, 74, 51, 220, 75, 222, 34, 215, 225, 155, 33, 6,
    97, 257, 221, 217, 4, 185, 186, 141, 3, 139, 242, 50,
    140, 244, 224, 158, 160, 159, 161, 163, 162, 90, 245, 234,
    103, 201, 189, 243, 82, 93, 213, 214, 164, 212, 247, 228,
    156, 175, 94, 83, 255, 216, 236, 219, 246, 92, 248, 91,
    95, 96, 258, 134, 5, 223, 226, 0,
};
static unsigned short en_tbl[260] = {
    0, 36, 11, 156, 22, 35, 30, 117, 231, 17, 170, 229,
    26, 46, 214, 48, 54, 149, 257, 15, 167, 144, 87, 58,
    242, 31, 154, 223, 93, 252, 131, 220, 18, 51, 140, 62,
    127, 226, 225, 139, 227, 228, 250, 68, 110, 60, 108, 232,
    230, 161, 34, 57, 77, 215, 12, 248, 100, 233, 189, 171,
    56, 38, 89, 184, 235, 236, 237, 47, 55, 150, 258, 59,
    234, 253, 221, 69, 63, 249, 190, 39, 90, 88, 178, 163,
    251, 243, 124, 121, 191, 75, 122, 29, 111, 21, 109, 73,
    40, 222, 208, 132, 209, 64, 9, 185, 101, 151, 142, 218,
    20, 155, 7, 52, 216, 78, 138, 206, 37, 33, 71, 81,
    205, 4, 165, 126, 176, 42, 98, 207, 181, 25, 41, 74,
    133, 210, 65, 79, 99, 8, 10, 125, 192, 23, 116, 135,
    43, 66, 173, 238, 212, 172, 202, 211, 183, 157, 143, 204,
    166, 136, 44, 239, 67, 203, 158, 169, 123, 97, 201, 76,
    112, 114, 95, 213, 106, 102, 104, 96, 241, 85, 91, 145,
    50, 24, 219, 164, 113, 115, 103, 105, 92, 146, 2, 130,
    119, 120, 217, 80, 82, 162, 61, 19, 177, 244, 174, 83,
    180, 159, 245, 160, 6, 141, 5, 107, 32, 256, 255, 153,
    137, 188, 186, 195, 193, 198, 194, 196, 197, 175, 3, 247,
    224, 13, 53, 49, 16, 152, 179, 182, 199, 148, 72, 84,
    200, 129, 70, 1, 187, 28, 27, 254, 168, 118, 94, 240,
    134, 246, 45, 128, 86, 147, 14, 0,
};
static unsigned short it_tbl[260] = {
    0, 58, 148, 86, 87, 225, 118, 50, 49, 176, 121, 217,
    229, 10, 222, 220, 119, 218, 12, 223, 224, 221, 238, 232,
    131, 130, 162, 129, 132, 133, 247, 245, 63, 64, 234, 123,
    56, 105, 55, 60, 59, 57, 155, 65, 46, 47, 236, 257,
    256, 255, 45, 258, 151, 156, 48, 157, 159, 230, 144, 177,
    167, 146, 52, 216, 226, 227, 228, 11, 120, 219, 13, 233,
    231, 134, 246, 66, 124, 158, 145, 147, 53, 239, 2, 6,
    3, 140, 143, 33, 21, 152, 5, 98, 92, 28, 29, 19,
    25, 22, 91, 37, 96, 35, 31, 42, 30, 41, 27, 215,
    67, 253, 241, 93, 43, 23, 136, 252, 95, 250, 248, 90,
    4, 62, 34, 153, 251, 249, 39, 126, 150, 214, 26, 20,
    38, 97, 36, 24, 40, 242, 32, 202, 185, 194, 195, 203,
    187, 198, 189, 200, 186, 88, 205, 243, 191, 192, 190, 197,
    196, 204, 188, 201, 199, 206, 193, 74, 77, 112, 139, 78,
    107, 160, 122, 103, 76, 110, 141, 75, 102, 104, 137, 109,
    89, 100, 114, 113, 108, 161, 111, 142, 138, 68, 16, 128,
    70, 71, 168, 183, 69, 170, 73, 99, 179, 54, 15, 18,
    101, 244, 85, 135, 17, 115, 116, 8, 9, 125, 181, 72,
    7, 182, 174, 208, 210, 212, 211, 209, 207, 61, 117, 164,
    94, 149, 254, 180, 171, 79, 235, 166, 213, 165, 237, 172,
    127, 44, 82, 154, 240, 106, 178, 51, 184, 83, 1, 80,
    84, 81, 169, 163, 14, 175, 173, 0,
};
static unsigned short es_tbl[260] = {
    0, 211, 160, 148, 150, 131, 181, 52, 154, 140, 212, 130,
    75, 91, 126, 127, 141, 124, 186, 129, 134, 138, 232, 132,
    161, 163, 176, 162, 164, 173, 2, 3, 65, 66, 185, 177,
    55, 53, 50, 54, 51, 49, 239, 67, 147, 146, 213, 81,
    79, 80, 145, 78, 188, 12, 153, 183, 182, 122, 120, 7,
    200, 158, 56, 128, 135, 136, 137, 92, 142, 125, 187, 133,
    123, 174, 4, 68, 178, 184, 121, 159, 57, 233, 13, 248,
    247, 71, 157, 38, 203, 70, 244, 90, 204, 37, 39, 20,
    87, 22, 205, 31, 44, 26, 42, 36, 23, 25, 35, 166,
    69, 48, 40, 24, 30, 28, 241, 246, 243, 236, 242, 231,
    240, 175, 89, 179, 245, 235, 33, 119, 165, 95, 88, 21,
    32, 45, 27, 29, 34, 41, 43, 101, 104, 100, 105, 98,
    102, 96, 112, 114, 110, 225, 106, 58, 113, 108, 117, 116,
    111, 99, 103, 115, 97, 107, 109, 151, 152, 229, 82, 72,
    73, 249, 76, 226, 228, 255, 253, 224, 86, 93, 251, 258,
    227, 195, 257, 230, 74, 250, 256, 254, 252, 63, 16, 144,
    62, 60, 201, 196, 61, 202, 189, 84, 149, 197, 17, 18,
    83, 234, 77, 194, 15, 210, 209, 5, 8, 156, 215, 64,
    6, 19, 207, 218, 217, 222, 221, 223, 219, 59, 118, 47,
    85, 1, 199, 216, 198, 170, 139, 192, 220, 191, 11, 9,
    143, 46, 168, 180, 238, 193, 214, 155, 10, 167, 237, 169,
    171, 172, 94, 190, 14, 206, 208, 0,
};
static unsigned short jp_tbl[260] = {
    0, 181, 117, 84, 197, 145, 71, 137, 7, 146, 148, 166,
    171, 151, 249, 218, 176, 57, 113, 190, 192, 238, 73, 205,
    11, 121, 242, 167, 75, 47, 128, 115, 185, 244, 232, 163,
    6, 142, 219, 212, 81, 189, 16, 207, 138, 204, 82, 8,
    165, 38, 1, 214, 33, 32, 172, 12, 215, 252, 161, 150,
    64, 129, 179, 86, 254, 255, 256, 152, 177, 58, 114, 206,
    253, 48, 116, 208, 164, 13, 162, 130, 180, 74, 118, 160,
    119, 45, 49, 53, 18, 79, 51, 70, 139, 105, 140, 168,
    156, 245, 68, 225, 90, 209, 39, 93, 216, 234, 241, 100,
    95, 59, 25, 107, 99, 54, 213, 61, 35, 230, 231, 188,
    178, 141, 194, 217, 195, 158, 2, 60, 19, 173, 157, 169,
    226, 91, 210, 55, 3, 26, 40, 50, 17, 104, 136, 223,
    153, 202, 122, 183, 229, 36, 22, 89, 174, 30, 239, 98,
    191, 224, 154, 184, 203, 23, 31, 159, 52, 62, 41, 78,
    132, 134, 198, 66, 44, 110, 20, 87, 126, 28, 76, 240,
    247, 14, 102, 193, 133, 135, 111, 21, 77, 201, 175, 200,
    237, 236, 101, 46, 67, 182, 4, 125, 124, 34, 10, 69,
    72, 196, 131, 92, 37, 246, 149, 103, 63, 109, 108, 228,
    222, 147, 80, 123, 97, 43, 227, 9, 186, 15, 5, 235,
    106, 243, 127, 250, 88, 42, 251, 29, 257, 120, 221, 27,
    248, 211, 94, 187, 96, 56, 143, 24, 65, 258, 199, 144,
    220, 85, 155, 170, 83, 233, 112, 0,
};

dq6::level::ItemData* status::UseItem::itemData2_;
int status::UseItem::allEquipment_;

// not inlined by the getters (the status code is optimized for size, which inlines it otherwise)
THUMB __declspec(noinline) void status::UseItem::setItemRecord(int index)
{
    if (index >= 0x103) {
        itemData2_ = dq6::level::ItemData::getRecord(0);
    } else {
        itemData2_ = dq6::level::ItemData::getRecord(index);
    }
}

THUMB void status::UseItem::initialize()
{
}

THUMB ItemType status::UseItem::getItemType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getType()) {
        case 1:
            return ITEM_WEAPON;
        case 2:
            return ITEM_ARMOR;
        case 4:
            return ITEM_SHIELD;
        case 3:
            return ITEM_HELMET;
        case 5:
            return ITEM_ACCESSORY;
        case 6:
            return ITEM_ITEM;
        case 9:
            return ITEM_SEED;
        case 7:
            return ITEM_KEY;
        case 11:
            return ITEM_CASINO;
    }
    return ITEM_WEAPON;
}

THUMB ItemType status::UseItem::getEquipItemType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getEquipType()) {
        case 1:
            return ITEM_WEAPON;
        case 2:
            return ITEM_ARMOR;
        case 4:
            return ITEM_SHIELD;
        case 3:
            return ITEM_HELMET;
        case 5:
            return ITEM_ACCESSORY;
        case 6:
            return ITEM_ITEM;
        case 9:
            return ITEM_SEED;
        case 7:
            return ITEM_KEY;
        case 11:
            return ITEM_CASINO;
    }
    return ITEM_WEAPON;
}

THUMB status::UseItem::ThrowType status::UseItem::getThrowType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getThrow()) {
        case 0:
            return THROW_NG;
        case 1:
            return THROW_OK;
        case 2:
            return THROW_DIFFICULT;
    }
    return THROW_NG;
}

THUMB status::UseItem::SellType status::UseItem::getSellType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getSell()) {
        case 0:
            return SELL_NG;
        case 1:
            return SELL_OK;
        case 2:
            return SELL_DIFFICULT;
    }
    return SELL_NG;
}

THUMB bool status::UseItem::isCurse(int itemIndex)
{
    setItemRecord(itemIndex);
    if (itemData2_->getCurse()) {
        return true;
    }
    return false;
}

THUMB bool status::UseItem::isLost(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getLost()) {
        case 0:
            return false;
        case 1:
            return true;
    }
    return true;
}

THUMB bool status::UseItem::isOrder(int itemIndex)
{
    setItemRecord(itemIndex);
    if (itemData2_->getOrderby()) {
        return true;
    }
    return false;
}

THUMB int status::UseItem::getSellPrice(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getSellPrice();
}

THUMB int status::UseItem::getBuyPrice(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getBuyPrice();
}

THUMB int status::UseItem::isEquipEnable(int equipAttrIndex, int itemIndex)
{
    if (allEquipment_) {
        return true;
    }
    setItemRecord(itemIndex);
    switch (equipAttrIndex) {
        case 1:
            if (itemData2_->getEquip1()) {
                return true;
            }
            break;
        case 2:
            if (itemData2_->getEquip2()) {
                return true;
            }
            break;
        case 3:
            if (itemData2_->getEquip3()) {
                return true;
            }
            break;
        case 4:
            if (itemData2_->getEquip4()) {
                return true;
            }
            break;
        case 5:
            if (itemData2_->getEquip5()) {
                return true;
            }
            break;
        case 6:
            if (itemData2_->getEquip6()) {
                return true;
            }
            break;
        case 7:
            if (itemData2_->getEquip7()) {
                return true;
            }
            break;
        case 8:
            if (itemData2_->getEquip8()) {
                return true;
            }
            break;
        case 9:
            if (itemData2_->getEquip9()) {
                return true;
            }
            break;
        case 10:
            if (itemData2_->getEquip10()) {
                return true;
            }
            break;
    }
    return false;
}

THUMB EquipType status::UseItem::getEquipType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (itemData2_->getEquipKind()) {
        case 1:
            return Attack;
        case 2:
            return Defence;
        case 3:
            return Agility;
    }
    return Attack;
}

THUMB EquipType status::UseItem::getEquipType2(int itemIndex)
{
    setItemRecord(itemIndex);
    return Cool;
}

THUMB int status::UseItem::getEquipValue(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getEffect();
}

THUMB int status::UseItem::getEquipValueCool(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getCool();
}

THUMB status::UseItem::UseType status::UseItem::getUseType(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (UseAction::getUseType(itemData2_->getAction())) {
        case UseAction::Myself:
            return Myself;
        case UseAction::Friend:
            return Friend;
        case UseAction::Enemy:
            return Enemy;
        case UseAction::Both:
            return Both;
        case UseAction::None:
            return None;
    }
    return None;
}

THUMB status::UseItem::UseArea status::UseItem::getUseArea(int itemIndex)
{
    setItemRecord(itemIndex);
    switch (UseAction::getUseArea(itemData2_->getAction())) {
        case UseAction::Zero:
            return Zero;
        case UseAction::One:
            return One;
        case UseAction::Group:
            return Group;
        case UseAction::All:
            return All;
        case UseAction::Horse:
            return Horse;
        case UseAction::UsuallyHorse:
            return UsuallyHorse;
        case UseAction::BattleHorse:
            return BattleHorse;
    }
    return Zero;
}

THUMB int status::UseItem::getUseAction(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getAction();
}

THUMB int status::UseItem::getBattleUseAction(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getBattleAction();
}

THUMB int status::UseItem::getMenuMessage(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getMenuMes();
}

THUMB bool status::UseItem::isBattleUse(int itemIndex)
{
    setItemRecord(itemIndex);
    if (itemData2_->getBattleAction() == 0x111) {
        return false;
    }
    setItemRecord(itemIndex);
    if (itemData2_->getBattleAction() == 0x112) {
        return false;
    }
    return true;
}

THUMB int status::UseItem::getTypeSortIndex(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getTypeSort();
}

THUMB int status::UseItem::getNameSortIndex(int itemIndex)
{
    setItemRecord(itemIndex);
    unsigned short* table = jp_tbl;
    Language language = g_Game.language_;
    if (language == Japanese) {
        table = jp_tbl;
    }
    if (language == English) {
        table = en_tbl;
    }
    if (language == French) {
        table = fr_tbl;
    }
    if (language == German) {
        table = de_tbl;
    }
    if (language == Italian) {
        table = it_tbl;
    }
    if (language == Spanish) {
        table = es_tbl;
    }
    return table[itemIndex];
}

THUMB int status::UseItem::getCommentType(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getCommentType();
}

THUMB int status::UseItem::getCasino(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getCasino();
}

THUMB int status::UseItem::getBlacksmithItem(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getBlacksmithItem();
}

THUMB int status::UseItem::getBlacksmithPrice(int itemIndex)
{
    setItemRecord(itemIndex);
    return itemData2_->getBlacksmithPrice();
}

THUMB __declspec(noinline) void status::UseItem::give(BaseHaveItem& srcHaveItem, int index, BaseHaveItem& desHaveItem)
{
    if (desHaveItem.getCount() == desHaveItem.getItemMax()) {
        if (desHaveItem.getItemMax() != 99) {
            int itemIndex = desHaveItem.getItem(desHaveItem.getCount() - 1);
            desHaveItem.del(desHaveItem.getCount() - 1);
            desHaveItem.add(srcHaveItem.getItem(index));
            srcHaveItem.del(index);
            srcHaveItem.add(itemIndex);
        }
    } else {
        desHaveItem.add(srcHaveItem.getItem(index));
        srcHaveItem.del(index);
    }
}

THUMB void status::UseItem::give2(HaveStatusInfo& srcHaveStatusInfo, int srcIndex, HaveItemSack& desHaveItemSack, int desIndex)
{
    int itemIndex = 0;
    if (desIndex == -1) {
        if (srcHaveStatusInfo.haveItem_.isEquipment(srcIndex)) {
            itemIndex = srcHaveStatusInfo.haveItem_.getItem(srcIndex);
        }
        give(srcHaveStatusInfo.haveItem_, srcIndex, desHaveItemSack);
        srcHaveStatusInfo.haveEquipment_.resetEquipment(itemIndex);
    } else {
        if (srcHaveStatusInfo.haveItem_.isEquipment(srcIndex)) {
            srcHaveStatusInfo.resetEquipment(srcIndex);
        }
        ItemData& srcItemData = srcHaveStatusInfo.haveItem_.itemArray_[srcIndex];
        int itemIndex = desHaveItemSack.getItem(desIndex);
        desHaveItemSack.add(srcItemData.index_);
        desHaveItemSack.del(desIndex);
        srcItemData.index_ = (unsigned char)itemIndex;
    }
}

THUMB void status::UseItem::give2(HaveItemSack& srcHaveItemSack, int srcIndex, HaveStatusInfo& desHaveStatusInfo, int desIndex)
{
    if (desIndex == -1) {
        give(srcHaveItemSack, srcIndex, desHaveStatusInfo.haveItem_);
    } else {
        int desItemIndex = 0;
        if (desHaveStatusInfo.haveItem_.isEquipment(desIndex)) {
            desItemIndex = desHaveStatusInfo.haveItem_.getItem(desIndex);
        }
        desHaveStatusInfo.haveEquipment_.resetEquipment(desItemIndex);
        ItemData& srcItemData = srcHaveItemSack.getItemData(srcIndex);
        ItemData& desItemData = desHaveStatusInfo.haveItem_.itemArray_[desIndex];
        unsigned short index = desItemData.index_;
        desItemData.index_ = srcItemData.index_;
        desItemData.setEquipment(false);
        srcHaveItemSack.del(srcIndex);
        srcHaveItemSack.add(index);
    }
}

THUMB void status::UseItem::give2(HaveStatusInfo& srcHaveStatusInfo, int srcIndex, HaveStatusInfo& desHaveStatusInfo, int desIndex)
{
    int srcItemIndex = 0;
    if (desIndex == -1) {
        if (srcHaveStatusInfo.haveItem_.isEquipment(srcIndex)) {
            srcItemIndex = srcHaveStatusInfo.haveItem_.getItem(srcIndex);
        }
        give(srcHaveStatusInfo.haveItem_, srcIndex, desHaveStatusInfo.haveItem_);
        srcHaveStatusInfo.haveEquipment_.resetEquipment(srcItemIndex);
    } else {
        if (srcHaveStatusInfo.haveItem_.isEquipment(srcIndex)) {
            srcHaveStatusInfo.haveEquipment_.resetEquipment(srcHaveStatusInfo.haveItem_.getItem(srcIndex));
        }
        if (desHaveStatusInfo.haveItem_.isEquipment(desIndex)) {
            desHaveStatusInfo.haveEquipment_.resetEquipment(desHaveStatusInfo.haveItem_.getItem(desIndex));
        }
        ItemData& srcItemData = srcHaveStatusInfo.haveItem_.itemArray_[srcIndex];
        ItemData& desItemData = desHaveStatusInfo.haveItem_.itemArray_[desIndex];
        srcItemData.setEquipment(false);
        desItemData.setEquipment(false);
        unsigned short index = srcItemData.index_;
        srcItemData.index_ = desItemData.index_;
        desItemData.index_ = index;
        srcHaveStatusInfo.haveItem_.sortEquipment();
        desHaveStatusInfo.haveItem_.sortEquipment();
    }
}

THUMB int status::UseItem::getJudgeMessageCount(int itemIndex)
{
    dq6::level::AppriseItem* appriseItem = dq6::level::AppriseItem::getRecord(itemIndex);
    int count = 0;
    if (appriseItem->getMessage1()) {
        count++;
    }
    if (appriseItem->getMessage2()) {
        count++;
    }
    if (appriseItem->getMessage3()) {
        count++;
    }
    if (appriseItem->getMessage4()) {
        count++;
    }
    if (appriseItem->getMessage5()) {
        count++;
    }
    if (appriseItem->getMessage6()) {
        count++;
    }
    if (appriseItem->getMessage7()) {
        count++;
    }
    return count;
}

THUMB int status::UseItem::getJudgeMessage(int itemIndex, int index)
{
    dq6::level::AppriseItem* appriseItem = dq6::level::AppriseItem::getRecord(itemIndex);
    int message;
    switch (index) {
        case 0:
            message = appriseItem->getMessage1();
            break;
        case 1:
            message = appriseItem->getMessage2();
            break;
        case 2:
            message = appriseItem->getMessage3();
            break;
        case 3:
            message = appriseItem->getMessage4();
            break;
        case 4:
            message = appriseItem->getMessage5();
            break;
        case 5:
            message = appriseItem->getMessage6();
            break;
        case 6:
            message = appriseItem->getMessage7();
            break;
        case 7:
            message = appriseItem->getMessage8();
            break;
        case 8:
            message = appriseItem->getMessage9();
            break;
        default:
            message = 0;
            break;
    }
    return message;
}

