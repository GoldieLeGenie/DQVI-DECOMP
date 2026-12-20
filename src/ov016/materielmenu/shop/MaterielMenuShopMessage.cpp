#include "ov016/materielmenu/shop/MaterielMenuShopMessage.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"

#pragma thumb on

namespace menu {

int MaterielMenuShopMessage::idle()
{
    return MaterielMenuMessage::getMessageNo(1);
}

int MaterielMenuShopMessage::buy()
{
    return MaterielMenuMessage::getMessageNo(2);
}

int MaterielMenuShopMessage::sell()
{
    return MaterielMenuMessage::getMessageNo(0x16);
}

int MaterielMenuShopMessage::yameru()
{
    return MaterielMenuMessage::getMessageNo(0x25);
}

int MaterielMenuShopMessage::cancel()
{
    return MaterielMenuMessage::getMessageNo(0x24);
}

void MaterielMenuShopMessage::noMoney(int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(3);
    mes[1] = MaterielMenuMessage::getMessageNo(0x24);
}

void MaterielMenuShopMessage::buyItem(int plural, bool battleUse, int* mes)
{
    int buy = MaterielMenuMessage::getMessageNo(4);
    int buyPlural = MaterielMenuMessage::getMessageNo(5);
    int use = MaterielMenuMessage::getMessageNo(6);
    int ask = MaterielMenuMessage::getMessageNo(7);
    if (plural && battleUse) {
        mes[0] = buyPlural;
        mes[1] = use;
        mes[2] = ask;
        return;
    }
    if (battleUse) {
        mes[0] = buy;
        mes[1] = use;
        mes[2] = ask;
        return;
    }
    if (plural) {
        mes[0] = buyPlural;
        mes[1] = ask;
        return;
    }
    mes[0] = buy;
    mes[1] = ask;
}

int MaterielMenuShopMessage::haveItemMax()
{
    return MaterielMenuMessage::getMessageNo(9);
}

void MaterielMenuShopMessage::buyToSack(bool haveMoney, int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(8);
    if (haveMoney) {
        mes[1] = MaterielMenuMessage::getMessageNo(0x15);
        return;
    }
    mes[1] = MaterielMenuMessage::getMessageNo(0x24);
}

int MaterielMenuShopMessage::getItem(bool isBasha, int isDeath)
{
    if (isBasha) {
        return MaterielMenuMessage::getMessageNo(0x13);
    }
    if (isDeath) {
        return MaterielMenuMessage::getMessageNo(0x12);
    }
    return MaterielMenuMessage::getMessageNo(0x11);
}

int MaterielMenuShopMessage::checkMoney(int overItem, int haveNoMoney, int* mes)
{
    int count = 1;
    int over = MaterielMenuMessage::getMessageNo(0x14);
    int other = MaterielMenuMessage::getMessageNo(0x15);
    int cancel = MaterielMenuMessage::getMessageNo(0x24);
    if (overItem && haveNoMoney) {
        mes[0] = over;
        mes[1] = cancel;
        count = 2;
    }
    else if (overItem) {
        mes[0] = over;
        mes[1] = other;
        count = 2;
    }
    else if (haveNoMoney) {
        mes[0] = cancel;
    }
    else {
        mes[0] = other;
    }
    return count;
}

int MaterielMenuShopMessage::haveOther()
{
    return MaterielMenuMessage::getMessageNo(0xc);
}

int MaterielMenuShopMessage::haveWhose()
{
    return MaterielMenuMessage::getMessageNo(7);
}

int MaterielMenuShopMessage::haveSomething()
{
    return MaterielMenuMessage::getMessageNo(0xb);
}

int MaterielMenuShopMessage::sortEnd()
{
    return MaterielMenuMessage::getMessageNo(0xa);
}

int MaterielMenuShopMessage::checkEquip(bool equip)
{
    if (equip) {
        return MaterielMenuMessage::getMessageNo(0xd);
    }
    return MaterielMenuMessage::getMessageNo(0x10);
}

void MaterielMenuShopMessage::equipItem(int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(0xe);
    mes[1] = MaterielMenuMessage::getMessageNo(0xf);
}

void MaterielMenuShopMessage::haveNoItem(int fukuro, int* mes)
{
    if (fukuro) {
        mes[0] = MaterielMenuMessage::getMessageNo(0x18);
    }
    else {
        mes[0] = MaterielMenuMessage::getMessageNo(0x17);
    }
    mes[1] = MaterielMenuMessage::getMessageNo(0x24);
}

int MaterielMenuShopMessage::sellOK()
{
    return MaterielMenuMessage::getMessageNo(0x1c);
}

int MaterielMenuShopMessage::sellHowMany()
{
    return MaterielMenuMessage::getMessageNo(0x1d);
}

int MaterielMenuShopMessage::sellPluralSellOK()
{
    return MaterielMenuMessage::getMessageNo(0x1e);
}

void MaterielMenuShopMessage::sellNG(bool sellYet, int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(0x19);
    mes[1] = MaterielMenuMessage::getMessageNo(0x1a);
    if (sellYet) {
        mes[2] = MaterielMenuMessage::getMessageNo(0x24);
        return;
    }
    mes[2] = MaterielMenuMessage::getMessageNo(0x23);
}

int MaterielMenuShopMessage::sellDifficult()
{
    return MaterielMenuMessage::getMessageNo(0x1b);
}

void MaterielMenuShopMessage::celectNo(bool sellYet, int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(0x1f);
    if (sellYet) {
        mes[1] = MaterielMenuMessage::getMessageNo(0x24);
        return;
    }
    mes[1] = MaterielMenuMessage::getMessageNo(0x23);
}

void MaterielMenuShopMessage::sellEnd(bool sellYet, int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(0x22);
    if (sellYet) {
        mes[1] = MaterielMenuMessage::getMessageNo(0x24);
        return;
    }
    mes[1] = MaterielMenuMessage::getMessageNo(0x23);
}

void MaterielMenuShopMessage::overMoney(int* mes)
{
    mes[0] = MaterielMenuMessage::getMessageNo(0x20);
    mes[1] = MaterielMenuMessage::getMessageNo(0x21);
    mes[2] = MaterielMenuMessage::getMessageNo(0x24);
}

}
