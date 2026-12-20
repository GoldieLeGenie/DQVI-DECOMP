#pragma ipa file
#include "ov001/town/character/TownCharacterDraw.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/dss/DssUtils.hpp"
#include "nitro/os.hpp"

#pragma thumb on

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned char dq6::level::CharaData::getHeight()
{
    return height;
}

inline unsigned char dq6::level::CharaData::getWidth()
{
    return width;
}

inline void dq6::level::CharaData::setWidth(unsigned char w)
{
    width = w;
}

twn::TownCharacterDraw::TownCharacterDraw()
{
}

twn::TownCharacterDraw::~TownCharacterDraw()
{
}

void twn::TownCharacterDraw::setup(TOWN_CHARACTER& chara, int no)
{
    char path[0x80];
    TownCharacterDrawBase::setup();
    if (dq6::level::CharaData::getRecord(no)->getWidth() < 0x20) {
        dq6::level::CharaData::getRecord(no)->setWidth(0x20);
    }
    character_.setCharacterSize(dq6::level::CharaData::getRecord(no)->getWidth(), dq6::level::CharaData::getRecord(no)->getHeight());
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.pack", chara.charaIndex);
    character_.setup(path, dq6::level::CharaData::loadSwitch_);
    character_.setPosition(chara.position);
    character_.setRotate(chara.dir);
    BillboardCharacter::setCamera(camera_);
    character_.setCameraDirection();
}

void twn::TownCharacterDraw::cleanup()
{
    if (dataObject_.getAddr() != 0) {
        restorePose();
    }
    character_.cleanup();
    TownCharacterDrawBase::cleanup();
}

void twn::TownCharacterDraw::draw()
{
    character_.draw();
}

void twn::TownCharacterDraw::execute()
{
    character_.execute();
}

void twn::TownCharacterDraw::setDir(int dir)
{
    character_.setRotate(dir);
}

void twn::TownCharacterDraw::setPosition(dss::Fix32Vector3& pos)
{
    character_.setPosition(pos);
}

void twn::TownCharacterDraw::setShadow(int flag)
{
    character_.setShadowFlag(flag);
}

void twn::TownCharacterDraw::setAnimation(int flag)
{
    character_.setAnimFlag(flag);
}

void twn::TownCharacterDraw::setNearCharacter(int flag)
{
    character_.setNearFlag(flag);
}

void twn::TownCharacterDraw::setDisplay(int flag)
{
    TownCharacterDrawBase::setDisplay(flag);
    character_.setDisplayEnable(flag);
}

void twn::TownCharacterDraw::setSleepCharacter(int flag)
{
    character_.setSleepFlag(flag);
}

void twn::TownCharacterDraw::setWriggleCharacter(int flag)
{
    character_.setWriggleFlag(flag);
}

void twn::TownCharacterDraw::changePose(int pose, dss::Fix32Vector3& pos)
{
    char path[0x80];
    character_.freeTextureVram();
    if (dataObject_.getAddr() != 0) {
        dataObject_.cleanup();
    }
    display_ = 1;
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.pack", pose);
    OS_Wait();
    dataObject_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    character_.setTextureWithHead(dataObject_.getAddr());
}

void twn::TownCharacterDraw::restorePose()
{
    display_ = 1;
    character_.freeTextureVram();
    if (dataObject_.getAddr() != 0) {
        dataObject_.cleanup();
    }
    character_.resetTextureWithHead();
}

void twn::TownCharacterDraw::requestReload(int pose, dss::Fix32Vector3& pos)
{
    requestReload();
}

void twn::TownCharacterDraw::requestReload()
{
    character_.requestReload();
}

void twn::TownCharacterDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    dss::Fix32Vector3 rate;
    rate.set(r, g, b);
    character_.setPaletteRgbRate(&rate);
    if (r.value == 0x1000 && g.value == 0x1000 && b.value == 0x1000) {
        character_.setAnimPalletFlag(1);
    } else {
        character_.setAnimPalletFlag(0);
    }
}

void twn::TownCharacterDraw::setCurrentFrame(int frame)
{
    character_.anmIndex_ = frame;
    character_.startAnimation(frame);
}

int twn::TownCharacterDraw::getCurrentFrame()
{
    return character_.anmIndex_;
}

void twn::TownCharacterDraw::setPhantomEnable(bool flag)
{
    BillboardVertex vertex = *character_.getVertex();
    BillboardTexCoord texCoord = *character_.getTexCoord();
    if (flag == true) {
        vertex.v[3].vy = vertex.v[3].vy * 1 / 2;
        vertex.v[2].vy = vertex.v[2].vy * 1 / 2;
        texCoord.v[2].vy = texCoord.v[0].vy * 1 / 2;
        texCoord.v[3].vy = texCoord.v[1].vy * 1 / 2;
    }
    DisplayCharacter::setHeadEnable(flag);
    character_.setVertex(&vertex);
    character_.setTexCoord(&texCoord);
}

void twn::TownCharacterDraw::setSleepCloseup(int flag)
{
    character_.setHeadSleepOffset(flag);
}

void twn::TownCharacterDraw::setBoxTestOff(bool flag)
{
    character_.setBoxTestOff(flag);
}

void twn::TownCharacterDraw::setColor(unsigned char r, unsigned char g, unsigned char b)
{
    character_.setColor((unsigned short)(r | (g << 5) | (b << 10)));
}

void twn::TownCharacterDraw::setShadowOnly(int flag)
{
    character_.setShadowOnlyFlag(flag);
}

void twn::TownCharacterDraw::allHueChange(unsigned char type)
{
    character_.setPaletteTone(type);
}

void twn::TownCharacterDraw::setHueChange(unsigned char type, unsigned short frame)
{
    character_.setHueChange(type, frame);
}

bool twn::TownCharacterDraw::isHueChange()
{
    return character_.isHueChange();
}

unsigned char twn::TownCharacterDraw::getAlpha()
{
    return character_.alpha_;
}

void twn::TownCharacterDraw::setAlpha(unsigned char alpha)
{
    character_.setAlpha(alpha);
}

void twn::TownCharacterDraw::setRotation(unsigned short rot)
{
    character_.setRotate(rot);
}
