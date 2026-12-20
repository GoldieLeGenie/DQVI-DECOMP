#include "ov004/fld/FieldPlayerUtility.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/status/StoryStatus.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

fld::FieldPlayerActionCheck fld::g_FieldPlayerActionCheck;

bool fld::FieldPlayerActionCheck::isActionBed()
{
    FieldVehicleBase* bed = FieldVehicleManager::getSingleton()->getVehicle(0x3b0);
    if (bed->enable_ == 0) {
        return false;
    }
    if (status::g_Story.isKeyFlag(4) == false) {
        return false;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x17) {
        return true;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x18) {
        g_FieldPlayerInfo.setDefaultAction(true);
        return true;
    }
    if (FieldActionCalculate::searchObject(cmn::g_cmnPartyInfo.position_, bed->getPosition(), g_FieldPlayerInfo.vehicleSearchR_) == true) {
        if (g_FieldPlayerInfo.vehicleSearchLock_ != 1) {
            return true;
        }
        return false;
    }
    g_FieldPlayerInfo.vehicleSearchLock_ = 0;
    return false;
}

bool fld::FieldPlayerActionCheck::isActionShip()
{
    dss::Fix32Vector3 offset(0, 0, 0);
    dss::Fix32 r;
    FieldVehicleBase* ship;
    switch (g_Global.getFieldType()) {
    case 0:
        ship = FieldVehicleManager::getSingleton()->getVehicle(0x2c4);
        r = g_FieldPlayerInfo.getIslandR() + g_FieldPlayerInfo.getWalkR() * 2;
        offset.vy = g_FieldPlayerInfo.getIslandHeight() * -1;
        break;
    case 1:
        ship = FieldVehicleManager::getSingleton()->getShip();
        r = g_FieldPlayerInfo.getShipR() + g_FieldPlayerInfo.getWalkR() * 2;
        offset.vy = g_FieldPlayerInfo.getShipHeight() * -1;
        break;
    default:
        return false;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x19) {
        g_FieldPlayerInfo.setDefaultAction(true);
        return true;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x1b) {
        g_FieldPlayerInfo.setDefaultAction(true);
        return true;
    }
    if (g_FieldPlayerInfo.isGetOnShip() == false) {
        return false;
    }
    if (g_FieldPlayerInfo.getOnShipLock_ == 1) {
        return false;
    }
    if (ship->enable_ == 0) {
        return false;
    }
    switch (g_Global.getFieldType()) {
    case 0:
        if (status::g_Story.isKeyFlag(3) == false) {
            return false;
        }
        break;
    case 1:
        if (status::g_Story.isKeyFlag(2) == false) {
            return false;
        }
        break;
    default:
        return false;
    }
    dss::Fix32Vector3 pos = ship->getPosition() + offset;
    if (FieldActionCalculate::searchObject(cmn::g_cmnPartyInfo.position_, pos, r) == true) {
        dss::Fix32Vector3 vec = pos - cmn::g_cmnPartyInfo.position_;
        vec.vz = 0L;
        vec.normalize();
        dss::Fix32Vector3 dir = FieldActionCalculate::getVector3ByDir8(cmn::g_cmnPartyInfo.dirIdx_);
        if (vec * dir <= dss::Fix32(0xb50)) {
            return false;
        }
        return true;
    }
    return false;
}

bool fld::FieldPlayerActionCheck::isActionCarpet()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0xe) {
        return true;
    }
    return false;
}

bool fld::FieldPlayerActionCheck::isActionPegasus()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x10) {
        return true;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x11) {
        g_FieldPlayerInfo.setDefaultAction(true);
        return true;
    }
    return false;
}

bool fld::FieldPlayerActionCheck::isActionRura()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 1) {
        return true;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 3) {
        return true;
    }
    return false;
}

bool fld::FieldPlayerActionCheck::isActionGoToFieldSea()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x12) {
        return true;
    }
    return false;
}

bool fld::FieldPlayerActionCheck::isActionGoToFieldDown()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x13) {
        return true;
    }
    return false;
}
