#include "main/cmn/VehicleBase.hpp"

#pragma thumb on

void cmn::VehicleBase::setInstance(int index)
{
    data_ = &g_Vehicle.vehicle_[index];
}

void cmn::VehicleBase::setup()
{
    enable_ = true;
}

void cmn::VehicleBase::cleanup()
{
    enable_ = false;
}

void cmn::VehicleBase::setPosition(dss::Fix32Vector3& pos)
{
    data_->position_ = pos;
}

dss::Fix32Vector3& cmn::VehicleBase::getPosition()
{
    return data_->position_;
}

void cmn::VehicleBase::setDirection(unsigned short dir)
{
    data_->area_ = dir;
}

unsigned short cmn::VehicleBase::getDirection()
{
    return data_->area_;
}

void cmn::VehicleBase::setMapId(int id)
{
    data_->mapId_ = id;
}

int cmn::VehicleBase::getMapId()
{
    return data_->mapId_;
}
