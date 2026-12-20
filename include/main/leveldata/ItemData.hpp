#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct ItemData {
        // DQ VI layout (from UseItem)
        unsigned long casino;                       // 0x00
        unsigned long menuMes;                      // 0x04
        unsigned long usageMes;               // 0x08
        unsigned short BuyPrice;                    // 0x0C
        unsigned short SellPrice;                   // 0x0E
        unsigned short action;                      // 0x10
        unsigned short battleAction;                // 0x12
        unsigned short typeSort;                    // 0x14
        unsigned short nameSort;              // 0x16
        unsigned short blacksmithItem;              // 0x18
        unsigned short blacksmithPrice;             // 0x1A
        unsigned short addAction;                   // 0x1C the action a weapon adds (ActionExecItem::getActionIndexAddAction)
        short effect;                               // 0x1E the equipment value
        unsigned char medal;               // 0x20
        unsigned char equipType;                    // 0x21
        unsigned char CommentID;               // 0x22
        unsigned char CommentType;                  // 0x23
        unsigned char type;                         // 0x24
        char cool;                                  // 0x25 the style points (getEquipValueCool)
        char defenceDamage;                         // 0x26 the damage an armour takes off its defence kinds (byte_29/byte_2A)
        char byte_27;                               // 0x27 1 equip 1, 2 lost, 4 curse, 8 important, 0x20/0x40/0x80 equip 2-4
        char byte_28;                               // 0x28 1/2/4 equip 5-7
        char byte_29;                               // 0x29 0x10/0x20 equip 8-9
        char byte_2A;                               // 0x2A 0x20 equip 10, 0xC0 sell
        char byte_2B;                               // 0x2B 3 throw, 0xC orderby, 0x30 equip type

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static ItemData* getRecord(int index);
        unsigned long getCasino();
        unsigned long getMenuMes();
        unsigned short getBuyPrice();
        unsigned short getSellPrice();
        short getEffect();
        unsigned short getAction();
        unsigned short getBattleAction();
        unsigned short getTypeSort();
        unsigned short getBlacksmithItem();
        unsigned short getBlacksmithPrice();
        unsigned char getEquipType();
        unsigned char getCommentType();
        unsigned char getType();
        char getCool();
        char getEquip1();
        char getEquip2();
        char getEquip3();
        char getEquip4();
        char getEquip5();
        char getEquip6();
        char getEquip7();
        char getEquip8();
        char getEquip9();
        char getEquip10();
        char getLost();
        char getCurse();
        char getImportant();
        char getSell();
        char getThrow();
        char getOrderby();
        int getEquipKind();     // DQ VI: int (no sign extension)
        static char dataRegion[11396];
        static void setup();
        static void cleanup();
    };
}
}
