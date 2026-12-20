#pragma ipa file
#include "ov001/town/character/TownModelDraw.hpp"
#include "ov001/leveldata/CharacterLight.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/data/FileLoader.hpp"
#include "main/leveldata/CharaData.hpp"
#include "nitro/os.hpp"

// explicit specialization: this order of the three 0L constants gives the ROM .data order
template <>
inline dss::Vector3<dss::Fix16>::Vector3() : vx(0L), vz(0L), vy(0L) {}

#pragma thumb on

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

inline dq6::level::CharacterLight* dq6::level::CharacterLight::getRecord(int index)
{
    return (CharacterLight*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

twn::TownModelDraw::TownModelDraw()
{
}

twn::TownModelDraw::~TownModelDraw()
{
}

void twn::TownModelDraw::setup(TOWN_CHARACTER& chara, int no)
{
    TownCharacterDrawBase::setup();
    readData(chara.charaIndex);
    dq6::level::CharacterLight::setup();
    for (unsigned int i = 0; i < dq6::level::CharacterLight::binary_.record_; i++) {
        if (chara.charaIndex == dq6::level::CharacterLight::getRecord(i)->charaIndex) {
            dq6::level::CharacterLight* light = dq6::level::CharacterLight::getRecord(i);
            dss::Vector3<dss::Fix16> vector;
            vector.vx.value = light->vx;
            vector.vy.value = light->vy;
            vector.vz.value = light->vz;
            model_.setLightColor(light->light, GX_RGB(light->r, light->g, light->b));
            model_.setLightVector(light->light, vector);
        }
    }
    dq6::level::CharacterLight::cleanup();
    model_.start(1);
    model_.setPosition(chara.position);
}

void twn::TownModelDraw::cleanup()
{
    model_.cleanup(1);
    TownCharacterDrawBase::cleanup();
}

void twn::TownModelDraw::readData(int index)
{
    char path[0x80];
    int count = 0;
    OS_Wait();
    dss::sprintf_s(path, 0x80, "data/chr/h%03d.nsbmd", index);
    model_.setup(path, 0, dq6::level::CharaData::loadSwitch_);
    int i = 0;
    int found;
    do {
        found = false;
        dss::sprintf_s(path, 0x80, "data/chr/h%03d_%02d.nsbma", index, i);
        if (dss::g_File.isExist(path, dq6::level::CharaData::loadSwitch_)) {
            found = true;
            model_.loadAnimation(path, count, dq6::level::CharaData::loadSwitch_);
            count++;
        }
        dss::sprintf_s(path, 0x80, "data/chr/h%03d_%02d.nsbta", index, i);
        if (dss::g_File.isExist(path, dq6::level::CharaData::loadSwitch_)) {
            found = true;
            model_.loadAnimation(path, count, dq6::level::CharaData::loadSwitch_);
            count++;
        }
        dss::sprintf_s(path, 0x80, "data/chr/h%03d_%02d.nsbca", index, i);
        if (dss::g_File.isExist(path, dq6::level::CharaData::loadSwitch_)) {
            found = true;
            model_.loadAnimation(path, count, dq6::level::CharaData::loadSwitch_);
            count++;
        }
        i++;
    } while (found);
}

void twn::TownModelDraw::execute()
{
}

void twn::TownModelDraw::draw()
{
    if (display_) {
        model_.draw();
    }
}

void twn::TownModelDraw::setDir(int dir)
{
    dss::Vector3<short> rot;
    rot.set(0, dir, 0);
    setRotation(rot);
}

void twn::TownModelDraw::setPosition(dss::Fix32Vector3& pos)
{
    model_.setPosition(pos);
}

void twn::TownModelDraw::setRotation(dss::Vector3<short>& rot)
{
    model_.setRotationIdx(rot);
}

void twn::TownModelDraw::setAnimation(int flag)
{
    if (flag == 2) {
        flag = 0;
    }
    model_.pause(flag == 0);
}

void twn::TownModelDraw::changePose(int pose, dss::Fix32Vector3& pos)
{
    model_.cleanup(1);
    display_ = true;
    readData(pose);
    model_.start(1);
    model_.setPosition(pos);
}

void twn::TownModelDraw::requestReload(int pose, dss::Fix32Vector3& pos)
{
    int animation = model_.m_animation_index;
    changePose(pose, pos);
    model_.startAnimation(animation, 1);
}

void twn::TownModelDraw::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 scl(scale, scale, scale);
    model_.setScale(scl);
}

void twn::TownModelDraw::setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    setPaletteEffectTexture(model_.model_.texture_);
    dss::Fix32Vector3 rate(r, g, b);
    applyModelPaletteRgbRate(model_.model_.texture_, rate);
}

void twn::TownModelDraw::setMotion(int motion, int flag)
{
    setAnimation(1);
    model_.startAnimation(motion, flag);
}

bool twn::TownModelDraw::isMotion()
{
    return model_.m_play_flag == 0;
}
