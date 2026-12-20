#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

#include "main/script/ScriptCommandCommon.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/btl/BattleScriptManager.hpp"
#include "main/btl/Encount.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/leveldata/ArenaParam.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on
#pragma always_inline off


// dq6ds_arena_param.dat record
struct ArenaParamRecord {
    char priceAndFlags[8];                             // 0x00
    unsigned char monster[4];                   // 0x08 the opponent for each round
};

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline void ScriptCommandWeakVtable::initialize(char* scriptParam)
{
}

inline int ScriptCommandWeakVtable::isEnd()
{
    return 0;
}

inline void ScriptSystem::setEnableExecute(bool flag)
{
    executeEnable_ = flag;
}

inline int status::BattleResult::getBattleTurnCount()
{
    return battleTurnCount_;
}

inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79C);
}

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

inline int fld::FieldPlayerManager::getSearchObject()
{
    return *(int*)((char*)this + 0x98C);
}

inline int twn::TownPlayerManager::getSearchObject()
{
    return *(int*)((char*)this + 0x1D14);
}

inline void setSpriteFadeScreen()
{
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
}

inline ArenaParamRecord* getArenaParamRecord(int index)
{
    return (ArenaParamRecord*)dq6::level::ArenaParam::binary_.getRecord(index, dq6::level::ArenaParam::addr_,
                                                                       dq6::level::ArenaParam::filename_,
                                                                       dq6::level::ArenaParam::loadSwitch_);
}

