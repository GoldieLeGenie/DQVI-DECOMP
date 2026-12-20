#pragma thumb on
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/btl/BattleScriptManager.hpp"
#include "main/btl/Encount.hpp"
#include "main/ceremony/CeremonySetting.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/Status.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/window/ScreenEffectManager.hpp"

extern "C" {
    void stopAllSeNow();                       // SoundManager: stop all the se now
    // DQ VI: DS Protect (ov047) checks; each runs the callback through the given runner and returns ~callback on detection
    unsigned int func_ov047_0218cd60(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218cd9c(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218cdd8(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218ce50(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    void startProtectFailedFade(Global* global);
}

struct ExchangeFlags {
    int unused_00;                                 // 0x00
    int unused_04;                                 // 0x04
    int unused_08;                                 // 0x08
};

static unsigned int runCallback(void (*callback)());
static void onProtectFailed();
static void startTownPart();
static void startTownSubPart();

static unsigned int runCallback(void (*callback)())
{
    if (callback) {
        callback();
    }
    return ~(unsigned int)callback;
}

static int s_fieldMapNameId = 9999;

Global g_Global;

Global::Global()
{
    setMapNameId(0x579);
    shiftPartyMessage_ = 0;
    nextFieldType_ = 0;
}

Global::~Global()
{
}

void Global::initialize()
{
    stopAllSeNow();
    SoundManager::stopBgm(0);
    setMapNameId(0x579);
    status::Status::initialize();
    btl::Encount::getSingleton()->initialize();
    cmn::g_CommonCounterInfo.initialize();
    cmn::PartyTalk::getSingleton().initialize();
    cmn::g_cmnPartyInfo.initialize();
    g_CeremonySetting.initialize();
    btl::gBattleScriptManager.clear();
}

void Global::loadGame()
{
    g_GlobalChangePart.setNextPart(4);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
}

void Global::startFirstTown()
{
    setMapNameId(0x579);
    g_GlobalChangePart.setNextPart(5);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
}

void Global::startDebugTown()
{
    dss::Fix32Vector3 position(0, 0, 0);
    setMapNameId(0x6a5);
    g_GlobalChangePart.setNextPart(5);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    cmn::g_cmnPartyInfo.position_ = position;
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
}

void Global::startTown(int mapNameId)
{
    setMapNameId(mapNameId);
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
    if (!g_AreaFlag.check(1) && prevMapNameId == 9 && nextMapNameId == 0x132) {
        int id = (int)&OVERLAY_47_ID;
        loadOverlay(id);
        void (*callback)() = 0;
        unsigned int result = func_ov047_0218cd60(runCallback, callback, 0);
        bool detected = false;
        if (~(unsigned int)callback == result) {
            detected = true;
        }
        if (detected) {
            onProtectFailed();
        }
        func_ov047_0218cdd8(runCallback, onProtectFailed, 0);
        func_ov047_0218ce50(runCallback, onProtectFailed, 0);
        unloadOverlay(id);
    }
    if (areaNo_ == 0x20) {
        int id = (int)&OVERLAY_47_ID;
        loadOverlay(id);
        bool ran = func_ov047_0218cd9c(runCallback, startTownPart, 0) == ~(unsigned int)startTownPart;
        if (!ran) {
            startTownSubPart();
        }
        unsigned int failed = ~(unsigned int)startTownSubPart;
        bool detected = func_ov047_0218cdd8(runCallback, startTownSubPart, 0) == failed;
        if (detected) {
            startTownSubPart();
        }
        detected = func_ov047_0218ce50(runCallback, startTownSubPart, 0) == failed;
        if (detected) {
            startTownSubPart();
        }
        unloadOverlay(id);
    } else {
        g_GlobalChangePart.setNextPart(5);
    }
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
}

void Global::startCasino()
{
    setMapNameId(0);
    g_GlobalChangePart.setNextPart(8);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
}

void Global::startBook()
{
    setMapNameId(0);
    g_GlobalChangePart.setNextPart(9);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
}

void Global::startSurechigai()
{
    setMapNameId(0);
    g_GlobalChangePart.setNextPart(MPEXCHANGE_PART);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
}

void Global::setMinigame(int type)
{
    minigameType_ = type;
}

int Global::getMinigame()
{
    return minigameType_;
}

void Global::setCeremonyType(int type)
{
    ceremonyType_ = type;
}

int Global::getCeremonyType()
{
    return ceremonyType_;
}

void Global::setGameStatus(int status)
{
    minigameStatus_ = status;
}

int Global::getGameStatus()
{
    return minigameStatus_;
}

void Global::setMapNameId(int id)
{
    prevMapNameId = nextMapNameId;
    nextMapNameId = id;
    updateArea();
    ceremonyMapName_ = dq6::level::g_LevelDataUtility.getMapNameById(id);
}

void Global::getMapNameById(char* buff, int id)
{
    ceremonyMapName_ = dq6::level::g_LevelDataUtility.getMapNameById(id);
    dss::strcpy_s(buff, 32, ceremonyMapName_);
}

bool Global::isAreaChange()
{
    if (prevAreaNo_ == areaNo_) {
        return false;
    }
    return true;
}

void Global::initFieldType()
{
    fieldType_ = nextFieldType_;
}

int Global::getFieldType()
{
    return fieldType_;
}

int Global::getFieldMapId()
{
    return getFieldMapId((dq6::FIELD_TYPE)getFieldType());
}

int Global::getFieldMapId(dq6::FIELD_TYPE type)
{
    switch (type) {
    case 0:
        return 0x709;
    case 1:
        return 0x70a;
    case 2:
        return 0x70b;
    case 3:
        return 0x70c;
    }
    return 0;
}

void Global::startField()
{
    startField(s_fieldMapNameId);
}

void Global::startField(int mapId)
{
    setMapNameId(mapId);
    g_GlobalChangePart.setNextPart(7);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
}

void Global::startBattle()
{
    SoundManager::battlePlay(btl::Encount::getSingleton()->encountData_.sound_);
    cmn::PlayerManager::setLock(true);
    currentGamePart_ = gGlobalSystem.getCurrentPart();
    g_GlobalChangePart.setNextPart(6);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    shiftPartyMessage_ = 1;
    stopAllSeNow();
    window::gScreenEffect.effectStart((window::ScreenEffectManager::PLAY_BACK_EFFECT)3);
    fadeOutBlack(100, true);
}

void Global::acceptBattle()
{
    cmn::PlayerManager::setLock(true);
    SoundManager::battlePlay(0x1a);
    currentGamePart_ = gGlobalSystem.getCurrentPart();
    g_GlobalChangePart.setNextPart(6);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    shiftPartyMessage_ = 1;
    fadeOutBlack(15, true);
}

void Global::endBattle(bool demolition)
{
    cmn::PlayerManager::setLock(false);
    if (!demolition) {
        g_GlobalChangePart.setNextPart(currentGamePart_);
        g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    } else {
        status::g_BattleResult.playerDemolitionMessage_ = 0;
        g_GlobalFlag.clear();
        g_LocalFlag.clear();
        status::g_StageInfo.returnChurch();
        status::g_StageInfo.initDoorOpenFlag();
        g_StageTemporary.playerFlagClear();
        status::g_Party.setGold(status::g_Party.gold_ / 2);
        status::g_Party.battleExp_ = 0;
        status::g_Party.battleGold_ = 0;
        cmn::g_cmnPartyInfo.isOnIce_ = 0;
        cmn::g_cmnPartyInfo.isClimbing_ = 0;
    }
    fadeOutBlack(30, true);
}

void Global::startTitle()
{
    setMapNameId(0x57e);
    status::g_Story.chapter_ = 7;
    g_GlobalChangePart.setNextPart(CEREMONY_PART);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    Sound::seStopAll(10);
    shiftPartyMessage_ = 1;
    setCeremonyType(1);
}

void Global::startStaffroll()
{
    setMapNameId(0);
    status::g_Story.chapter_ = 6;
    g_GlobalChangePart.setNextPart(CEREMONY_PART);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    Sound::seStopAll(10);
    shiftPartyMessage_ = 1;
    setCeremonyType(2);
}

void Global::startFin()
{
    setMapNameId(0);
    status::g_Story.chapter_ = 6;
    g_GlobalChangePart.setNextPart(CEREMONY_PART);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    Sound::seStopAll(10);
    shiftPartyMessage_ = 1;
    setCeremonyType(3);
}

void Global::startCurling()
{
    g_GlobalChangePart.setNextPart(11);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
    shiftPartyMessage_ = 1;
}

void Global::startLogo()
{
    g_GlobalChangePart.setNextPart(MENU_PART);
    g_GlobalGamePartManager.addPart(&g_GlobalChangePart);
    fadeOutBlack(30, true);
}

bool Global::isNextPart(int part)
{
    if (part == gGlobalSystem.getNextPart()) {
        return true;
    }
    return false;
}

void Global::fadeOutBlack(int frame, bool flag)
{
    if (!fadeEffector.isFadeOutBlack() && !fadeEffector.isFadeOutWhite()) {
        if (fadeEffector.isFadeInBlack()) {
            g_GlobalGamePartManager.removePart(&fadeEffector);
        }
        fadeEffector.setFadeOutBlack(frame, flag);
        g_GlobalGamePartManager.addPart(&fadeEffector);
    }
}

void Global::fadeOutWhite(int frame, bool flag)
{
    if (!fadeEffector.isFadeOutWhite()) {
        fadeEffector.setFadeOutWhite(frame, flag);
        g_GlobalGamePartManager.addPart(&fadeEffector);
    }
}

void Global::fadeInBlack(int frame)
{
    fadeEffector.setFadeInBlack(frame);
    g_GlobalGamePartManager.addPart(&fadeEffector);
}

void Global::fadeIn(int frame)
{
    fadeEffector.setFadeIn(frame);
    g_GlobalGamePartManager.addPart(&fadeEffector);
}

void Global::updateArea()
{
    prevAreaNo_ = areaNo_;
    areaNo_ = dq6::level::g_LevelDataUtility.getAreaNoByMapId(nextMapNameId);
}

bool Global::isProtectOK2()
{
    int id = (int)&OVERLAY_47_ID;
    bool ok = true;
    loadOverlay(id);
    void (*callback)() = 0;
    unsigned int failed = ~(unsigned int)callback;
    bool detected = failed == func_ov047_0218cd60(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    detected = failed == func_ov047_0218cdd8(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    detected = failed == func_ov047_0218ce50(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    unloadOverlay(id);
    return ok;
}

bool Global::isProtectOK1()
{
    int id = (int)&OVERLAY_47_ID;
    bool ok = true;
    loadOverlay(id);
    void (*callback)() = 0;
    unsigned int failed = ~(unsigned int)callback;
    bool detected = failed == func_ov047_0218cd60(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    detected = failed == func_ov047_0218cdd8(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    detected = failed == func_ov047_0218ce50(runCallback, callback, 0);
    if (detected) {
        ok = false;
    }
    unloadOverlay(id);
    return ok;
}

// DQ VI: white flash of the first town (GlobalSpriteFade, as MPExchangePart::initialize)
extern "C" void startProtectFailedFade(Global* global)
{
    if (global->nextMapNameId == 0x579) {
        switch (g_GlobalSpriteFade.state_) {
        case FadeEffector::FADE_NONE:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
            break;
        case FadeEffector::FADE_IN_BLACK:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_WHITE;
            break;
        default:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
            break;
        }
        g_GlobalSpriteFade.count_ = 0;
        g_GlobalSpriteFade.frames_ = 1;
        g_GlobalSpriteFade.sprite_[0].enable_ = 1;
        g_GlobalSpriteFade.sprite_[1].enable_ = 1;
        if (g_GlobalSpriteFade.mainEnable_ == 0) {
            g_GlobalSpriteFade.sprite_[0].enable_ = 0;
        }
        if (g_GlobalSpriteFade.subEnable_ == 0) {
            g_GlobalSpriteFade.sprite_[1].enable_ = 0;
        }
        g_GlobalSpriteFade.mainEnable_ = 1;
        g_GlobalSpriteFade.subEnable_ = 1;
        g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
    }
}

static void onProtectFailed()
{
    g_Global.setMapNameId(0x579);
    g_AreaFlag.clear();
    g_LocalFlag.clear();
    g_GlobalFlag.clear();
}

static void startTownPart()
{
    g_GlobalChangePart.setNextPart(5);
}

static void startTownSubPart()
{
    g_GlobalChangePart.setNextPart(12);
}
