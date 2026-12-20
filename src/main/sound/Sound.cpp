#include "main/sound/Sound.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "main/sound/NnsSound.hpp"


THUMB void Sound::bgmPlay(int bgm, int sub)
{
    g_SoundPlayer.setBgmVolume(g_bgmVolumeTable[bgm]);
    g_SoundPlayer.loadBgm(bgm, sub);
    g_SoundPlayer.playBgm(0, bgm, sub);
}

THUMB void Sound::bgmStop(int fade)
{
    g_SoundPlayer.stopBgm(0, fade);
}

THUMB void Sound::bgmStopAll(int fade)
{
    g_SoundPlayer.stopAllBgm(0, fade);
}

THUMB int Sound::isBgmPlaying()
{
    return g_SoundPlayer.isBgmPlaying(0);
}

THUMB int Sound::isBgmStopped()
{
    return g_SoundPlayer.isBgmStopped(0);
}

THUMB void Sound::bgmPause(int pause)
{
    g_SoundPlayer.pauseBgm(0, pause);
}

THUMB void Sound::strmPlay(int no)
{
    g_SoundPlayer.playStrm(no);
}

THUMB void Sound::strmStop(int value)
{
    g_SoundPlayer.stopStrm(value);
}

THUMB int Sound::isStrmPlaying()
{
    return g_SoundPlayer.isStrmPlaying();
}

THUMB int Sound::sePlay(int se)
{
    return g_SoundPlayer.playSe(0, se);
}

THUMB int Sound::sePlay2(int se)
{
    g_SoundPlayer.setBgmVolume(110);
    g_SoundPlayer.loadBgm(se, 0);
    g_SoundPlayer.playBgm(2, se, 0);
    return 0;
}

THUMB void Sound::se2Stop(int fade)
{
    g_SoundPlayer.stopBgm(2, fade);
}

THUMB void Sound::seStop(int se, int fade)
{
    g_SoundPlayer.stopSe(0, se, fade);
}

THUMB void Sound::seStopAll(int fade)
{
    g_SoundPlayer.stopAllSe(fade);
}

THUMB void Sound::seStopAllDirect(int fade)
{
    g_SoundPlayer.stopAllSe(fade);
    g_NnsSound.update();
}

THUMB void Sound::setBgmVolume(int volume)
{
    g_SoundPlayer.setBgmVolume(volume);
}

THUMB int Sound::getBgmVolume()
{
    return g_SoundPlayer.getBgmVolume();
}

THUMB void Sound::setBgmVolumeSys(int volume)
{
    g_SoundPlayer.setBgmVolumeSys(volume);
}

THUMB void Sound::setSeVolumeSys(int volume)
{
    g_SoundPlayer.setSeVolumeSys(volume);
}
