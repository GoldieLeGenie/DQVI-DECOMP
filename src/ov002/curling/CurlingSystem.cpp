#include "ov002/curling/CurlingSystem.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingMain.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/leveldata/CurlingLevelData.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

extern int gMapPointsShown;                       // map points enabled (MapPoint)
extern int gMapPointsKeepOutside;

namespace curling {

CurlingSystem* CurlingSystem::getSingleton()
{
    static CurlingSystem m_singleton;
    return &m_singleton;
}

void CurlingSystem::initialize()
{
    setDSSASetting();
    setupLevelData();
    gMapPointsShown = 1;
    gMapPointsKeepOutside = 0;
    cmn::CommonEffectLocation::getSingleton().initialize();
    CurlingStage::getSingleton()->initialize();
    CurlingCamera::getSingleton()->initialize();
    cmn::CommonParticleEmitter::getSingleton()->initialize();
    CurlingEffectManager::getSingleton()->initialize();
    CurlingMain::getSingleton()->initialize();
    SoundManager::stopBgm(0);
}

void CurlingSystem::terminate()
{
    CurlingMain::getSingleton()->terminate();
    CurlingEffectManager::getSingleton()->terminate();
    cmn::CommonParticleEmitter::getSingleton()->terminate();
    cmn::CommonEffectLocation::getSingleton().terminate();
    CurlingCamera::getSingleton()->terminate();
    CurlingStage::getSingleton()->terminate();
    gMapPointsShown = 0;
    gMapPointsKeepOutside = 0;
    status::g_MenuStatusWork.bookingFlag_ = 0x13;
    SoundManager::setTownPlayDisable();
}

void CurlingSystem::execute()
{
    g_TouchPanel.update();
    cmn::CommonEffectLocation::getSingleton().execute();
    CurlingMain::getSingleton()->execute();
    cmn::CommonParticleEmitter::getSingleton()->execute();
    CurlingEffectManager::getSingleton()->execute();
    CurlingStage::getSingleton()->execute();
    CurlingCamera::getSingleton()->execute();
}

void CurlingSystem::draw()
{
    CurlingCamera::getSingleton()->draw();
    CurlingStage::getSingleton()->draw();
    cmn::CommonParticleEmitter::getSingleton()->draw();
    CurlingMain::getSingleton()->draw();
}

void CurlingSystem::setupLevelData()
{
    dq6::level::CurlingCource::setup();
    dq6::level::CurlingMonster::setup();
    dq6::level::CurlingItem::setup();
    dq6::level::CurlingRockLocation::setup();
    dq6::level::CurlingPinMotion::setup();
}

void CurlingSystem::setDSSASetting()
{
    DSSAObject::setDefaultScale2(dss::Fix32(0x122b));
    DSSAObject::setDefaultScale(dss::Fix32(0x87));
    DSSAObject::setPriority(4);
}

}
