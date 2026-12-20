#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/part/TownPart.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/Status.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/window/MessageControl.hpp"

extern "C" {
    void startProtectFailedFade(Global* global);         // town start (map 0x579), see TownPart.cpp
}

#pragma thumb on

inline void cmn::GameManager::setPlayerManager(PlayerManager* playerManager)
{
    playerManager_ = playerManager;
}

inline dq6::level::FloorParam* dq6::level::FloorParam::getRecord(int index)
{
    return (FloorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

twn::TownSystem::TownSystem()
{
}

twn::TownSystem& twn::TownSystem::getSingleton()
{
    static TownSystem townSystem;
    return townSystem;
}

void twn::TownSystem::initialize()
{
    dss::Fix32 scl;
    scl.value = 0x122b;
    DSSAObject::setDefaultScale2(scl);
    scl.value = 0x87;
    DSSAObject::setDefaultScale(scl);
    DSSAObject::setPriority(8);
    cmn::GameManager::getSingleton().initialize();
    cmn::GameManager::getSingleton().setPlayerManager(&TownPlayerManager::getSingleton());
    BillboardCharacter::allAnimLock = false;
    dq6::level::levelData.setupTown();
    BillboardCharacter::loadShadowTexture();
    cmn::g_cmnSoundManager.initialize();
    g_Global.nextFieldType_ = status::g_StageInfo.getStageType(g_Global.nextMapNameId, g_Global.ceremonyMapName_);
    g_Global.initFieldType();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.clear();
    if (g_Global.nextMapNameId != 0x57a) {
        g_TownPart.swapMode_ = 0;
        manager.enRegister(townSystemRender_, 2, 7, true);
    } else {
        g_TownPart.swapMode_ = 1;
    }
    manager.enRegister(townSystemScreenEffect_, 3, 1, true);
    manager.enRegister(townSystemCommand_, 1, 3, true);
    manager.enRegister(townSystemMenu_, 6, 6, true);
    manager.enRegister(townSystemMessage_, 4, 4, true);
    manager.enRegister(townSystemMenu_, 5, 5, true);
    manager.enRegister(townSystemDrawTownMap_, 20, 20, true);
    manager.enRegister(townSystemDrawShopList_, 7, 16, true);
    manager.enRegister(townSystemCamera_, 18, 2, true);
    manager.enRegister(townSystemFurniture_, 9, 14, true);
    manager.enRegister(townSystemRiseup_, 11, 12, true);
    manager.enRegister(townSystemPlayer_, 13, 8, true);
    manager.enRegister(townSystemStage_, 8, 11, true);
    manager.enRegister(townSystemStageEffect_, 15, 13, true);
    manager.enRegister(townSystemCharacter_, 12, 9, true);
    manager.enRegister(townSystemScript_, 17, 17, true);
    manager.enRegister(townSystemEncount_, 14, 18, true);
    manager.enRegister(townSystemParticle_, 16, 15, true);
    manager.enRegister(townSystemGlobalMap_, 19, 19, true);
    manager.enRegister(townSystemVehicle_, 10, 10, true);
    manager.enRegister(townSystemShopDraw_, 21, 21, true);
    manager.initialize();
    manager.setDrawExclusion(20, false);
    manager.setDrawExclusion(16, false);
    manager.setDrawExclusion(19, false);
    cmn::g_talkSound.setup();
    SoundManager::townPlay(getFloorBgmIndex());
    g_StageTemporary.battleReturnFlag_ = 0;
    cmn::CommonEffectLocation::getSingleton().initialize();
    BillboardCharacter::camera_ = (dss::DualCameraBase*)TownCamera::getSingleton();
    TownStageEffectManager::getSingleton()->mirror_.setupMirrorParty();
    window::gMessageControl.initialize();
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setExitNo(util::StageLink::getTownExitIndex());
    talk.setFloorDataIndex();
    DSSAObject::setHueChange(0);
    g_StageTemporary.sepiaFlag_ = 0;
    startProtectFailedFade(&g_Global);
}

void twn::TownSystem::terminate()
{
    dss::Fix32 scl;
    scl.value = 0x1000;
    DSSAObject::setDefaultScale2(scl);
    cmn::CommonEffectLocation::getSingleton().terminate();
    if (g_Global.isNextPart(7)) {
        status::g_StageInfo.initDoorOpenFlag();
    }
    if (!g_Global.isNextPart(6)) {
        if (!g_Global.isNextPart(8) && !g_Global.isNextPart(9)) {
            g_GlobalFlag.clear();
        }
        if (g_Global.isAreaChange()) {
            g_Vehicle.initTownVehicleData();
            if (!g_Global.isNextPart(8) && !g_Global.isNextPart(9)) {
                g_LocalFlag.clear();
            }
            status::g_StageInfo.initDoorOpenFlag();
            status::g_StageAttribute.setShopListDisable(0);
            TownCamera::getSingleton()->resetAngle();
            if (g_Global.isNextPart(7) == true) {
                status::g_StageInfo.unknown1E0_[1] = -1;
                status::g_StageInfo.unknown1E0_[2] = -1;
            } else {
                status::g_StageInfo.unknown1E0_[1] = util::StageLink::getTownExitIndex();
                status::g_StageInfo.unknown1E0_[2] = g_Global.nextMapNameId;
            }
            status::g_MenuStatusWork.setAllBits();
        }
        status::g_StageInfo.initFurnBreakFlag();
        status::StageAttribute::toramana_ = 0;
        status::PartyStatusUtility::execFloorChange();
    } else {
        g_StageTemporary.battleReturnFlag_ = 1;
        cmn::PartyTalk::getSingleton().battleReturn_ = 1;
    }
    loadWindowOverlay(1, 0);
    if (g_StageTemporary.getRuraTownID() != 0) {
        g_Vehicle.setRuraLocation(dq6::level::g_LevelDataUtility.getRuraIndex(g_StageTemporary.getRuraTownID()));
        g_StageTemporary.setRuraTownID(0);
    }
    args::GameSystemManager::getSingleton().terminate();
    BillboardCharacter::releaseShadowTexture();
    status::Status::setFlagShopExec();
    dq6::level::levelData.cleanupTown();
    g_Global.shiftPartyMessage_ = 0;
    cmn::GameManager::getSingleton().terminate();
    cmn::PartyTalk::getSingleton().resetPreMessage();
}

void twn::TownSystem::execute()
{
    args::GameSystemManager::getSingleton().execute();
    cmn::GameManager::getSingleton().execute();
}

void twn::TownSystem::draw()
{
    args::GameSystemManager::getSingleton().draw();
}

void twn::TownSystem::debug()
{
}

int twn::TownSystem::getFloorBgmIndex()
{
    return dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(g_Global.nextMapNameId))->bgm;
}
