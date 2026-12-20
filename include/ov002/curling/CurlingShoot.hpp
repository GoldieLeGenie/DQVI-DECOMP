#pragma once
#include <globaldefs.h>
#include "ov002/curling/CurlingLineDraw.hpp"
#include "ov002/curling/CurlingSlingDraw.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): touch control of the launch (pull the stone back and release it)
    struct CurlingShoot {
        int state_;                             // 0x000 0: wait, 1: pulling, 2: launch, 3: cancel, 4: launched
        dss::Fix32Vector3 basePos_;             // 0x004 stone position before the pull
        CurlingSlingDraw sling_;                // 0x010
        dss::Fix32Vector3 unused_a8;               // 0x0A8
        CurlingLineDraw leftLine_;              // 0x0B4
        CurlingLineDraw rightLine_;             // 0x134
        int returning_;                         // 0x1B4 the sling springs back
        int returnCount_;                       // 0x1B8
        int bounceCount_;                       // 0x1BC
        dss::Fix32Vector3 move_;                // 0x1C0
        dss::Fix32Vector3 leftPoint_;           // 0x1CC
        dss::Fix32Vector3 rightPoint_;          // 0x1D8
        dss::Fix32 lineOffsetX_;                // 0x1E4
        dss::Fix32 lineOffsetZ_;                // 0x1E8
        dss::Fix32 maxPull_;                    // 0x1EC
        dss::Fix32 minPull_;                    // 0x1F0 shorter pulls cancel the shot
        int returnFrame_;                       // 0x1F4

        CurlingShoot();
        ~CurlingShoot();
        static CurlingShoot* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void updateSlidePosition();
    };
}
