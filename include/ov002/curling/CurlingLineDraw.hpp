#pragma once
#include <globaldefs.h>
#include "main/dss/PolygonObject.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): textured quad drawn as a line
    struct LineDraw : PolygonObject {
        virtual void draw();
    };

    // DQ VI (ov002, iOS name): guide line drawn from the sling to the stone
    struct CurlingLineDraw {
        LineDraw line_;                         // 0x00

        void setup();
        void setPoint(dss::Fix32Vector3& start, dss::Fix32Vector3& end);
        void draw();
    };
}
