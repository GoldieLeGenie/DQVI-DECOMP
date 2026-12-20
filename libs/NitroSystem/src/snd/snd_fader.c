// Linear fader.
#include "snd_internal.h"

#pragma thumb on

typedef struct UnkSndFader {
    /* 0x00 */ s32 origin;
    /* 0x04 */ s32 target;
    /* 0x08 */ s32 counter;
    /* 0x0C */ s32 frames;
} UnkSndFader;

s32 func_0201d6e8(UnkSndFader* fader);

void func_0201d6c4(UnkSndFader* fader) {
    fader->target = 0;
    fader->origin = 0;
    fader->frames = 0;
    fader->counter = 0;
}

void func_0201d6d0(UnkSndFader* fader, s32 target, s32 frames) {
    fader->origin = func_0201d6e8(fader);
    fader->target = target;
    fader->frames = frames;
    fader->counter = 0;
}

s32 func_0201d6e8(UnkSndFader* fader) {
    if (fader->counter >= fader->frames) {
        return fader->target;
    }
    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frames;
}

void func_0201d708(UnkSndFader* fader) {
    if (fader->counter < fader->frames) {
        fader->counter++;
    }
}

BOOL func_0201d718(UnkSndFader* fader) {
    return fader->counter >= fader->frames;
}
