#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

void fld::FieldSystemVehicle::initialize()
{
    FieldVehicleManager::getSingleton()->initialize();
}

void fld::FieldSystemVehicle::terminate()
{
    FieldVehicleManager::getSingleton()->terminate();
}

void fld::FieldSystemVehicle::execute()
{
    FieldVehicleManager::getSingleton()->execute();
}

void fld::FieldSystemVehicle::draw()
{
}
