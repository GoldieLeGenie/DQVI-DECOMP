#include "ov001/town/TownVehicleManager.hpp"

#pragma thumb on

twn::TownVehicleRaft::TownVehicleRaft()
{
    setInstance(1);
}

twn::TownVehicleRaft::~TownVehicleRaft()
{
}

void twn::TownVehicleRaft::setup()
{
    cmn::VehicleBase::setup();
}

void twn::TownVehicleRaft::cleanup()
{
}
