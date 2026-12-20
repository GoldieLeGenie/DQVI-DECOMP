#pragma once
#include <globaldefs.h>
#include "main/window/InputControl.hpp"
#include "main/window/ImageMap.hpp"

namespace window {
    // DQ VI: shows the shop list pages (gTownShopMenu) over the town map
    class ShoplistControl : public InputControl {
    public:
        enum {
            LIST_WAIT_OPEN = 0,
            LIST_VIEWING = 1,
            LIST_WAIT_CLOSE = 2,
            LIST_CLOSED = 3,
            LIST_END = 4,
        };

        int listEnd_;                               // 0x08 set when the list is closed
        ImageMap* imageMap_;                        // 0x0C
        int page_;                                  // 0x10

        ShoplistControl();
        ~ShoplistControl();
        virtual void setup();
        virtual void execute();
        void openList();
        void closeList();
    };

    extern ShoplistControl gShoplistControl;
}
