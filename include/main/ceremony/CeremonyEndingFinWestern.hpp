#pragma once
#include <globaldefs.h>
#include "main/ceremony/CeremonySetting.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/TextureObject.hpp"

// "Fin" animation of the western versions (DQ VI: the 181 frames are loaded up front)
struct CeremonyEndingFinWestern : args::GameSystem {
    DataObject frames_[0xb5];                   // 0x004 data/ending/fin/fin_%03d.tex.lz
    int enable_;                                // 0xB54
    int frame_;                                 // 0xB58
    LZDataObject frameData_;                 // 0xB5C current frame, uncompressed
    Sprite2D sprite_;                           // 0xB6C
    void* frameAddr_;                           // 0xBA4
    LZDataObject textureData_;               // 0xBA8
    TextureObject* texture_;                    // 0xBB8

    CeremonyEndingFinWestern();
    ~CeremonyEndingFinWestern();
    static CeremonyEndingFinWestern* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void animTheEnd();
};

