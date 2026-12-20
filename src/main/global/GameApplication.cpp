#pragma ipa file
#pragma dont_reuse_strings off
#pragma thumb on
#include "main/object/DisplayCharacter.hpp"
#include "main/global/GameApplication.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/global/StageLink.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/btl/Encount.hpp"
#include "main/btl/BattleMapList.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/ArrayWarning.hpp"
#include "main/dss/BgText.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/Fog.hpp"
#include "main/dss/RegionInitializer.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/SystemText.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/menu/MenuSystem.hpp"
#include "main/part/BattlePart.hpp"
#include "main/part/BookPart.hpp"
#include "main/part/CardCheckPart.hpp"
#include "main/part/CasinoPart.hpp"
#include "main/part/CeremonyPart.hpp"
#include "main/part/CurlingPart.hpp"
#include "main/part/FieldPart.hpp"
#include "main/part/GameEndPart.hpp"
#include "main/part/GameStartPart.hpp"
#include "main/part/MPExchangePart.hpp"
#include "main/part/TownPart.hpp"
#include "main/part/BattleMenuPart.hpp"
#include "main/part/MenuPart.hpp"
#include "main/part/TitlePart.hpp"
#include "main/part/TownSubPart.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/Status.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"
#include "nitro/g2.hpp"
#include "nitro/gx.h"
#include "ov005/mp/WH.hpp"

extern "C" {
    void func_0200e100(u32 rgb, u32 alpha, u32 depth, u32 polygonId, BOOL fog);   // G3X_SetClearColor
    void func_02016434(int flag);
}

extern int g_unusedInitValue;
extern int g_trialMode;

inline void setPackPath(const char* path)
{
    dss::strcpy_s(DisplayCharacter::defaultName_, 0x80, path);
}
extern GameApplication g_GameApplication;

unsigned char g_SoundVolumeTable[76] = {
    0x00, 0x00, 0x55, 0x78, 0x69, 0x55, 0x6e, 0x64, 0x69, 0x64, 0x73, 0x69, 0x73, 0x69, 0x69, 0x6c,
    0x6e, 0x6e, 0x6e, 0x69, 0x71, 0x71, 0x67, 0x6e, 0x78, 0x69, 0x6e, 0x73, 0x6e, 0x7d, 0x7f, 0x6e,
    0x00, 0x00, 0x00, 0x4b, 0x6e, 0x6e, 0x5a, 0x5f, 0x64, 0x64, 0x78, 0x4b, 0x5a, 0x55, 0x78, 0x00,
    0x6e, 0x73, 0x5f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x7f,
    0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f,
};

void GameApplication::vf00()
{
    initHeap(&g_MainHeap, 0x20000, 0x8000, 0x280000, 0);
    dss::g_File.init(0);
    vf04();
    bgChar_.setup("data/G2D/SYSTEM/bg.bgc", 0, 0);
    bgChar2_.setup("data/G2D/SYSTEM/bg.bgc", 0, 0);
    bgPltt_.setup("data/G2D/SYSTEM/bg.bgp", 0, 0);
    objChar_.setup("data/G2D/SYSTEM/obj.bgc", 0, 0);
    objPltt_.setup("data/G2D/SYSTEM/obj.bgp", 0, 0);
    g_SystemText.initialize(bgChar_.getAddr(), bgChar2_.getAddr(), bgPltt_.getAddr(), objChar_.getAddr(), objPltt_.getAddr());
    font12Half_.setup("data/G2D/FONT/han12.nftr", 0, 0);
    font10_.setup("data/G2D/FONT/zen10.nftr", 0, 0);
    font10Half_.setup("data/G2D/FONT/han10.nftr", 0, 0);
    initBgText();
    loadBgFont12(0, font12Half_.getAddr());
    loadBgFont10(font10_.getAddr(), font10Half_.getAddr());
    table81_.setup("data/G2D/SYSTEM/81_9F.bin", 0, 0);
    tableE0_.setup("data/G2D/SYSTEM/E0_EF.bin", 0, 0);
    initSjisTables((unsigned short*)table81_.getAddr(), table81_.getSize(), (unsigned short*)tableE0_.getAddr(), tableE0_.getSize());
    g_DebugConsole.reset();
    setMsgFolders("MESS6", "MENULIST6");
    int allLang = getGameRegion() != 1;
    loadMenuSystem();
    TextAPI::load(allLang);
    g_text_env.m_text_hook = &gTextHook;
    g_text_extractor.setHook(&gUserExtractWordHook);
    int region = getGameRegion();
    OSOwnerInfo info;
    func_02092064(&info);
    if (region == 1) {
        status::g_Game.setLanguage(Japanese);
        TextAPI::setLanguage(Japanese);
    }
    if (region == 2) {
        switch (info.language) {
        case 1:
            status::g_Game.setLanguage(English);
            TextAPI::setLanguage(English);
            break;
        case 2:
            status::g_Game.setLanguage(French);
            TextAPI::setLanguage(French);
            break;
        case 5:
            status::g_Game.setLanguage(Spanish);
            TextAPI::setLanguage(Spanish);
            break;
        default:
            status::g_Game.setLanguage(English);
            TextAPI::setLanguage(English);
            break;
        }
    }
    if (region == 3) {
        switch (info.language) {
        case 1:
            status::g_Game.setLanguage(English);
            TextAPI::setLanguage(English);
            break;
        case 2:
            status::g_Game.setLanguage(French);
            TextAPI::setLanguage(French);
            break;
        case 3:
            status::g_Game.setLanguage(German);
            TextAPI::setLanguage(German);
            break;
        case 4:
            status::g_Game.setLanguage(Italian);
            TextAPI::setLanguage(Italian);
            break;
        case 5:
            status::g_Game.setLanguage(Spanish);
            TextAPI::setLanguage(Spanish);
            break;
        default:
            status::g_Game.setLanguage(English);
            TextAPI::setLanguage(English);
            break;
        }
    }
    setUnusedB4(0, 0);
    setUnusedBC(0);
    SoundManager::initialize((void*)"data/sound/sound_data.sdat", allocAppHeap(&g_MainHeap, 0xb0400, 0x20), 0xb0400, 0, 0x5a, 0x5b, g_SoundVolumeTable);
    vf0c();
    vf08();
    initGameManagers();
    setArrayErrorEnabled(2);
}

