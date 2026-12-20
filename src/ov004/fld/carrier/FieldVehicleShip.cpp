#pragma ipa file
#include "ov004/fld/FieldVehicleManager.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/DisplayManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

const int fld::FieldVehicleShip::SHIP_OFFSET = 6;
const int fld::FieldVehicleShip::WAVE_OFFSET = 0xb;

inline LZDataObject::LZDataObject()
{
}

inline DSSAObject2D::DSSAObject2D()
{
}

inline DSSAObject2D::~DSSAObject2D()
{
}

fld::FieldVehicleShip::FieldVehicleShip()
{
    setInstance(2);
}

fld::FieldVehicleShip::~FieldVehicleShip()
{
}

void fld::FieldVehicleShip::setup()
{
    char path[0x80];
    sprite_.setup(0x13a, 0, 0);
    wave_.setup(0x12f);
    FieldVehicleBase::setup();
    sprite_.setAnimFlag(0);
    sprite_.setShadowFlag(0);
    wave_.setShadowFlag(0);
    counter_ = 0;
    dss::sprintf_s(path, sizeof(path), "data/chr/h603.tex.lz");
    texData_.setup(path, 1, 1);
    texture_ = (TextureObject*)texData_.getAddr();
    texture_->loadToVram(1);
    dss::sprintf_s(path, sizeof(path), "data/chr/h603.anm.lz");
    anmData_.setup(path, 1, 1);
    dive_.setup(getArchiveFile(anmData_.getAddr(), 0));
    dive_.setTexture(texture_);
    dive_.pause(1);
    diveCounter_ = 0;
    diving_ = 0;
    diveMessage_ = 1;
    diveSink_ = 6;
}

void fld::FieldVehicleShip::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    wave_.cleanup();
    texture_->freeVram();
    texData_.cleanup();
    dive_.cleanup();
    anmData_.cleanup();
}

void fld::FieldVehicleShip::startDiveAnimation()
{
    dive_.start(0);
    diving_ = 1;
    diveMessage_ = 0;
    diveCounter_ = 0;
    sprite_.setSize(sprite_.frameWidth_, sprite_.frameHeight_);
    sprite_.setTexCoord(0, 0, sprite_.frameWidth_, sprite_.frameHeight_);
    sprite_.setDisplayEnable(1);
    wave_.setDisplayEnable(1);
}

bool fld::FieldVehicleShip::isEndDive()
{
    if (sprite_.frameHeight_ - (diveCounter_ - 0x31) <= 0) {
        return true;
    }
    return false;
}

void fld::FieldVehicleShip::draw()
{
    int offset[7] = { 0, 1, 2, 2, 1, 0, -1 };
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    if (diving_ != 0) {
        if (getDisplayFrame() & 1) {
            if (diveCounter_ == 0x30) {
                diveMessage_ = 1;
                dive_.pause(1);
                diveCounter_++;
            }
            if (diveCounter_ >= 0x31) {
                wave_.setDisplayEnable(0);
                sprite_.setPosition(pos.vx, diveCounter_ - 0x31 + (pos.vy + SHIP_OFFSET + offset[counter_ / 12]));
                wave_.setPosition(pos.vx, pos.vy + WAVE_OFFSET);
                if (sprite_.isDisplayEnable()) {
                    int height = sprite_.frameHeight_ - (diveCounter_ - 0x31) - diveSink_;
                    sprite_.setSize(sprite_.frameWidth_, height);
                    sprite_.setTexCoord(0, 0, sprite_.frameWidth_, height);
                    if (height == 0) {
                        sprite_.setDisplayEnable(0);
                    }
                }
            } else {
                sprite_.setPosition(pos.vx, pos.vy + SHIP_OFFSET + offset[counter_ / 12]);
                wave_.setPosition(pos.vx, pos.vy + WAVE_OFFSET);
            }
            wave_.draw();
            sprite_.draw();
            if (dive_.isPause() == false) {
                dss::Fix32Vector3 dive(0, 0, 0);
                dive.vy.value = (drawHeight_ + offset[counter_ / 12]) << 12;
                if (getDirection() == 2) {
                    dive.vx.value = 0x2000;
                } else if (getDirection() == 6) {
                    dive.vx.value = -0x1000;
                }
                dive_.setPosition(dive);
                dive_.draw();
                dive_.execute();
                if (dive_.isEnd()) {
                    dive_.pause(1);
                }
            }
            if (diveMessage_ == 0) {
                diveCounter_++;
                return;
            }
            dss::Fix32Vector3 dive;
            dive.vy.value = (drawHeight_ + offset[counter_ / 12]) << 12;
            if (getDirection() == 2) {
                dive.vx.value = 0x2000;
            } else if (getDirection() == 6) {
                dive.vx.value = -0x1000;
            }
            dive_.setPosition(dive);
            dive_.draw();
        }
        return;
    }
    sprite_.setPosition(pos.vx, pos.vy + SHIP_OFFSET + offset[counter_ / 12]);
    wave_.setPosition(pos.vx, pos.vy + WAVE_OFFSET);
    if (rideVehicle_ != 0) {
        wave_.draw();
        if (SpriteCharacter::isAllAnimation()) {
            counter_++;
        }
    }
    if (FieldStage::getSingleton()->fieldData.flat_ != 0) {
        sprite_.draw();
    } else {
        sprite_.drawFlat();
    }
    if (counter_ == 0x54) {
        counter_ = 0;
    }
}

void fld::FieldVehicleShip::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    wave_.setDirection(dir);
    sprite_.setDirection(dir);
}

void fld::FieldVehicleShip::setDepth(int depth)
{
    sprite_.depth_ = depth;
    wave_.depth_ = depth + 1;
}

void fld::FieldVehicleShip::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
}

int fld::FieldVehicleShip::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleShip::setRideVehicle(bool flag)
{
    FieldVehicleBase::setRideVehicle(flag);
    if (rideVehicle_ == 0) {
        sprite_.setAnimFlag(0);
    }
}
