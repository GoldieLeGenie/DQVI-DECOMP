#pragma ipa file
#include "ov004/fld/FieldVehicleManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

namespace dss {
    template <> int abs<int>(int a);
}

fld::FieldVehiclePegasus::FieldVehiclePegasus()
{
    setInstance(7);
}

fld::FieldVehiclePegasus::~FieldVehiclePegasus()
{
}

void fld::FieldVehiclePegasus::setup()
{
    sprite_.setup(0x132, 4, 4);
    shadow_.setup(0x139, 4, 4);
    FieldVehicleBase::setup();
    sprite_.setPingPong(0);
    sprite_.setShadowFlag(0);
    shadow_.setPingPong(0);
    shadow_.setShadowFlag(0);
    shadow_.setAlpha(0x10);
    shadow_.setPolygonID(0x1f);
    setDisplay(0);
    warp_ = 0;
    landing_ = 0;
    counter_ = 0;
    speed_ = dss::Fix32(0x66);
    unused_2ac = 0L;
    blur_ = 4;
    warpFog_ = 0xc;
    warpFrame_ = 0x90;
    shadowOffset_ = 0x10;
    cartShadowOffset_ = 8;
    cart_ = 0;
    cartDir_ = 0;
}

void fld::FieldVehiclePegasus::cleanup()
{
    if (rideVehicle_ != 0) {
        cartShadow_.cleanup();
    }
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    shadow_.cleanup();
}

void fld::FieldVehiclePegasus::draw()
{
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    const dss::Vector2<int> org = pos;
    sprite_.setPosition(pos.vx, pos.vy - drawHeight_);
    int x = org.vx;
    int y = org.vy;
    pos.vy += shadowOffset_;
    shadow_.setPosition(pos.vx, pos.vy);
    sprite_.draw();
    shadow_.draw();
    if (cart_ != 0) {
        int display = cart_->isDisplayEnable();
        dss::Vector2<int> cart = FieldStage::getSingleton()->calcDrawPosition(cartPos_);
        if (y < cart.vy) {
            cart_->depth_ = cartDepth_ + 1;
        } else {
            cart_->depth_ = cartDepth_ - 1;
        }
        int dx = x - cart.vx;
        if (dss::abs<int>(dx) == 0x12) {
            if (dx < 0) {
                cart.vx--;
            } else {
                cart.vx++;
            }
        }
        int dy = y - cart.vy;
        if (dss::abs<int>(dy) == 0x12) {
            if (dy < 0) {
                cart.vy--;
            } else {
                cart.vy++;
            }
        }
        dss::Vector2<int> shadow = cart;
        shadow.vy += cartShadowOffset_;
        cartShadow_.setDirection(cartDir_);
        cartShadow_.setPosition(shadow);
        cartShadow_.draw();
        cart.vy -= drawHeight_;
        cart_->setPosition(cart);
        cart_->setDirection(cartDir_);
        cart_->setDisplayEnable(1);
        cart_->draw();
        cart_->setDisplayEnable(display);
    }
}

void fld::FieldVehiclePegasus::execute()
{
    if (warp_ != 0) {
        FieldStage::getSingleton()->fieldData.offset_ = stageOffset_ + counter_;
        counter_++;
    } else if (landing_ != 0) {
        FieldStage::getSingleton()->fieldData.offset_ = stageOffset_ - counter_ / 2;
        counter_ += 2;
    }
}

void fld::FieldVehiclePegasus::setCartPosition(const dss::Fix32Vector3& pos)
{
    cartPos_ = pos;
    dss::Vector2<int> cart = FieldStage::getSingleton()->calcDrawPosition((dss::Fix32Vector3&)pos);
    cart.vy -= drawHeight_;
    if (cart_ != 0) {
        cart_->setPosition(cart);
    }
}

void fld::FieldVehiclePegasus::startWarpAnimation()
{
    warp_ = 1;
    counter_ = 0;
    stageOffset_ = FieldStage::getSingleton()->fieldData.offset_;
    setDirection(4);
    dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(blur_, 0x10 - blur_);
    int fog = warpFog_;
    FieldStage::getSingleton()->fieldData.drawMargin_ = fog;
}

void fld::FieldVehiclePegasus::startLandingAnimation()
{
    landing_ = 1;
    counter_ = 0;
    stageOffset_ = warpFrame_ / 2;
    setDirection(0);
    drawHeight_ = 0;
    dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(blur_, 0x10 - blur_);
    int fog = warpFog_ - 5;
    FieldStage::getSingleton()->fieldData.drawMargin_ = fog;
}

int fld::FieldVehiclePegasus::isEndWarp()
{
    if (counter_ >= warpFrame_) {
        if (warp_ != 0) {
            dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(0, 0x10);
        } else {
            dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(0x10, 0);
        }
        warp_ = 0;
        landing_ = 0;
        FieldStage::getSingleton()->fieldData.drawMargin_ = 4;
        return true;
    }
    return false;
}

void fld::FieldVehiclePegasus::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    sprite_.setDirection(dir);
    shadow_.setDirection(dir);
}

void fld::FieldVehiclePegasus::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

int fld::FieldVehiclePegasus::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehiclePegasus::setDepth(int depth)
{
    cartDepth_ = depth + 1;
    sprite_.depth_ = depth + 1;
    shadow_.depth_ = depth;
}

void fld::FieldVehiclePegasus::setRideVehicle(bool flag)
{
    FieldVehicleBase::setRideVehicle(flag);
    if (rideVehicle_ != 0) {
        setDepth(0x24);
    }
}

void fld::FieldVehiclePegasus::setupCartShadow()
{
    char path[0x80];
    cart_ = FieldPlayerManager::getSingleton().partyDraw_.getBashaDraw();
    cart_->setShadowFlag(0);
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", 0x134);
    cartShadow_.setup(path, 0x20, 0x20, 0);
    cartShadow_.setShadowFlag(0);
    cartShadow_.setAlpha(0x10);
    cartShadow_.setPolygonID(0x1f);
    cartShadow_.depth_ = cartDepth_;
}

void fld::FieldVehiclePegasus::cleanupCartShadow()
{
    if (cart_ != 0) {
        cart_->setShadowFlag(0);
    }
    cart_ = 0;
    cartShadow_.cleanup();
}
