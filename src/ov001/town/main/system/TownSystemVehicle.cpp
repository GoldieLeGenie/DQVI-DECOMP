#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownVehicleManager.hpp"

#pragma thumb on

void twn::TownSystemVehicle::initialize()
{
    TownVehicleManager::getSingleton()->initialize();
}

void twn::TownSystemVehicle::terminate()
{
    TownVehicleManager::getSingleton()->terminate();
}

void twn::TownSystemVehicle::execute()
{
    TownVehicleManager::getSingleton()->execute();
}

void twn::TownSystemVehicle::draw()
{
}
