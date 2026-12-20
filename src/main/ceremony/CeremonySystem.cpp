#pragma ipa file
#include "main/ceremony/CeremonySystem.hpp"
#include "main/ceremony/CeremonySystems.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/EndrollSeparate.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/StoryStatus.hpp"
#include "ov004/ceremony/CeremonyStage.hpp"

THUMB ceremony::CeremonySystem::CeremonySystem()
{
}

THUMB ceremony::CeremonySystem::~CeremonySystem()
{
}

THUMB ceremony::CeremonySystem* ceremony::CeremonySystem::getSingleton()
{
    static CeremonySystem m_singleton;
    return &m_singleton;
}

THUMB void ceremony::CeremonySystem::initialize()
{
    dq6::level::EndrollSeparate::setup();
    cmn::CommonEffectLocation::getSingleton().initialize();
    CeremonyStage::getSingleton()->initialize();
    CeremonyCamera::getSingleton()->initialize();
    switch (g_Global.getCeremonyType()) {
    case 1:
    case 2:
        ScriptSystem::getSingleton()->initialize(status::g_Story.chapter_, g_Global.ceremonyMapName_);
        break;
    case 3: {
        int chapter = status::g_Story.chapter_;
        ScriptSystem::getSingleton()->initialize(chapter, dq6::level::g_LevelDataUtility.getMapNameById(0x5d8));
        break;
    }
    }
    switch (g_Global.getCeremonyType()) {
    case 1:
        system_ = CeremonyOpeningSystem::getSingleton();
        break;
    case 2:
        system_ = CeremonyEndingSystem::getSingleton();
        break;
    case 3:
        if (getGameRegion() == 1) {
            system_ = CeremonyEndingFin::getSingleton();
        } else {
            system_ = CeremonyEndingFinWestern::getSingleton();
        }
        break;
    }
    system_->initialize();
}

THUMB void ceremony::CeremonySystem::terminate()
{
    ScriptSystem::getSingleton()->terminate();
    cmn::CommonEffectLocation::getSingleton().terminate();
    CeremonyCamera::getSingleton()->terminate();
    CeremonyStage::getSingleton()->terminate();
    system_->terminate();
    dq6::level::EndrollSeparate::cleanup();
}

THUMB void ceremony::CeremonySystem::execute()
{
    cmn::CommonEffectLocation::getSingleton().execute();
    ScriptSystem::getSingleton()->execute();
    system_->execute();
}

THUMB void ceremony::CeremonySystem::draw()
{
    CeremonyCamera::getSingleton()->draw();
    CeremonyStage::getSingleton()->draw();
    system_->draw();
}
