#include "ov001/town/TownVehicleManager.hpp"

#pragma thumb on

twn::TownVehicleManager* twn::TownVehicleManager::getSingleton()
{
    static TownVehicleManager m_singleton;
    return &m_singleton;
}

void twn::TownVehicleManager::initialize()
{
    vehicle_.setup();
    raft_.setup();
}

void twn::TownVehicleManager::execute()
{
}

void twn::TownVehicleManager::terminate()
{
    vehicle_.cleanup();
    raft_.cleanup();
}

twn::TownVehicleShip::TownVehicleShip()
{
    setInstance(0);
}

twn::TownVehicleShip::~TownVehicleShip()
{
}

void twn::TownVehicleShip::setup()
{
    cmn::VehicleBase::setup();
}

void twn::TownVehicleShip::cleanup()
{
}
