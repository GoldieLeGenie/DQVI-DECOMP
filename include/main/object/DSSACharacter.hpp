#pragma once
#include <globaldefs.h>
#include "main/dss/Position.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/dss/CharacterPalette.hpp"

// streaming of a DSSA animation split in numbered files, double buffered in the animations 0 and 1
struct DSSAStream {
    int bufferIndex_;                           // 0x00 buffer index
    int nextFile_;                              // 0x04 next file number
    int fileCount_;                             // 0x08 file count
};

// character drawn with DSSA animations (args::DSSACharacter in iOS), vtable 0x0209c258
// DQ VI: an animation file loaded again on demand (setupReloadAnimation), and a DSSA animation of the whole
// character (startDSSAData) whose parts 1 give the offset of the animations (DSSAObject::setOffset)
struct DSSACharacter : Position {
    virtual void setScale(dss::Fix32 scale);    // slot 1

    int textureLoaded_;                         // 0x030
    int currentAnimationIndex_;                 // 0x034
    int nextAnimationIndex_;                    // 0x038
    int firstAnimationIndex_;                   // 0x03C
    DSSAObjectWithCamera dssaObject_[17];       // 0x040
    TextureObject* texture_;                    // 0xB24
    CharacterPalette palette_;                  // 0xB28
    DataObject* dataObject_;                    // 0xF3C animation archive
    dss::Flag flag_;                            // 0xF40 1: fade out, 2/4: blink, 8: fade in, 0x20, 0x40: stream, 0x80: DSSA data stays, 0x100: pause
    long flagCount_;                            // 0xF44
    int flagIndex_;                             // 0xF48
    int specialIndex_;                          // 0xF4C
    FileDataObject reloadData_;              // 0xF50 animation file loaded again (setupReloadAnimation)
    int reloadEnable_;                          // 0xF60
    int unused_f64;                                // 0xF64
    int reloadIndex_;                           // 0xF68 animation of reloadData_
    const char* reloadPath_;                    // 0xF6C
    DSSAData dssaData_;                         // 0xF70 DSSA data of the offset (startDSSAData)
    int dssaFrame_;                             // 0xFBC
    dss::Fix32Vector3 offsetOrigin_;            // 0xFC0
    dss::Fix32Vector3 offsetPosition_;          // 0xFCC
    dss::Fix32Vector3 offsetRotation_;          // 0xFD8 cleared, not used
    dss::Fix32Vector3 offsetScale_;             // 0xFE4
    int offsetTrans_;                           // 0xFF0 0..31
    short offsetAngle_;                         // 0xFF4
    int dssaEnable_;                            // 0xFF8 the animation uses the offset
    int delayCount_;                            // 0xFFC frames before startDSSAData(delayIndex_, delayNullIndex_)
    int delayIndex_;                            // 0x1000
    int delayNullIndex_;                        // 0x1004

    static DataObject commonDSSADataObject_;    // archive of the DSSA data of startDSSAData

    DSSACharacter();
    ~DSSACharacter();
    void setupFromData(DataObject* texture, DataObject* animation);
    void setup(TextureObject* texture, DataObject* animation);
    void setupAnimation(int index, void* data);
    int getAnimation();                         // inline: currentAnimationIndex_
    void cleanup();
    void updateStream();
    void draw();
    bool start(int index, int loop);
    void setAlpha(int alpha);
    void startCommon(int index, int nullIndex, int delay, int keep);
    void setPause(int pause);
    void setTransOfEnd();                       // inline: flag_ 0x20
    void setNextAnimationIndex(int index);      // inline
    bool isPause();
    bool isEnable(int index);
    bool isEnd();
    int getCurrentFrame();
    int getMaxFrame();
    dss::Fix32Vector3 getNullPosition(int index, int no);
    void setCurrentFrame(int index, int frame);
    int getMaxFrame(int index);
    void setSkipFrame(int interval);
    void setCameraType(DSSAObjectWithCamera::CameraType type);
    static void setCamera(dss::Camera* camera); // DSSAObjectWithCamera::camera_ (ARM, defined in ov001 TownMonsterDraw.cpp)
    void pause(int flag);
    dss::Fix32Vector3 getRootPosition();
    static void setupDSSAData(const char* path);
    static void cleanupDSSAData();
    void initDSSAData();
    void startDSSAData(int index, int nullIndex);
    void startDelayDSSAData(int index, int nullIndex, int delay);
    void endDSSAData();
    void execDSSAData();
    bool setupReloadAnimation(int index);
    void cleanupReloadAnimation();
};
