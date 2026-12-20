#pragma ipa file
#include "ov000/btl/BattleSystem.hpp"
#include "ov000/btl/BattleCamera.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleHoppingNumber.hpp"
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov000/btl/BattleRoot.hpp"
#include "ov000/btl/BattleStage.hpp"
#include "ov000/btl/BattleTransformManager.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/Encount.hpp"
#include "main/btl/MonsterData.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/object/DSSACharacter.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StoryStatus.hpp"

extern "C" {
    // DQ VI: DS Protect (ov047) checks; each runs the callback through the given runner and returns ~callback on detection
    unsigned int func_ov047_0218cd60(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218cdd8(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218ce50(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
}

int loadMonsterLinkList(short (*linkList)[2]);  // main 0x02020320: loads DATA/MONSTER/link_list.dat, returns its size

#pragma thumb on


static unsigned int runCallback(void (*callback)());
static void onProtectFailed();

// DQ VI: the monster tables are loaded in the battle overlay (main reads them through btl::getMonsterWidthInt)
short btl::MonsterLinkList[288][2];
unsigned char btl::MonsterAtTaiData[0x1220];

static unsigned int runCallback(void (*callback)())
{
    if (callback) {
        callback();
    }
    return ~(unsigned int)callback;
}

btl::BattleSystem::BattleSystem()
{
}

btl::BattleSystem::~BattleSystem()
{
}

btl::BattleSystem* btl::BattleSystem::getSingleton()
{
    static BattleSystem m_singleton;
    return &m_singleton;
}

void btl::BattleSystem::initialize()
{
    dss::Fix32 scale;
    scale.value = 0x316;
    DSSAObject::setDefaultScale(scale);
    DSSAObject::setPriority(1);
    DSSAObject::setPriority(0);
    loadMonsterAtTai(MonsterAtTaiData);
    loadMonsterLinkList(MonsterLinkList);
    GameMonsterData::setLinkList(MonsterLinkList);
    DSSACharacter::setupDSSAData("DATA/MONSTER/monster_common.pack");
    int id = (int)&OVERLAY_47_ID;
    loadOverlay(id);
    func_ov047_0218cd60(runCallback, onProtectFailed, 0);
    void (*callback)() = 0;
    unsigned int failed = ~(unsigned int)callback;
    bool detected = func_ov047_0218cdd8(runCallback, callback, 0) == failed;
    if (detected) {
        onProtectFailed();
    }
    detected = func_ov047_0218ce50(runCallback, 0, 0) == failed;
    if (detected) {
        onProtectFailed();
    }
    unloadOverlay(id);
    dq6::level::levelData.setupBattle();
    render_.setup();
    BattleStage::getSingleton()->initialize();
    BattleCamera::getSingleton()->initialize();
    BattleTransformManager::getSingleton()->initialize();
    BattleEffectManager::getSingleton()->initialize();
    BattleMonsterMask::getSingleton()->initialize();
    DSSAObjectWithCamera::camera_ = BattleCamera::getSingleton()->getCamera();
    BattleRoot::getSingleton()->initialize();
    status::HaveAction::setBattleMode();
    cmn::CommonEffectLocation::getSingleton().initialize();
    cmn::g_cmnSoundManager.initialize();
    BattleHoppingNumber::getSingleton()->initialize();
    void* script = ov021_entry();
    dss::g_File.loadToBuffer("DATA/SCRIPT/battle.bin", script, dss::File::Switching);
    ScriptSystem::getSingleton()->initializeBattle(status::g_Story.chapter_, script);
}

void btl::BattleSystem::terminate()
{
    ScriptSystem::getSingleton()->terminate();
    cmn::CommonEffectLocation::getSingleton().terminate();
    BattleHoppingNumber::getSingleton()->terminate();
    BattleRoot::getSingleton()->terminate();
    status::HaveAction::setTownMode();
    BattleMonsterDraw2::getSingleton().cleanup();
    BattleEffectManager::getSingleton()->terminate();
    BattleTransformManager::getSingleton()->terminate();
    BattleCamera::getSingleton()->terminate();
    BattleStage::getSingleton()->terminate();
    BattleMonsterMask::getSingleton()->terminate();
    render_.cleanup();
    dq6::level::levelData.cleanupBattle();
    DSSACharacter::cleanupDSSAData();
    g_Global.shiftPartyMessage_ = 0;
}

void btl::BattleSystem::execute()
{
    BattleHoppingNumber::getSingleton()->execute();
    cmn::CommonEffectLocation::getSingleton().execute();
    BattleRoot::getSingleton()->execute();
    BattleStage::getSingleton()->execute();
    BattleEffectManager::getSingleton()->execute();
    BattleTransformManager::getSingleton()->execute();
    ScriptSystem::getSingleton()->execute();
}

void btl::BattleSystem::draw()
{
    BattleCamera::getSingleton()->executeForMap();
    BattleCamera::getSingleton()->draw();
    DSSAObjectWithCamera::camera_ = BattleCamera::getSingleton()->getCamera();
    BattleEffectManager::getSingleton()->extraDraw();
    BattleMonsterMask::getSingleton()->draw();
    render_.drawAll();
    BattleTransformManager::getSingleton()->draw();
    BattleRoot::getSingleton()->draw();
    BattleMonsterDraw2::getSingleton().draw();
    BattleEffectManager::getSingleton()->draw();
    BattleMonsterMask::getSingleton()->setup();
}

static void onProtectFailed()
{
    if (btl::Encount::getSingleton()->tileId_ >= 0x14) {
        status::PartyStatusUtility::setApathy(1);
    }
}
