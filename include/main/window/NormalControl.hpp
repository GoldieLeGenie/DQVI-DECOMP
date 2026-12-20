#pragma once
#include <globaldefs.h>

namespace window {
    // DQ VI: moves the player and turns the town camera (no InputControl base any more)
    class NormalControl {
    public:
        int state_;                                 // 0x00

        ~NormalControl();
        void execute();
        void checkCamera();
    };

    extern NormalControl gNormalControl;
}
