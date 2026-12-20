#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

const int fld::FieldVehicleLiner::SHIP_OFFSET = 6;
const int fld::FieldVehicleLiner::WAVE_OFFSET = 0xb;

fld::FieldVehicleLiner::FieldVehicleLiner()
{
    setInstance(8);
}

fld::FieldVehicleLiner::~FieldVehicleLiner()
{
}

void fld::FieldVehicleLiner::setup()
{
    sprite_.setup(0x12e, 0, 0);
    wave_.setup(0x12f);
    FieldVehicleBase::setup();
    sprite_.setAnimFlag(0);
    sprite_.setShadowFlag(0);
    wave_.setShadowFlag(0);
    counter_ = 0;
}

void fld::FieldVehicleLiner::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    wave_.cleanup();
}

void fld::FieldVehicleLiner::draw()
{
    int offset[7] = { 0, 1, 2, 2, 1, 0, -1 };
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    sprite_.setPosition(pos.vx, pos.vy + SHIP_OFFSET + offset[counter_ / 12]);
    wave_.setPosition(pos.vx, pos.vy + WAVE_OFFSET);
    if (rideVehicle_ != 0) {
        sprite_.draw();
        wave_.draw();
        if (SpriteCharacter::isAllAnimation()) {
            counter_++;
        }
    }
    if (counter_ == 0x54) {
        counter_ = 0;
    }
}

void fld::FieldVehicleLiner::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    wave_.setDirection(dir);
    sprite_.setDirection(dir);
}

void fld::FieldVehicleLiner::setDepth(int depth)
{
    sprite_.depth_ = depth;
    wave_.depth_ = depth + 1;
}

void fld::FieldVehicleLiner::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
}

int fld::FieldVehicleLiner::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleLiner::setRideVehicle(bool flag)
{
    FieldVehicleBase::setRideVehicle(flag);
    if (rideVehicle_ == 0) {
        sprite_.setAnimFlag(0);
    }
}
