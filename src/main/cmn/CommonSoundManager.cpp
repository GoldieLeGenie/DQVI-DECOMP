#include "main/cmn/CommonSoundManager.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

namespace cmn {
    CommonSoundManager g_cmnSoundManager;
}

void cmn::CommonSoundManager::initialize()
{
    playSoundNo_ = 0;
    waitSoundTime_ = 0;
    preSoundIndex_ = 0;
    afterTime_ = 0;
    soundCount_ = -1;
    isPlaySound_ = 0;
    interruptMe_ = 0;
}

void cmn::CommonSoundManager::setPlaySound(int music)
{
    isPlaySound_ = 1;
    interruptMe_ = 1;
    soundCount_ = 0;
    waitSoundTime_ = 30;
    preSoundIndex_ = SoundManager::bgmIndex_;
    switch (music) {
    case 0:
        break;
    case 1:
        playSoundNo_ = 0x23;
        break;
    case 2:
        afterTime_ = 120;
        playSoundNo_ = 0x24;
        interruptMe_ = 0;
        break;
    case 3:
        afterTime_ = 120;
        playSoundNo_ = 0x25;
        interruptMe_ = 0;
        break;
    case 4:
        waitSoundTime_ += 30;
        afterTime_ = 120;
        playSoundNo_ = 0x26;
        interruptMe_ = 0;
        break;
    case 5:
        playSoundNo_ = 0x27;
        break;
    case 6:
        playSoundNo_ = 0x28;
        break;
    case 7:
        playSoundNo_ = 0x29;
        break;
    case 8:
        playSoundNo_ = 0x2A;
        break;
    case 9:
        playSoundNo_ = 0x2B;
        break;
    case 10:
        playSoundNo_ = 0x2C;
        break;
    case 11:
        playSoundNo_ = 0x2D;
        interruptMe_ = 0;
        break;
    case 12:
        playSoundNo_ = 0x2E;
        break;
    case 13:
        playSoundNo_ = 0x2F;
        break;
    case 14:
        playSoundNo_ = 0x30;
        break;
    case 15:
        playSoundNo_ = 0x31;
        break;
    }
}

void cmn::CommonSoundManager::execSound()
{
    if (soundCount_ == waitSoundTime_) {
        if (preSoundIndex_ != 0) {
            SoundManager::interrupt_ = interruptMe_;
        }
        SoundManager::playBgm(playSoundNo_, 1);
        soundCount_++;
    } else if (soundCount_ < waitSoundTime_) {
        soundCount_++;
    } else if (soundCount_ < waitSoundTime_ + 5) {
        soundCount_++;
    } else if (!SoundManager::isBgmPlay()) {
        if (afterTime_ != 0) {
            if (soundCount_ < waitSoundTime_ + afterTime_) {
                soundCount_++;
                return;
            }
            soundCount_ = 0;
            isPlaySound_ = 0;
            if (preSoundIndex_ != 0) {
                SoundManager::playBgm(preSoundIndex_, 1);
            }
        } else {
            soundCount_ = 0;
            isPlaySound_ = 0;
            if (playSoundNo_ != 0x2E && preSoundIndex_ != 0) {
                SoundManager::playBgm(preSoundIndex_, 1);
            }
        }
    }
}

void cmn::CommonSoundManager::setFadeOut(int frame)
{
    if (SoundManager::bgmIndex_ != 0) {
        SoundManager::interrupt_ = true;
        SoundManager::setFadeOut(frame);
    }
}
