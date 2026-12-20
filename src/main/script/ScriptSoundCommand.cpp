#pragma ipa file
#include "main/script/ScriptSoundCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/sound/NnsSound.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline void BgmFade::terminate()
{
}

bool cmd_set_se(void* scriptParam)
{
    PARAM_SET_SE* param = (PARAM_SET_SE*)scriptParam;
    SoundManager::playSe(param->se, 0);
    return true;
}

bool cmd_cut_se(void* scriptParam)
{
    PARAM_CUT_SE* param = (PARAM_CUT_SE*)scriptParam;
    SoundManager::stopSeWithIndex(param->se, 0);
    return true;
}

bool cmd_set_sound_in_setup(void* scriptParam)
{
    PARAM_SET_SOUND_IN_SETUP* param = (PARAM_SET_SOUND_IN_SETUP*)scriptParam;
    if (utl::PartUtility::isTownPart()) {
        if (param->no == 0) {
            SoundManager::stop(5);
        } else {
            SoundManager::townPlay(param->no);
        }
    } else if (utl::PartUtility::isFieldPart()) {
        if (param->no == 0) {
            SoundManager::stop(5);
        } else {
            SoundManager::fieldPlay(param->no);
        }
    }
    SoundManager::setTownPlayDisable();
    return true;
}

bool cmdSetSe2(void* scriptParam)
{
    PARAM_SET_SE* param = (PARAM_SET_SE*)scriptParam;
    SoundManager::playSe2(param->se, 0);
    return true;
}

bool cmdCutSe2(void* scriptParam)
{
    SoundManager::stopSe2(15);
    return true;
}

void BgmFade::initialize(char* scriptParam)
{
    PARAM_BGM_FADE* param = (PARAM_BGM_FADE*)scriptParam;
    bgm = param->sound;
    count = 0;
    frame = param->frame;
    fade = 12700 / frame;
    gain = 0;
    if (param->flag != 0) {
        gain = 12700;
        fade = -fade;
    } else {
        SoundManager::stopBgm(0);
        SoundManager::bgmIndex_ = 0;
        SoundManager::playBgm(bgm, 0);
    }
    SoundManager::setBgmVolume(gain / 100);
}

void BgmFade::execute()
{
}

int BgmFade::isEnd()
{
    gain += fade;
    SoundManager::setBgmVolume(gain / 100);
    count++;
    if (count >= frame) {
        if (fade < 0) {
            SoundManager::stopBgm(0);
        }
        return true;
    }
    return false;
}

BgmFade g_BgmFade;

// DQ VI (iOS cmdSetBgmMode)
bool cmdSetBgmMode(void* scriptParam)
{
    PARAM_SET_BGM_MODE* param = (PARAM_SET_BGM_MODE*)scriptParam;
    if (param->flag != 0) {
        g_NnsSound.resetHeaps();
        g_NnsSound.setLoadWaveToMain(1);
    } else {
        g_NnsSound.resetHeaps();
        g_NnsSound.setLoadWaveToMain(0);
        g_SoundPlayer.preload(0, 0x5a);
        g_SoundPlayer.preload(0, 0x5b);
    }
    return true;
}
