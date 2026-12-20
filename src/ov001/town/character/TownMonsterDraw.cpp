#pragma ipa file
#include "ov001/town/character/TownMonsterDraw.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/leveldata/CharaData.hpp"

#pragma thumb on

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

inline int DSSACharacter::getAnimation()
{
    return currentAnimationIndex_;
}

inline FileDataObject::FileDataObject()
{
}

inline FileDataObject::~FileDataObject()
{
}

twn::TownMonsterDraw::TownMonsterDraw()
{
}

twn::TownMonsterDraw::~TownMonsterDraw()
{
}

void twn::TownMonsterDraw::setup(TOWN_CHARACTER& chara, int no)
{
    char path[0x80];
    TownCharacterDrawBase::setup();
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.tex.lz", chara.charaIndex);
    textureData_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    TextureObject* texture = (TextureObject*)textureData_.getAddr();
    texture->loadToVram(1);
    dss::memcpy(&texture_, texture, 0x70);
    if (chara.charaIndex == 0x25a || chara.charaIndex == 0x210) {
        textureData_.cleanup();
    }
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.anm.lz", chara.charaIndex);
    animData_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    monster_.setup(&texture_, &animData_);
    monster_.setPosition(chara.position);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    monster_.pause(false);
    is2DDraw_ = false;
}

void twn::TownMonsterDraw::cleanup()
{
    monster_.cleanup();
    texture_.freeVram();
    animData_.cleanup();
    if (textureData_.getAddr()) {
        textureData_.cleanup();
    }
    TownCharacterDrawBase::cleanup();
}

void twn::TownMonsterDraw::execute()
{
}

void twn::TownMonsterDraw::draw()
{
    if (display_) {
        DSSAObject::calcType_ = false;
        int no = (getDisplayFrame() & 1) ? 0 : 1;
        TownCamera* camera = TownCamera::getSingleton();
        monster_.setCamera(no == 0 ? &camera->camera_.m_camera0 : &camera->camera_.m_camera1);
        monster_.draw();
        DSSAObject::calcType_ = true;
    }
}

#pragma thumb off
void DSSACharacter::setCamera(dss::Camera* camera)
{
    DSSAObjectWithCamera::camera_ = camera;
}
#pragma thumb on

void twn::TownMonsterDraw::setDir(int dir)
{
}

void twn::TownMonsterDraw::setPosition(dss::Fix32Vector3& pos)
{
    monster_.setPosition(pos);
}

void twn::TownMonsterDraw::setAnimation(int flag)
{
    if (flag == 2) {
        flag = 0;
    }
    monster_.pause(flag == 0);
}

void twn::TownMonsterDraw::setNearCharacter(int flag)
{
    if (flag == true) {
        monster_.setCameraType(DSSAObjectWithCamera::Near2);
    } else {
        monster_.setCameraType(DSSAObjectWithCamera::Standard);
        monster_.setScale(DSSAObject::getDefaultScale2());
    }
}

void twn::TownMonsterDraw::changePose(int pose, dss::Fix32Vector3& pos)
{
    char path[0x80];
    monster_.cleanup();
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.tex.lz", pose);
    textureData_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.anm.lz", pose);
    animData_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    display_ = true;
    monster_.setupFromData(&textureData_, &animData_);
    monster_.setPosition(pos);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    monster_.pause(false);
}

void twn::TownMonsterDraw::requestReload(int pose, dss::Fix32Vector3& pos)
{
    char path[0x80];
    int animation = monster_.getAnimation();
    monster_.cleanup();
    ((TextureObject*)textureData_.getAddr())->freeVram();
    textureData_.cleanup();
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.tex.lz", pose);
    textureData_.setup(path, dq6::level::CharaData::loadSwitch_, 0);
    ((TextureObject*)textureData_.getAddr())->loadToVram(1);
    monster_.setupFromData(&textureData_, &animData_);
    monster_.setPosition(pos);
    monster_.setCameraType(DSSAObjectWithCamera::Standard);
    monster_.pause(false);
    monster_.start(animation, true);
}

void twn::TownMonsterDraw::setScale(dss::Fix32 scale)
{
    monster_.setScale(scale);
}

void twn::TownMonsterDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    TextureObject* texture = monster_.texture_;
    dss::Fix32Vector3 rate(r, g, b);
    applyTexturePaletteRgbRate(texture, rate);
}

void twn::TownMonsterDraw::setMotion(int motion, int flag)
{
    if (monster_.isEnable(motion)) {
        monster_.start(motion, flag);
    }
}

bool twn::TownMonsterDraw::isMotion()
{
    if (!is2DDraw_) {
        return monster_.isEnd();
    }
    if (TownStageEffectManager::getSingleton()->sprite_.isEnd()) {
        is2DDraw_ = false;
    }
}

void twn::TownMonsterDraw::setCurrentFrame(int frame)
{
    monster_.setCurrentFrame(monster_.getAnimation(), frame);
}

int twn::TownMonsterDraw::getCurrentFrame()
{
    return monster_.getCurrentFrame();
}

int twn::TownMonsterDraw::getMaxFrame()
{
    return monster_.getMaxFrame();
}

dss::Fix32Vector3 twn::TownMonsterDraw::getNullPosition(int index, int no)
{
    dss::Fix32Vector3 null = monster_.getNullPosition(index, no);
    null.vy.value = -null.vy.value;
    dss::Fix32Vector3 root = monster_.getRootPosition();
    return null + root;
}

void twn::TownMonsterDraw::start2DDraw(int no)
{
    is2DDraw_ = true;
    TownStageEffectManager::getSingleton()->sprite_.load(&texture_, animData_, no);
}

void twn::TownMonsterDraw::setAlpha(unsigned char alpha)
{
    monster_.setAlpha(alpha);
}
