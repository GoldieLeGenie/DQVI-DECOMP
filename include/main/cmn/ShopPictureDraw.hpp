#pragma once
#include <globaldefs.h>
#include "main/dss/Sprite2D.hpp"

namespace cmn {
    // DQ VI (iOS ShopPictureDraw): the picture shown on the top screen in the shops, inns and churches
    struct ShopPictureDraw {
        enum DRAW_PICTURE {
            DRAW_PICTURE_SHOP = 0,
            DRAW_PICTURE_INN = 1,
            DRAW_PICTURE_CHURCH = 2,
        };

        enum {
            STATE_FADE_IN = 0,
            STATE_SHOW = 1,
            STATE_FADE_OUT = 2,
            STATE_NONE = 3,
        };

        MenuSprite sprite_;                  // 0x00
        int state_;                             // 0x50
        int isShow_;                            // 0x54
        unsigned char alpha_;                   // 0x58
        char count_;                            // 0x59

        ShopPictureDraw();
        ~ShopPictureDraw();
        static ShopPictureDraw& getSingleton();
        void setup(DRAW_PICTURE picture);
        void execute();
        void draw();
        void cleanup();
    };
}