void GameApplication::vf04()
{
    GX_SetGraphicsMode((GXDisplayMode)1, (GXBGMode)0, (GX2D3D)1);
    GX_SetBankForTex((GXVRam)3);
    GX_SetBankForTexPltt((GXVRam)0x40);
    GX_SetBankForBg((GXVRam)0x10);
    GX_SetBankForObj((GXVRam)0x20);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG1Control(0, 0, 0xe, 0, 0);
    G2_SetBG2ControlText(0, 0, 0xf, 0);
    G2_SetBG3ControlText(0, 0, 7, 0);
    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBg((GXVRam)0x80);
    GX_SetBankForSubObj((GXVRam)0x100);
    G2S_SetBG0Control(0, 0, 7, 0, 0);
    G2S_SetBG1Control(0, 0, 7, 0, 0);
    G2S_SetBG2ControlText(0, 0, 7, 0);
    G2S_SetBG3ControlText(0, 0, 7, 0);
    *(vu16*)0x04000060 = (u16)((*(vu16*)0x04000060 & ~0x3000) | 8);
    func_0200e100(0, 31, 0x7fff, 63, 1);
    initFog();
    g_VramTransferManager.initTransferQueue();
    GX_DispOn();
    GXS_DispOn();
    GX_SetDispSelect(0);
    setMainBrightness(-16);
    setSubBrightness(-16);
    func_02016434(1);
}

void GameApplication::vf08()
{
}

void GameApplication::vf0c()
{
    g_GamePartSetupState = 0;
    gGlobalSystem.registerTask(TITLE_PART, &g_TitlePart);
    gGlobalSystem.registerTask(9, &g_BookPart);
    gGlobalSystem.registerTask(8, &g_CasinoPart);
    gGlobalSystem.registerTask(MENU_PART, &g_MenuPart);
    gGlobalSystem.registerTask(CEREMONY_PART, &g_CeremonyPart);
    gGlobalSystem.registerTask(11, &g_CurlingPart);
    gGlobalSystem.registerTask(4, &g_GameStartPart);
    gGlobalSystem.registerTask(5, &g_TownPart);
    gGlobalSystem.registerTask(6, &g_BattlePart);
    gGlobalSystem.registerTask(7, &g_FieldPart);
    gGlobalSystem.registerTask(BATTLE_MENU_PART, &g_BattleMenuPart);
    gGlobalSystem.registerTask(CARDCHECK_PART, &g_CardCheckPart);
    gGlobalSystem.registerTask(GAME_END_PART, &g_GameEndPart);
    gGlobalSystem.registerTask(12, &g_TownSubPart);
    gGlobalSystem.registerTask(MPEXCHANGE_PART, &g_MPExchangePart);
    g_trialMode = 0;
    GlobalSystem::setTaskChangeHook(resetGame);
    GlobalSystem::setFrameHook(countPlayTime);
    GlobalSystem::setTaskEndHook(clearPartChangeFlag);
    setFrameCallback(updateSound);
    gGlobalSystem.taskSetupPending_ = 0;
}

void GameApplication::initGameManagers()
{
    setSepiaColor(-34.391f, 22.7f);
    g_unusedInitValue = 15;
    setPackPath("data/chr/h222.pack");
    g_BattleMapList.setup("data/btlmap/_list.txt");
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    dq6::level::levelData.setup();
    status::PlayerDataAll::initialize(true);
    const char* name = "BAG";
    switch (status::g_Game.language_) {
    case Japanese:
        name = "\xe3\x81\xb5\xe3\x81\x8f\xe3\x82\x8d";
        break;
    case English:
        name = "Bag";
        break;
    case French:
        name = "Sac";
        break;
    case German:
        name = "Beutel";
        break;
    case Italian:
        name = "Borsa";
        break;
    case Spanish:
        name = "Bolsa";
        break;
    }
    status::g_Party.haveItemSack_.setNameString(name);
    g_Global.initialize();
    status::Status::initializeCharacter();
    util::StageLink::initialize();
    btl::Encount::getSingleton()->setEnable(1);
}

void GameApplication::vf14()
{
}

void GameApplication::resetGame()
{
    g_Global.initialize();
    status::Status::initializeCharacter();
}

void GameApplication::countPlayTime()
{
    status::g_Game.addPlayTime(1);
}

void GameApplication::clearPartChangeFlag()
{
    g_Global.shiftPartyMessage_ = 0;
}

void GameApplication::setUnusedB4(int a, int b)
{
    unused_b4 = a;
    unused_b8 = b;
}

void GameApplication::setUnusedBC(int a)
{
    unused_bc = a;
}

void GameApplication::updateSound()
{
    SoundManager::update();
    status::g_PartyChanged = 0;
}

int GameApplication::vf10()
{
    return CARDCHECK_PART;
}

GameApplication::~GameApplication()
{
}

void DssApplication::vf14()
{
}

int DssApplication::vf10()
{
    return 0;
}

void DssApplication::vf0c()
{
}

void DssApplication::vf08()
{
}

void DssApplication::vf04()
{
}

void DssApplication::vf00()
{
}

GameApplication g_GameApplication;
BattleMapList g_BattleMapList;
