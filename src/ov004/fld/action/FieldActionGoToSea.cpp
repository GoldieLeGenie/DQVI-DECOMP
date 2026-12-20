#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldWindowSystem.hpp"

#pragma thumb on

void fld::FieldActionGoToSea::setupAction()
{
    isActionEnd_ = 0;
    end_ = 0;
    padInput_ = 1;
    counter_ = 0;
    message_ = 0;
    FieldVehicleManager::getSingleton()->getShip()->setRideVehicle(true);
    cmn::g_cmnPartyInfo.rideOnType_ = 2;
}

void fld::FieldActionGoToSea::endAction()
{
    FieldVehicleManager::getSingleton()->getVehicle578()->setRideVehicle(false);
}

void fld::FieldActionGoToSea::execute()
{
    if (execSound() == false) {
        if (counter_ == 300) {
            FieldVehicleManager::getSingleton()->getShip()->startDiveAnimation();
        }
        return;
    }
    if (FieldVehicleManager::getSingleton()->getShip()->diveMessage() == 1) {
        if (g_AreaFlag.check(0x31) == false) {
            FieldWindowSystem::getSingleton()->openMessage(0xc420f, 1);
            g_AreaFlag.set(0x31);
            message_ = 1;
            return;
        }
        FieldVehicleShip* ship = FieldVehicleManager::getSingleton()->getShip();
        ship->diveMessage() = 0;
        ship->getDiveObject().pause(0);
        return;
    }
    if (FieldWindowSystem::getSingleton()->message_open_ == 0 && message_ == 1) {
        FieldVehicleShip* ship = FieldVehicleManager::getSingleton()->getShip();
        ship->diveMessage() = 0;
        ship->getDiveObject().pause(0);
        message_ = 0;
    }
    if (isAnimEnd() == true && end_ != 1) {
        cmn::g_BasicMapLink.setDirectFieldPosition(2, position_, dirIdx_);
        end_ = 1;
    }
}

bool fld::FieldActionGoToSea::isAnimEnd()
{
    return FieldVehicleManager::getSingleton()->getShip()->isEndDive();
}

bool fld::FieldActionGoToSea::execSound()
{
    if (counter_ == 0) {
        SoundManager::playBgm(0x2e, 1);
        counter_++;
    } else if (counter_ > 500) {
        SoundManager::stopBgm(0);
        return true;
    }
    counter_++;
    return false;
}
