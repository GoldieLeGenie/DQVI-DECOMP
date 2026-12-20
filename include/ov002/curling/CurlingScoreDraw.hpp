#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/TextureObject.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): score shown at the top of the screen
    struct CurlingScoreDraw {
        enum { DIGIT_MAX = 5 };

        DataObject data_;                       // 0x000 number.tex
        TextureObject* texture_;                // 0x010
        Sprite2D digits_[DIGIT_MAX];            // 0x014
        int numberU_[10];                       // 0x12C u of each number in the texture
        int blink_;                             // 0x154
        int blinkCount_;                        // 0x158

        CurlingScoreDraw();
        ~CurlingScoreDraw();
        static CurlingScoreDraw* getSingleton();
        void setup();
        void cleanup();
        void draw();
        void setBlinkState(bool blink);
        void updateScoreImage();
    };
}
