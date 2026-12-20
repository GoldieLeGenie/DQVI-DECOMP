#pragma once
#include <globaldefs.h>
#include "main/window/InputControl.hpp"
#include "main/window/ImageMap.hpp"

namespace window {
    // shows the map of the current town or field (DQ V's MapControl)
    class MapControl : public InputControl {
    public:
        enum {
            TOWNMAP_WAIT_MOVE = 0,
            TOWNMAP_WAIT_OPEN = 1,
            TOWNMAP_VIEWING = 2,
            TOWNMAP_WAIT_CLOSE = 3,
            TOWNMAP_END = 4,
        };

        int mapEnd_;                                // 0x08 set when the map is closed
        ImageMap* imageMap_;                        // 0x0C
        int count_;                                 // 0x10

        MapControl();
        ~MapControl();
        virtual void setup();
        virtual void execute();
        void closeMap();
        void playerLock(bool flag);
    };

    extern MapControl gMapControl;
}
