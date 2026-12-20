#pragma once
#include <globaldefs.h>

namespace cmn {
    // DQ VI (iOS FadeColor): the alpha fade of a character (fade in/out, blinking)
    struct FadeColor {
        enum {
            TYPE_NONE = 0,
            TYPE_FADE_IN = 1,
            TYPE_BLINK_IN = 2,
            TYPE_FADE_OUT = 3,
            TYPE_BLINK_OUT = 4,
        };

        short frame_;                           // 0x00
        short maxFrame_;                        // 0x02
        short count_;                           // 0x04 blink counter
        char type_;                             // 0x06
        unsigned char alpha_;                   // 0x07
        short unused_08;                           // 0x08

        void initialize();
        void setFade(int type, int frame, unsigned char alpha);
        unsigned char getNextAlpha(unsigned char alpha);
        bool isEndChangeAlpha();
    };
}
