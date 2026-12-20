#include "ov001/town/TownSystem.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/window/ScreenEffectManager.hpp"

#pragma thumb on

twn::TownSystemScreenEffect::TownSystemScreenEffect()
{
}

twn::TownSystemScreenEffect::~TownSystemScreenEffect()
{
}

void twn::TownSystemScreenEffect::initialize()
{
    window::gScreenEffect.initialize();
}

void twn::TownSystemScreenEffect::terminate()
{
    window::gScreenEffect.terminate();
}

void twn::TownSystemScreenEffect::execute()
{
    if (window::gScreenEffect.isActiveSetup()) {
        setScreenEffectDrawExclusion(true);
    }
    window::gScreenEffect.execute();
}

void twn::TownSystemScreenEffect::draw()
{
    window::gScreenEffect.draw();
}

void twn::TownSystemScreenEffect::setScreenEffectDrawExclusion(bool flag)
{
    bool exclusion = !flag;
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setDrawExclusion(TownSystem::RenderPriority, exclusion);
    manager.setDrawExclusion(TownSystem::ScreenEffectPriority, exclusion);
    manager.setDrawExclusion(TownSystem::MessagePriority, exclusion);
    manager.setDrawExclusion(TownSystem::MaterielMenuPriority, exclusion);
    manager.setDrawExclusion(TownSystem::MenuPriority, exclusion);
    manager.setDrawExclusion(TownSystem::DrawTownShopListPriority, exclusion);
    manager.setDrawExclusion(TownSystem::StagePriority, exclusion);
    manager.setDrawExclusion(TownSystem::StageEffectPriority, exclusion);
    manager.setDrawExclusion(TownSystem::CharacterPriority, exclusion);
    manager.setDrawExclusion(TownSystem::RiseupPriority, exclusion);
    manager.setDrawExclusion(TownSystem::PlayerPriority, exclusion);
    manager.setDrawExclusion(TownSystem::EncountPriority, exclusion);
    manager.setDrawExclusion(TownSystem::SugorokuPriority, exclusion);
    manager.setDrawExclusion(TownSystem::CameraPriority, exclusion);
}
