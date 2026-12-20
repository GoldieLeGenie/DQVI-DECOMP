#pragma thumb on
#include "ov001/town/character/TownCharacterDrawBase.hpp"

twn::TownCharacterDrawBase::TownCharacterDrawBase()
{
    camera_ = 0;
    enable_ = 0;
}

twn::TownCharacterDrawBase::~TownCharacterDrawBase()
{
}

void twn::TownCharacterDrawBase::setup()
{
    enable_ = 1;
    display_ = 1;
}

void twn::TownCharacterDrawBase::cleanup()
{
    enable_ = 0;
}

void twn::TownCharacterDrawBase::setRotation(dss::Vector3<short>& rot)
{
}

void twn::TownCharacterDrawBase::setRotation(unsigned short rot)
{
}

void twn::TownCharacterDrawBase::setShadow(int flag)
{
}

void twn::TownCharacterDrawBase::setNearCharacter(int flag)
{
}

void twn::TownCharacterDrawBase::setDisplay(int flag)
{
    display_ = flag;
}

int twn::TownCharacterDrawBase::isDisplay()
{
    return display_;
}

void twn::TownCharacterDrawBase::setSleepCharacter(int flag)
{
}

void twn::TownCharacterDrawBase::setWriggleCharacter(int flag)
{
}

void twn::TownCharacterDrawBase::setAlpha(unsigned char alpha)
{
}

unsigned char twn::TownCharacterDrawBase::getAlpha()
{
    return 0;
}

void twn::TownCharacterDrawBase::setHueChange(unsigned char type, unsigned short frame)
{
}

bool twn::TownCharacterDrawBase::isHueChange()
{
    return false;
}

void twn::TownCharacterDrawBase::allHueChange(unsigned char type)
{
}

void twn::TownCharacterDrawBase::setShadowOnly(int flag)
{
}

void twn::TownCharacterDrawBase::setScale(dss::Fix32 scale)
{
}

void twn::TownCharacterDrawBase::setColor(unsigned char r, unsigned char g, unsigned char b)
{
}

void twn::TownCharacterDrawBase::setMotion(int motion, int flag)
{
}

bool twn::TownCharacterDrawBase::isMotion()
{
    return false;
}

void twn::TownCharacterDrawBase::setCurrentFrame(int frame)
{
}

int twn::TownCharacterDrawBase::getCurrentFrame()
{
    return 0;
}

int twn::TownCharacterDrawBase::getMaxFrame()
{
    return 0;
}

void twn::TownCharacterDrawBase::setBoxTestOff(bool flag)
{
}

void twn::TownCharacterDrawBase::setPhantomEnable(bool flag)
{
}

dss::Fix32Vector3 twn::TownCharacterDrawBase::getNullPosition(int index, int no)
{
    return dss::Fix32Vector3();
}

void twn::TownCharacterDrawBase::start2DDraw(int no)
{
}

void twn::TownCharacterDrawBase::setSleepCloseup(int flag)
{
}

void twn::TownCharacterDrawBase::setPosition(int a, int b, dss::Fix32Vector3& pos, dss::Fix32Vector3& rot)
{
}