void CmdFadein::initialize(char* scriptParam)
{
    PARAM_CMD_FADEIN* param = (PARAM_CMD_FADEIN*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
    switch (param->type) {
    case 0:
        g_Global.fadeIn(param->frame);
        break;
    case 1:
        if (param->color == 0) {
            g_Global.fadeOutBlack(param->frame, true);
        } else {
            g_Global.fadeOutWhite(param->frame, true);
        }
        break;
    case 2: {
        int frame = param->frame;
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
        g_GlobalSpriteFade.frames_ = frame;
        setSpriteFadeScreen();
        g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
        break;
    }
    case 3:
        if (param->color == 0) {
            int frame = param->frame;
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_NONE;
            g_GlobalSpriteFade.count_ = 0;
            g_GlobalSpriteFade.frames_ = frame;
            g_GlobalSpriteFade.sprite_[0].setColor(0, 0, 0);
            g_GlobalSpriteFade.sprite_[1].setColor(0, 0, 0);
            setSpriteFadeScreen();
            g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
        } else {
            int frame = param->frame;
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_IN_BLACK;
            g_GlobalSpriteFade.count_ = 0;
            g_GlobalSpriteFade.frames_ = frame;
            g_GlobalSpriteFade.sprite_[0].setColor(0x1F, 0x1F, 0x1F);
            g_GlobalSpriteFade.sprite_[1].setColor(0x1F, 0x1F, 0x1F);
            setSpriteFadeScreen();
            g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
        }
        break;
    }
}

void CmdFadein::execute()
{
    count_++;
}

int CmdFadein::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

CmdFadein gCmdFadein;

bool cmd_set_music(void* scriptParam)
{
    PARAM_SET_MUSIC* param = (PARAM_SET_MUSIC*)scriptParam;
    if (param->music == 1) {
        SoundManager::stopBgm(0);
        g_SoundPlayer.playStrm(0);
    } else {
        if (g_SoundPlayer.isStrmPlaying()) {
            g_SoundPlayer.stopStrm(30);
        }
        SoundManager::play(param->music, 5);
    }
    return true;
}

bool cmd_music_pause(void* scriptParam)
{
    PARAM_MUSIC_PAUSE* param = (PARAM_MUSIC_PAUSE*)scriptParam;
    if (param->pause == 0) {
        SoundManager::stop(5);
        if (g_SoundPlayer.isStrmPlaying()) {
            g_SoundPlayer.stopStrm(30);
        }
    } else {
        SoundManager::play(SoundManager::bgmIndex_, 5);
    }
    return true;
}

bool cmd_play_music_now_map()
{
    if (utl::PartUtility::isTownPart()) {
        SoundManager::townPlay(twn::TownSystem::getFloorBgmIndex());
    } else if (utl::PartUtility::isFieldPart()) {
        SoundManager::fieldPlay(fld::FieldSystem::getFloorBgmIndex());
    }
    return true;
}

bool cmd_not_play_normal_sound()
{
    SoundManager::setTownPlayDisable();
    return true;
}

void Music_volume::initialize(char* scriptParam)
{
    PARAM_MUSIC_VOLUME* param = (PARAM_MUSIC_VOLUME*)scriptParam;
    endVolume_ = (int)param->volume * 127 / 100;
    dss::clamp(0, endVolume_, 127);
    start_ = Sound::getBgmVolume();
    frame_ = param->frame;
    add_ = (long)((endVolume_ - start_) / frame_);
    counter_ = 0;
}

int Music_volume::isEnd()
{
    if (counter_ >= frame_) {
        Sound::setBgmVolume(endVolume_);
        return true;
    }
    int start = start_;
    int volume = add_.value * counter_ / FX32_ONE;
    dss::clamp(0, start + volume, 127);
    Sound::setBgmVolume(start + volume);
    counter_++;
    return false;
}

Music_volume gMusic_volume;

void PlayMusic::initialize(char* scriptParam)
{
    PARAM_PLAY_MUSIC* param = (PARAM_PLAY_MUSIC*)scriptParam;
    musicNo_ = param->musicNo;
    flag_ = param->flag;
    playEnd_ = false;
    started_ = false;
    SoundManager::stopBgm(0);
}

void PlayMusic::execute()
{
    if (started_ == true) {
        if (!SoundManager::isBgmPlay()) {
            if (!flag_) {
                if (utl::PartUtility::isTownPart()) {
                    SoundManager::townPlay(twn::TownSystem::getFloorBgmIndex());
                } else if (utl::PartUtility::isFieldPart()) {
                    SoundManager::fieldPlay(fld::FieldSystem::getFloorBgmIndex());
                }
            }
            playEnd_ = true;
        }
    } else {
        SoundManager::interrupt_ = 0;
        SoundManager::play(musicNo_, 5);
        started_ = true;
    }
}

int PlayMusic::isEnd()
{
    return playEnd_;
}

PlayMusic gPlayMusic;

bool cmdChangeField(void* scriptParam)
{
    PARAM_CHANGE_FIELD* param = (PARAM_CHANGE_FIELD*)scriptParam;
    status::g_StageInfo.setFieldChange(param->index);
    return true;
}

bool cmd_check_smallmedal()
{
    return status::g_Story.isMedalFlag();
}

bool cmdSearchMapObj2(void* scriptParam)
{
    PARAM_SEARCH_MAP_OBJ2* param = (PARAM_SEARCH_MAP_OBJ2*)scriptParam;
    if (utl::PartUtility::isFieldPart()) {
        fld::FieldPlayerManager::getSingleton().setScriptSearchObject(param->uid1);
        if (fld::FieldSystem::getSingleton()->getScriptSystem().search_ &&
            param->uid1 == fld::FieldPlayerManager::getSingleton().getSearchObject()) {
            cmn::PartyTalk::getSingleton().resetPreMessage();
            return true;
        }
        return false;
    }
    if (utl::PartUtility::isTownPart()) {
        twn::TownPlayerManager::getSingleton().setScriptSearchObject(param->uid1);
        if (twn::TownSystem::getSingleton().getScriptSystem().scriptSearch_ &&
            param->uid1 == twn::TownPlayerManager::getSingleton().getSearchObject()) {
            cmn::PartyTalk::getSingleton().resetPreMessage();
            return true;
        }
        return false;
    }
    return true;
}

bool cmd_set_encount_disable(void* scriptParam)
{
    PARAM_SET_ENCOUNT_DISABLE* param = (PARAM_SET_ENCOUNT_DISABLE*)scriptParam;
    btl::Encount::getSingleton()->setEnable(param->flag);
    return true;
}

bool cmd_set_encount_stage_disable(void* scriptParam)
{
    PARAM_SET_ENCOUNT_STAGE_DISABLE* param = (PARAM_SET_ENCOUNT_STAGE_DISABLE*)scriptParam;
    status::g_StageAttribute.setEncount(param->flag);
    return true;
}

bool cmd_disable_demolition()
{
    status::g_BattleResult.setDisablePlayerDemolition(true);
    return true;
}

bool cmdEncount(void* scriptParam)
{
    PARAM_ENCOUNT* param = (PARAM_ENCOUNT*)scriptParam;
    if (param->type == 0) {
        btl::Encount::getSingleton()->forceBrew(param->tile);
    } else if (param->type == 1) {
        btl::Encount::getSingleton()->forceEventBrew(param->tile);
    }
    ScriptSystem::getSingleton()->setEnableExecute(false);
    return true;
}

bool cmd_encount_set_flag(void* scriptParam)
{
    PARAM_ENCOUNT_SET_FLAG* param = (PARAM_ENCOUNT_SET_FLAG*)scriptParam;
    if (param->type == 0) {
        btl::Encount::getSingleton()->forceBrew(param->tile);
    } else if (param->type == 1) {
        btl::Encount::getSingleton()->forceEventBrew(param->tile);
    }
    btl::gBattleScriptManager.setScriptBattleResult(param->flagType, param->index, 0);
    ScriptSystem::getSingleton()->setEnableExecute(false);
    return true;
}

bool cmd_is_battle_turn(void* scriptParam)
{
    PARAM_IS_BATTLE_TURN* param = (PARAM_IS_BATTLE_TURN*)scriptParam;
    unsigned int count = status::g_BattleResult.getBattleTurnCount();
    bool ret = false;
    if (param->flag) {
        if (param->turn > count) {
            ret = true;
        }
    } else {
        if (param->turn <= count) {
            ret = true;
        }
    }
    return ret;
}

bool cmd_battle_end_flag_set(void* scriptParam)
{
    PARAM_BATTLE_END_FLAG_SET* param = (PARAM_BATTLE_END_FLAG_SET*)scriptParam;
    if (param->type == 0) {
        btl::Encount::getSingleton()->forceBrew(param->tile);
    } else if (param->type == 1) {
        btl::Encount::getSingleton()->forceEventBrew(param->tile);
    }
    btl::gBattleScriptManager.setScriptBattleResult(param->winFlagType, param->winFlagIndex, 0);
    btl::gBattleScriptManager.setScriptBattleResult(param->loseFlagType, param->loseFlagIndex, 1);
    return true;
}

bool cmdBattleSlimeArena()
{
    int rank = 0;
    if (g_AreaFlag.check(0x275)) {
        rank = 1;
    }
    if (g_AreaFlag.check(0x276)) {
        rank = 2;
    }
    if (g_AreaFlag.check(0x277)) {
        rank = 3;
    }
    if (g_AreaFlag.check(0x278)) {
        rank = 4;
    }
    if (g_AreaFlag.check(0x279)) {
        rank = 5;
    }
    if (g_AreaFlag.check(0x27A)) {
        rank = 6;
    }
    if (g_AreaFlag.check(0x27B)) {
        rank = 7;
    }
    if (g_AreaFlag.check(0x27C)) {
        rank = 8;
    }
    if (status::g_SlimeArenaData.isWinningFlag(rank - 1)) {
        status::g_SlimeArenaData.setHandicap();
    }
    dq6::level::ArenaParam::setup();
    int monster = getArenaParamRecord(rank)->monster[0];
    int flag = 0x27D;
    if (g_AreaFlag.check(flag)) {
        monster = getArenaParamRecord(rank)->monster[1];
        flag = 0x27E;
    }
    if (g_AreaFlag.check(0x27E)) {
        monster = getArenaParamRecord(rank)->monster[2];
        flag = 0x27F;
    }
    if (g_AreaFlag.check(0x27F)) {
        monster = getArenaParamRecord(rank)->monster[3];
        flag = 0x280;
    }
    dq6::level::ArenaParam::cleanup();
    btl::Encount::getSingleton()->forceEventBrew(monster);
    btl::gBattleScriptManager.setScriptBattleResult(0, flag, 0);
    return true;
}

bool cmdSetBtlMap(void* scriptParam)
{
    PARAM_SET_BTL_MAP* param = (PARAM_SET_BTL_MAP*)scriptParam;
    status::g_StageAttribute.setEvBtlMapIndex(param->index);
    return true;
}

void ScriptCommandCommon_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
