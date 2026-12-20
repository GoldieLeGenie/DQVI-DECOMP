#include "main/sound/SoundManager.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/NnsSound.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/os.hpp"

int SoundManager::fadeCount_;
int SoundManager::fadeFrame_;
int SoundManager::bgmIndex_;
int SoundManager::se2_;
int SoundManager::finalFormBGM_;
int SoundManager::interrupt_;
int SoundManager::townBgmEnable_ = 1;
int SoundManager::nextIndex_[2];

THUMB void SoundManager::initialize(void* file, void* memory, int size, int a, int b, int c, unsigned char* volume)
{
    g_NnsSound.init(file, memory, size, 1);
    g_NnsSound.setSubBgmRange(0x66, 0x7f, 0x7e);
    g_SoundPlayer.init();
    g_SoundPlayer.preload(a, b);
    g_SoundPlayer.preload(a, c);
    if (volume != NULL) {
        g_bgmVolumeTable = volume;
    }
    bgmIndex_ = 0;
    se2_ = 0;
}

THUMB void SoundManager::update()
{
    if (nextIndex_[0] != 0 && Sound::isBgmStopped()) {
        bgmIndex_ = nextIndex_[0];
        if (interrupt_ != 0) {
            Sound::bgmPlay(nextIndex_[0], 1);
            interrupt_ = 0;
        } else {
            Sound::bgmPlay(nextIndex_[0], 0);
        }
        nextIndex_[0] = 0;
        fadeFrame_ = 0;
        fadeCount_ = 0;
        if (nextIndex_[1] != 0) {
            nextIndex_[0] = nextIndex_[1];
            nextIndex_[1] = 0;
        }
    }
    updateFadeOut();
    if (!Sound::isBgmPlaying()) {
        bgmIndex_ = 0;
    }
    g_SoundPlayer.updateSe();
}

THUMB void SoundManager::updateFadeOut()
{
    if (fadeFrame_ == 0) {
        return;
    }
    fadeCount_++;
    if (fadeFrame_ == fadeCount_) {
        if (interrupt_ != 0) {
            Sound::bgmPause(1);
        } else {
            Sound::bgmStop(15);
        }
        fadeFrame_ = 0;
        fadeCount_ = 0;
        g_NnsSound.update();
    }
    setBgmVolume(127 * (fadeFrame_ - fadeCount_) / fadeFrame_);
}

THUMB void SoundManager::setFadeOut(int frame)
{
    fadeFrame_ = frame;
    fadeCount_ = 0;
}

THUMB void SoundManager::play(int bgm, int fade)
{
    if (bgmIndex_ == bgm) {
        return;
    }
    nextIndex_[0] = bgm;
    setFadeOut(fade);
}

THUMB void SoundManager::stop(int fade)
{
    Sound::bgmStop(fade);
}

THUMB void SoundManager::playRestart(int bgm, int fade)
{
    if (bgmIndex_ != 0) {
        nextIndex_[0] = bgm;
        nextIndex_[1] = bgmIndex_;
        setFadeOut(fade);
        interrupt_ = 1;
    } else {
        bgmIndex_ = bgm;
        Sound::bgmPlay(bgm, 0);
    }
}

THUMB bool SoundManager::isPlayRestartEnd()
{
    if (nextIndex_[0] == 0) {
        return true;
    }
    return false;
}

THUMB void SoundManager::townPlay(int bgm)
{
    if (townBgmEnable_ != 0 && bgm != 0) {
        play(bgm, 5);
    }
    townBgmEnable_ = 1;
    for (int i = 0; i < 15; i++) {
        update();
        g_NnsSound.update();
        OS_Wait();
    }
}

THUMB void SoundManager::setTownPlayDisable()
{
    townBgmEnable_ = 0;
}

THUMB void SoundManager::setTownPlayEnable()
{
    townBgmEnable_ = 1;
}

THUMB void SoundManager::fieldPlay(int bgm)
{
    if (townBgmEnable_ != 0) {
        play(bgm, 5);
    }
    townBgmEnable_ = 1;
    for (int i = 0; i < 15; i++) {
        update();
        g_NnsSound.update();
        OS_Wait();
    }
}

THUMB void SoundManager::battlePlay(int bgm)
{
    if (bgmIndex_ == 0x1a) {
        nextIndex_[0] = bgm;
        setFadeOut(5);
        return;
    }
    if (bgmIndex_ == bgm) {
        return;
    }
    interrupt_ = 1;
    play(bgm, 5);
}

THUMB void SoundManager::battleChange(int bgm)
{
    if (bgm == bgmIndex_) {
        return;
    }
    stopBgm(0);
    interrupt_ = 1;
    play(bgm, 5);
}

THUMB void SoundManager::battleStop()
{
    stop(15);
}

THUMB void SoundManager::playBgm(int bgm, int fade)
{
    play(bgm, fade);
}

THUMB int SoundManager::isBgmPlay()
{
    return Sound::isBgmPlaying();
}

THUMB void SoundManager::stopBgm(int fade)
{
    stop(fade);
}

THUMB void SoundManager::stopBgmForce(int fade)
{
    Sound::bgmStopAll(fade);
}

THUMB int SoundManager::playSe(int se, int param)
{
    return Sound::sePlay(se);
}

THUMB void SoundManager::stopSeWithIndex(int se, int fade)
{
    Sound::seStop(se, fade);
}

THUMB void SoundManager::playSe2(int se, int param)
{
    Sound::sePlay2(se);
    se2_ = se;
}

THUMB void SoundManager::stopSe2(int fade)
{
    Sound::se2Stop(fade);
    se2_ = 0;
}

extern "C" THUMB void stopAllSeNow()
{
    Sound::seStopAllDirect(5);
}

THUMB void SoundManager::setBgmVolumeSys(int volume)
{
    Sound::setBgmVolumeSys(volume);
}

THUMB void SoundManager::setBgmVolume(int volume)
{
    Sound::setBgmVolume(volume);
}

THUMB void SoundManager::setSeVolumeSys(int volume)
{
    Sound::setSeVolumeSys(volume);
}
