#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

fld::FieldVehicleCarpet::FieldVehicleCarpet()
{
    setInstance(6);
}

fld::FieldVehicleCarpet::~FieldVehicleCarpet()
{
}

void fld::FieldVehicleCarpet::setup()
{
    sprite_.setup(0x130, 0, 0);
    shadow_.setup(0x131, 0, 0);
    FieldVehicleBase::setup();
    shadow_.setAlpha(0x10);
    sprite_.setShadowFlag(0);
    shadow_.setShadowFlag(0);
    shadow_.setPolygonID(0x1f);
    setDisplay(0);
    offset_ = 6;
}

void fld::FieldVehicleCarpet::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    shadow_.cleanup();
}

void fld::FieldVehicleCarpet::draw()
{
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    pos.vy += offset_;
    sprite_.setPosition(pos.vx, pos.vy - drawHeight_);
    shadow_.setPosition(pos.vx, pos.vy);
    sprite_.draw();
    shadow_.draw();
}

void fld::FieldVehicleCarpet::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    shadow_.setDirection(dir);
    sprite_.setDirection(dir);
}

void fld::FieldVehicleCarpet::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

int fld::FieldVehicleCarpet::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleCarpet::setDepth(int depth)
{
    sprite_.depth_ = depth;
    shadow_.depth_ = depth - 1;
}
