#include "ov001/town/TownStageEffectManager.hpp"

#pragma thumb on

twn::TownStageEffectManager::TownStageEffectManager()
{
}

twn::TownStageEffectManager::~TownStageEffectManager()
{
}

twn::TownStageEffectManager* twn::TownStageEffectManager::getSingleton()
{
    static TownStageEffectManager m_singleton;
    return &m_singleton;
}

void twn::TownStageEffectManager::initialize()
{
    loadStage();
    mirror_.setup();
    sprite_.setup();
}

void twn::TownStageEffectManager::terminate()
{
    tinct_.cleanup();
    spotlight_.cleanup();
    mirror_.cleanup();
    sprite_.cleanup();
}

void twn::TownStageEffectManager::execute()
{
    mirror_.execute();
    spotlight_.update();
}

void twn::TownStageEffectManager::draw()
{
    spotlight_.draw();
    sprite_.draw();
}

void twn::TownStageEffectManager::loadStage()
{
    tinct_.loadStage();
}

void twn::TownStageEffectManager::setRGBRate(dss::Fix32Vector3& rate, int realTime)
{
    tinct_.setRGBRate(rate, realTime);
}

void twn::TownStageEffectManager::setSpotlight(dss::Fix32Vector3* pos)
{
    spotlight_.setup();
    spotlight_.setBlindAlpha(0);
    spotlight_.setBlindColor(0, 0, 0);
    int add = 0;
    int size = 0x40;
    spotlight_.setEnable(true);
    for (int i = 0; i < MAX_TORCH; i++) {
        spotlight_.setLight(i, pos);
        spotlight_.light_[i].alpha_ = i * 4 + 1;
        size += add / 2;
        spotlight_.light_[i].size_ = size;
        add = 0x40 - size;
        spotlight_.light_[i].color_ = 0;
    }
}

void twn::TownStageEffectManager::clearSpotlight()
{
    for (int i = 0; i < MAX_TORCH; i++) {
        spotlight_.clearLight(i);
    }
    spotlight_.setEnable(false);
}

void twn::TownStageEffectManager::setLightSize(int min, int size)
{
    if (min < 0) {
        min = 0;
    }
    int add = size - min;
    int lightSize = min;
    for (int i = 0; i < MAX_TORCH; i++) {
        lightSize += add / 2;
        spotlight_.light_[i].size_ = lightSize;
        add = min - lightSize;
    }
}

void twn::TownStageEffectManager::setLightAlpha(unsigned char alpha)
{
    for (int i = 0; i < MAX_TORCH; i++) {
        spotlight_.light_[i].alpha_ = alpha;
    }
}

void twn::TownStageEffectManager::adjustLightAlpha(unsigned char alpha)
{
    spotlight_.light_[0].alpha_ = 1;
    spotlight_.light_[1].alpha_ = dss::clamp<int>(alpha * 80 / 100, 1, 31);
}
