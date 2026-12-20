#include "main/sound/NnsSound.hpp"
#include "nnsys/snd.hpp"
#include "main/dss/DisplayManager.hpp"

int g_NnsSoundUnused[2];
int g_BgmInitVolume = 0x7f;

THUMB SoundHandle::SoundHandle()
{
    volumeSys_ = 0x7f;
    volume_ = 0x7f;
    seArc_ = 0;
    seIndex_ = 0;
    sePlaying_ = 0;
    bgm_[0] = 0;
    bgm_[1] = 0;
    active_[0] = 0;
    active_[1] = 0;
}

THUMB SoundHandle::~SoundHandle()
{
}

THUMB void SoundHandle::init(int a)
{
    current_ = 0;
    pause_ = 0;
    func_0201aa48(&handle_[0]);
    func_0201aa48(&handle_[1]);
    playerNo_ = a;
}

THUMB void SoundHandle::playBgm(int bgm, int sub)
{
    if (pause_ != 0 && sub == 0) {
        if (active_[0] == 0) {
            bgm_[0] = -1;
        }
        if (active_[1] == 0) {
            bgm_[1] = -1;
        }
        if (bgm != bgm_[0]) {
            stopAll(15);
            func_0201a8b0();
        }
    }
    prev_ = current_;
    if (sub == 0) {
        current_ = 0;
        if (pause_ != 0) {
            setPause(0);
            applyVolume();
            return;
        }
        func_0201c33c(&handle_[current_], bgm);
    } else {
        if (sub != 0) {
            setPause(1);
        }
        current_ = 1;
        func_0201c33c(&handle_[current_], bgm);
    }
    bgm_[current_] = bgm;
    active_[current_] = 1;
    func_0201aaa4(&handle_[current_], g_BgmInitVolume);
    applyVolume();
}

THUMB void SoundHandle::stopBgm(int fade)
{
    if (current_ == 0) {
        pause_ = 0;
    }
    func_0201aa30(&handle_[current_], fade);
    active_[current_] = 0;
}

THUMB int SoundHandle::isBgmPlaying()
{
    if (isPaused()) {
        if (func_0201aa60(bgm_[1])) {
            return 1;
        }
    } else {
        int playing0 = func_0201aa60(bgm_[0]);
        int playing1 = func_0201aa60(bgm_[1]);
        if (playing0 || playing1) {
            return 1;
        }
    }
    return 0;
}

THUMB int SoundHandle::isBgmStopped()
{
    if (isPaused()) {
        if (func_0201aa60(bgm_[1]) == 0) {
            return 1;
        }
    }
    if (func_0201aa60(bgm_[0]) == 0 && func_0201aa60(bgm_[1]) == 0) {
        return 1;
    }
    return 0;
}

THUMB void SoundHandle::setPause(int pause)
{
    pause_ = pause;
    func_0201aa3c(&handle_[current_], pause);
}

THUMB int SoundHandle::isPaused()
{
    return pause_;
}

THUMB void SoundHandle::stopAll(int fade)
{
    func_0201aa30(&handle_[0], 0);
    func_0201aa30(&handle_[1], 0);
    active_[0] = 0;
    active_[1] = 0;
    pause_ = 0;
    current_ = 0;
}

THUMB void SoundHandle::playSe(int seqArc, int index)
{
    func_0201aa30(&handle_[current_], 0);
    int mode = 0;
    int player = -1;
    int channels = -1;
    int priority = -1;
    int mute = 0;
    // DQ VI: only se 501 gets its own player
    if (index == 501) {
        mode = 1;
        channels = 1;
        priority = 127;
        player = 10;
        mute = 0xff00;
    }
    if (mode == 0) {
        func_0201c368(&handle_[current_], seqArc, index);
    }
    if (mode == 1 && player != -1) {
        if (channels != -1) {
            func_0201a9ac(player, channels);
        }
        func_0201c3bc(&handle_[current_], player, -1, priority, seqArc, index);
        func_0201aac8(&handle_[current_], 0xffff, mute);
    }
    seArc_ = seqArc;
    seIndex_ = index;
    sePlaying_ = 1;
    getDisplayFrame();
}

THUMB int SoundHandle::isSe(int seqArc, int index)
{
    if (seArc_ != seqArc) {
        return 0;
    }
    return seIndex_ == index;
}

THUMB void SoundHandle::stopSe(int fade)
{
    func_0201aa30(&handle_[current_], fade);
    seArc_ = -1;
    seIndex_ = -1;
    sePlaying_ = 0;
}

THUMB int SoundHandle::isSePlaying()
{
    if (func_0201ab0c(&handle_[current_]) != 0) {
        return 1;
    }
    return sePlaying_ == 1;
}

THUMB void SoundHandle::setVolume(int volume)
{
    volume_ = volume;
    func_0201aa94(&handle_[current_], volume);
}

THUMB void SoundHandle::applyVolume()
{
    func_0201aa94(&handle_[current_], volumeSys_ * volume_ / 127);
}

THUMB NnsSound::NnsSound()
{
    unused_a8 = 0;
}

THUMB NnsSound::~NnsSound()
{
}

THUMB void NnsSound::init(void* file, void* memory, int size, int group)
{
    subBgmLoaded_ = 0;
    bgm_ = 0;
    subBgm_ = -1;
    file_ = file;
    group_ = group;
    memory_ = memory;
    size_ = size - 0x3e800;
    heap_[0] = func_0201ba8c(memory_, size_);
    heap_[1] = func_0201ba8c((unsigned char*)memory_ + size_, 0xc800);
    heap_[2] = func_0201ba8c((unsigned char*)memory_ + (size_ + 0xc800), 0x32000);
    loadArchive();
    setSubBgmRange(0x66, 0x7f, 0x7e);
}

