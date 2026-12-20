#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/PolygonObject.hpp"
#include "main/dss/TextureObject.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): sling drawn behind the stone before the launch
    struct CurlingSlingDraw {
        dss::Fix32 scale_;                      // 0x00 distance behind the stone
        PolygonObject polygon_;                 // 0x04
        DataObject data_;                       // 0x84 sling.tex
        TextureObject* texture_;                // 0x94

        static float DEFAULT_RATE;              // never read (dead-stripped); it only fixes the ipa order of the statics

        void setup();
        void cleanup();
        void draw();
        void setScale(dss::Fix32 scale) { scale_ = scale; }
        dss::Fix32 getScale() { return scale_; }
    };
}
