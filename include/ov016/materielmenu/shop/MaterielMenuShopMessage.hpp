#pragma once
#include <globaldefs.h>

namespace menu {
    // DQ VI (iOS name): the shop messages (DQ V MaterielMenu_SHOP_MESSAGE_MANAGER), read from the materiel menu message table
    struct MaterielMenuShopMessage {
        int idle();
        int buy();
        int sell();
        int yameru();
        int cancel();
        void noMoney(int* mes);
        void buyItem(int plural, bool battleUse, int* mes);
        int haveItemMax();
        void buyToSack(bool haveMoney, int* mes);
        int getItem(bool isBasha, int isDeath);
        int checkMoney(int overItem, int haveNoMoney, int* mes);
        int haveOther();
        int haveWhose();
        int haveSomething();
        int sortEnd();
        int checkEquip(bool equip);
        void equipItem(int* mes);
        void haveNoItem(int fukuro, int* mes);
        int sellOK();
        int sellHowMany();
        int sellPluralSellOK();
        void sellNG(bool sellYet, int* mes);
        int sellDifficult();
        void celectNo(bool sellYet, int* mes);
        void sellEnd(bool sellYet, int* mes);
        void overMoney(int* mes);
    };
}
