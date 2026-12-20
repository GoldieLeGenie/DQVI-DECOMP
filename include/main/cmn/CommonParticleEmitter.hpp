#pragma once
#include <globaldefs.h>
#include "main/dss/Billboard.hpp"
#include "main/dss/Camera.hpp"

namespace cmn
{
    struct CommonParticle : Billboard {
        int frame;                              // 0xB0
        int anim;                               // 0xB4
        int pattern;                            // 0xB8
        dss::Fix32Vector3 velocity;             // 0xBC
        unsigned char unusedc8[0x4];              // 0xC8
        int phase;                              // 0xCC

        CommonParticle();
        ~CommonParticle();
        void setup();                // texture coordinates, vertex, texture, fade in
        void startRandomAnimation();                // random animation start
        void execute();
        void updateAnimation();                // animation
        void updateAlpha();                // alpha (fade in/out)
        void loopBack(dss::Camera* camera);
        bool isInView(dss::Camera* camera);    // in the camera view
        void cleanup();
        bool isDelete();
    };

    struct CommonParticleEmitter {
        dss::DualCamera* camera_;             // 0x00 camera
        int loopBack_;                          // 0x04 DQ VI: wrap the particles around the camera target
        int enable_;                            // 0x08
        int stop_;                              // 0x0C
        void pause(bool flag);                  // inline: stop_
        int count_;                             // 0x10
        dss::Fix32 minScale_;                   // 0x14
        dss::Fix32 maxScale_;                   // 0x18
        int offset_;                            // 0x1C
        dss::Fix32Vector3 baseVelocity_;        // 0x20
        dss::Fix32Vector3 offsetVelocity_;      // 0x2C
        CommonParticle* particle_;              // 0x38
        unsigned char unused_3c[0x620];            // 0x3C

        CommonParticleEmitter();
        ~CommonParticleEmitter();
        static CommonParticleEmitter* getSingleton();
        void initialize();
        void terminate();
        void setup(int index);
        void setupParameter(int type);
        void setupParticle(int index);
        void draw();
        void execute();
        void cleanup();
        void reconfiguration();
        void setAlpha(unsigned char alpha);
        void setCount(int count);
    };
} // namespace cmn
