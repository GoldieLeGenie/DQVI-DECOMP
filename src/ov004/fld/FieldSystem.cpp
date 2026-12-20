#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/Status.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/window/MessageControl.hpp"
#include "main/window/ScreenEffectManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

inline void cmn::GameManager::setPlayerManager(PlayerManager* playerManager)
{
    playerManager_ = playerManager;
}

inline dq6::level::FloorParam* dq6::level::FloorParam::getRecord(int index)
{
    return (FloorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

fld::FieldSystem::FieldSystem()
{
}

fld::FieldSystem* fld::FieldSystem::getSingleton()
{
    static FieldSystem fieldSystem;
    return &fieldSystem;
}

void fld::FieldSystem::initialize()
{
    g_Global.initFieldType();
    g_Global.updateArea();
    cmn::GameManager::getSingleton().initialize();
    cmn::GameManager::getSingleton().setPlayerManager(&FieldPlayerManager::getSingleton());
    dq6::level::levelData.setupField();
    render_.setup();
    SpriteCharacter::loadShadowTexture();
    cmn::g_cmnSoundManager.initialize();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.clear();
    manager.enRegister(fieldSystemCommand_, 1, 1, true);
    manager.enRegister(fieldSystemScreenEffect_, 2, 2, true);
    manager.enRegister(fieldSystemMessage_, 3, 3, true);
    manager.enRegister(fieldSystemMenu_, 5, 5, true);
    manager.enRegister(fieldSystemMenu_, 4, 4, true);
    manager.enRegister(fieldSystemStage_, 6, 6, true);
    manager.enRegister(fieldSystemPlayer_, 8, 8, true);
    manager.enRegister(fieldSystemCharacter_, 9, 9, true);
    manager.enRegister(fieldSystemScript_, 11, 11, true);
    manager.enRegister(fieldSystemEncount_, 10, 10, true);
    manager.enRegister(fieldSystemWorldMap_, 12, 12, true);
    manager.enRegister(fieldSystemVehicle_, 7, 7, true);
    manager.enRegister(fieldSystemEffect_, 13, 13, true);
    manager.enRegister(fieldSystemShopDraw_, 14, 14, true);
    manager.initialize();
    manager.setExclusion(10, true);
    SoundManager::fieldPlay(getFloorBgmIndex());
    cmn::g_talkSound.setup();
    g_StageTemporary.battleReturnFlag_ = 0;
    exitSound_ = 0;
    cameraLock_ = 0;
    scriptLock_ = 0;
    window::gMessageControl.initialize();
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setExitNo(util::StageLink::getFieldSymbolIndex());
    talk.setFloorDataIndex();
}

void fld::FieldSystem::terminate()
{
    if (!g_Global.isNextPart(6)) {
        if (!g_Global.isNextPart(8) && !g_Global.isNextPart(9)) {
            g_GlobalFlag.clear();
            g_LocalFlag.clear();
        }
        g_StageTemporary.battleReturnFlag_ = 0;
        if (exitSound_ == 1) {
            SoundManager::playSe(0x131, 0);
        }
        if (g_Global.isNextPart(5) == true) {
            status::g_StageInfo.unknown1E0_[1] = util::StageLink::getTownExitIndex();
            status::g_StageInfo.unknown1E0_[2] = g_Global.nextMapNameId;
        }
        status::StageAttribute::toramana_ = 0;
        status::PartyStatusUtility::execFloorChange();
    } else {
        g_StageTemporary.battleReturnFlag_ = 1;
        cmn::PartyTalk::getSingleton().battleReturn_ = 1;
    }
    if (g_StageTemporary.getRuraTownID() != 0) {
        g_Vehicle.setRuraLocation(dq6::level::g_LevelDataUtility.getRuraIndex(g_StageTemporary.getRuraTownID()));
        g_StageTemporary.setRuraTownID(0);
    }
    cmn::GameManager::getSingleton().terminate();
    args::GameSystemManager::getSingleton().terminate();
    SpriteCharacter::releaseShadowTexture();
    render_.cleanup();
    status::Status::setFlagShopExec();
    dq6::level::levelData.cleanupField();
    g_Global.shiftPartyMessage_ = 0;
    cmn::PartyTalk::getSingleton().resetPreMessage();
}

void fld::FieldSystem::execute()
{
    fieldSystemVehicle_.execute();
    args::GameSystemManager::getSingleton().execute();
    if (cameraLock_ == 0) {
        setLookAtPos(FieldPlayerManager::getSingleton().getPosition());
    }
    cmn::GameManager::getSingleton().execute();
}

void fld::FieldSystem::draw()
{
    args::GameSystemManager::getSingleton().draw();
    if (!window::gScreenEffect.isActivate()) {
        render_.drawAll();
    }
}

void fld::FieldSystem::setLookAtPos(dss::Fix32Vector3 pos)
{
    FieldStage::getSingleton()->setUnderPosition(pos);
    pos.vx -= dss::Fix32(0x80L);
    pos.vy -= dss::Fix32(0x60L);
    FieldStage::getSingleton()->setPosition(pos);
}

int fld::FieldSystem::getFloorBgmIndex()
{
    int bgm;
    int ride = cmn::g_cmnPartyInfo.rideOnType_;
    if (ride == 2) {
        bgm = 0xe;
        if (g_Global.getFieldType() == 2) {
            bgm = 0xa;
        }
    } else if (ride == 4) {
        bgm = 0xd;
    } else {
        bgm = dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(g_Global.getFieldMapId()))->bgm;
    }
    return bgm;
}