THUMB void NnsSound::setSubBgmRange(int min, int max, int kept)
{
    subBgmMin_ = min;
    subBgmMax_ = max;
    keptSubBgm_ = kept;
}

THUMB void NnsSound::loadArchive()
{
    func_0201bae8(heap_[0]);
    func_0201bae8(heap_[1]);
    func_0201bae8(heap_[2]);
    func_0201b558(arc_, file_, heap_[0], 0);
    func_0201c2e0(0);
    if (group_ != 0) {
        func_0201c530(20, heap_[0]);
    }
    func_0201a9ac(0, 5);
    func_0201a9ac(1, 5);
    func_0201a9ac(2, 1);
    func_0201a9ac(3, 1);
    func_0201a9ac(4, 5);
    func_0201a9ac(5, 5);
    func_0201a9ac(6, 5);
    func_0201a9ac(7, 2);
    func_0201a9ac(8, 5);
    func_0201a9ac(9, 2);
    func_0201a9ac(10, 5);
    func_0201a9c0(10, 0xff00);
    baseState_ = func_0201bb9c(heap_[0]);
    saved_ = 0;
    loadWaveToMain_ = 0;
}

THUMB void NnsSound::resetHeaps()
{
    func_0201bbd0(heap_[0], baseState_);
    func_0201bbd0(heap_[1], heapState_[1]);
    func_0201bbd0(heap_[2], heapState_[2]);
    saved_ = 0;
}

THUMB void NnsSound::setLoadWaveToMain(int flag)
{
    loadWaveToMain_ = flag;
}

THUMB void NnsSound::update()
{
    func_0201a8b0();
}

THUMB void NnsSound::loadBgm(int bgm, int sub)
{
    if (saved_ == 0) {
        heapState_[0] = func_0201bb9c(heap_[0]);
        heapState_[1] = func_0201bb9c(heap_[1]);
        heapState_[2] = func_0201bb9c(heap_[2]);
        saved_ = 1;
    }
    if (sub == 0) {
        if (bgm != bgm_) {
            subBgmLoaded_ = 0;
        }
        if (subBgmLoaded_ != 0) {
            func_0201bbd0(heap_[0], state_);
            func_0201bbd0(heap_[2], heapState_[2]);
            func_0201bbd0(heap_[1], heapState_[1]);
            loadBank(bgm, heap_[0]);
            loadWaveArc(bgm, heap_[2]);
            subBgmLoaded_ = 0;
            bgm_ = bgm;
            return;
        }
        int main = (bgm < subBgmMin_ || subBgmMax_ < bgm);
        if (main) {
            if (loadWaveToMain_ == 0) {
                func_0201bbd0(heap_[0], heapState_[0]);
                func_0201bbd0(heap_[2], heapState_[2]);
                loadSeq(bgm, heap_[0]);
                loadBank(bgm, heap_[0]);
                state_ = func_0201bb9c(heap_[0]);
                loadWaveArc(bgm, heap_[2]);
            } else {
                func_0201bbd0(heap_[0], heapState_[0]);
                func_0201bbd0(heap_[2], heapState_[2]);
                loadSeq(bgm, heap_[0]);
                loadBank(bgm, heap_[0]);
                state_ = func_0201bb9c(heap_[0]);
                loadWaveArc(bgm, heap_[0]);
            }
            subBgmLoaded_ = 0;
            bgm_ = bgm;
            return;
        }
        if (bgm != keptSubBgm_) {
            func_0201bbd0(heap_[1], heapState_[1]);
        }
        loadSeq(bgm, heap_[1]);
        loadBank(bgm, heap_[1]);
        loadWaveArc(bgm, heap_[1]);
        subBgm_ = bgm;
        return;
    }
    func_0201bbd0(heap_[1], heapState_[1]);
    func_0201bbd0(heap_[2], heapState_[2]);
    loadSeq(bgm, heap_[1]);
    loadBank(bgm, heap_[1]);
    loadWaveArc(bgm, heap_[2]);
    subBgmLoaded_ = 1;
    subBgm_ = -1;
}

THUMB void NnsSound::preload(int a, int b)
{
    func_0201bcd4(a, heap_[0]);
    func_0201bcf0(b, heap_[0]);
}

THUMB int NnsSound::loadSeq(int no, void* heap)
{
    return func_0201bd0c(no, 1, heap);
}

THUMB int NnsSound::loadBank(int no, void* heap)
{
    return func_0201bd0c(no, 2, heap);
}

THUMB int NnsSound::loadWaveArc(int no, void* heap)
{
    return func_0201bd0c(no, 4, heap);
}

THUMB SoundStream::SoundStream()
{
}

THUMB SoundStream::~SoundStream()
{
}

THUMB void SoundStream::init()
{
    func_0201c710(this);
}

THUMB void SoundStream::play(int no)
{
    func_0201c6d4(this, no, 0);
    func_0201c700(this, g_StreamVolume);
}

THUMB void SoundStream::stop(int value)
{
    func_0201c6f0(this, value);
}

THUMB int SoundStream::isPlaying()
{
    if (func_0201c72c(this) != 0) {
        return 1;
    }
    return 0;
}

NnsSound g_NnsSound;
int g_StreamVolume = 0x7f;
