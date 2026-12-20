#pragma once

// NitroSystem sound functions without a name in the libs headers
extern "C" {
    void func_0201a8b0(void);                                       // NNS_SndMain
    void func_0201a9ac(int playerNo, int count);
    void func_0201a9c0(int playerNo, int size);
    void func_0201aa30(void* handle, int fadeFrame);                // NNS_SndPlayerStopSeq
    void func_0201aa3c(void* handle, int flag);                     // NNS_SndPlayerPause
    void func_0201aa48(void* handle);                               // NNS_SndHandleInit
    int func_0201aa60(int playerNo);                                // NNS_SndPlayerCountPlayingSeqByPlayerNo
    void func_0201aa94(void* handle, int volume);                   // NNS_SndPlayerSetVolume
    void func_0201aaa4(void* handle, int priority);
    void func_0201aac8(void* handle, unsigned short trackBitMask, int value);
    int func_0201ab0c(void* handle);
    void func_0207be8c(int level);
    void func_0201b558(void* arc, void* file, void* heap, int flag);    // NNS_SndArcInit
    void* func_0201ba8c(void* memory, unsigned int size);           // NNS_SndHeapCreate
    void func_0201bae8(void* heap);                                 // NNS_SndHeapClear
    int func_0201bb9c(void* heap);                                  // NNS_SndHeapSaveState
    void func_0201bbd0(void* heap, int level);                      // NNS_SndHeapLoadState
    int func_0201bcd4(int no, void* heap);
    int func_0201bcf0(int no, void* heap);
    int func_0201bd0c(int seqNo, unsigned int loadFlag, void* heap);
    void func_0201c2e0(int playerHeap);
    int func_0201c33c(void* handle, int seqNo);                     // NNS_SndArcPlayerStartSeq
    int func_0201c368(void* handle, int seqArcNo, int index);       // NNS_SndArcPlayerStartSeqArc
    int func_0201c3bc(void* handle, int playerNo, int bankNo, int playerPrio, int seqArcNo, int index);  // NNS_SndArcPlayerStartSeqArcEx
    void func_0201c530(unsigned long threadPrio, void* heap);       // stream player init
    void func_0201c6d4(void* handle, int no, int flag);
    void func_0201c6f0(void* handle, int value);
    void func_0201c700(void* handle, int volume);
    void func_0201c710(void* handle);
    int func_0201c72c(void* handle);
}
