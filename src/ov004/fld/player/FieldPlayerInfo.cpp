#pragma ipa file
#include "ov004/fld/FieldPlayerInfo.hpp"

#pragma thumb on

const dss::Fix32 fld::FieldPlayerInfo::walkR(0x6000);
const dss::Fix32 fld::FieldPlayerInfo::shipR(0x7000);
const dss::Fix32 fld::FieldPlayerInfo::carpetR(0x6000);
const dss::Fix32 fld::FieldPlayerInfo::bedR(0x6000);
const dss::Fix32 fld::FieldPlayerInfo::speed(0x1800);
const dss::Fix32 fld::FieldPlayerInfo::xSpeed(0x1000);
const dss::Fix32 fld::FieldPlayerInfo::ySpeed(0x1000);
const dss::Fix32 fld::FieldPlayerInfo::vehicleSearchR(0x14000);
const dss::Fix32 fld::FieldPlayerInfo::carpetSpeed(0x3000);
const dss::Fix32 fld::FieldPlayerInfo::carpetXSpeed(0x2000);
const dss::Fix32 fld::FieldPlayerInfo::carpetYSpeed(0x2000);
const dss::Fix32 fld::FieldPlayerInfo::balSpeed(0x2000);
const dss::Fix32 fld::FieldPlayerInfo::balXSpeed(0x1800);
const dss::Fix32 fld::FieldPlayerInfo::balYSpeed(0x1800);
const dss::Fix32 fld::FieldPlayerInfo::shipCollOffset(0x2000);
const dss::Fix32 fld::FieldPlayerInfo::islandCollOffset(0xa000);
const dss::Fix32 fld::FieldPlayerInfo::bubbleCollOffset(0x2000);
const dss::Fix32 fld::FieldPlayerInfo::carpetCollOffset(0);
const dss::Fix32 fld::FieldPlayerInfo::bedCollOffset(0);

fld::FieldPlayerInfo fld::g_FieldPlayerInfo;

void fld::FieldPlayerInfo::initialize()
{
    walkR_ = walkR;
    shipR_ = shipR;
    unkR_08 = shipR;
    unkR_0c = shipR;
    carpetR_ = carpetR;
    bedR_ = bedR;
    speed_ = speed;
    xSpeed_ = xSpeed;
    ySpeed_ = ySpeed;
    carpetSpeed_ = carpetSpeed;
    carpetXSpeed_ = carpetXSpeed;
    carpetYSpeed_ = carpetYSpeed;
    vehicleSearchR_ = vehicleSearchR;
    balSpeed_ = balSpeed;
    balXSpeed_ = balXSpeed;
    balYSpeed_ = balYSpeed;
    shipHeight_ = shipCollOffset;
    unkHeight_44 = islandCollOffset;
    unkHeight_48 = bubbleCollOffset;
    carpetHeight_ = carpetCollOffset;
    bedHeight_ = bedCollOffset;
    flag_.clear();
    getOnShipLock_ = 0;
    vehicleSearchLock_ = 0;
    getOffShip_ = 0;
    pegasusCall_ = 0;
    flag_.set(FLAG_GET_ON_SHIP);
}

bool fld::FieldPlayerInfo::isGetOnShip()
{
    return flag_.check(FLAG_GET_ON_SHIP);
}

void fld::FieldPlayerInfo::setGetOnShip(bool flag)
{
    if (flag == true) {
        flag_.set(FLAG_GET_ON_SHIP);
    } else {
        flag_.remove(FLAG_GET_ON_SHIP);
    }
}

bool fld::FieldPlayerInfo::isDefaultAction()
{
    if (flag_.check(FLAG_DEFAULT_ACTION)) {
        return true;
    }
    return false;
}

void fld::FieldPlayerInfo::setDefaultAction(bool flag)
{
    if (flag == true) {
        flag_.set(FLAG_DEFAULT_ACTION);
    } else {
        flag_.remove(FLAG_DEFAULT_ACTION);
    }
}
