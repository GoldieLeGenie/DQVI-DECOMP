#pragma once
#include <globaldefs.h>
#include "main/dss/Camera.hpp"

namespace book
{
    struct BookCamera {
        FreeCamera camera_;                      // 0x00

        BookCamera();
        ~BookCamera();
        static BookCamera& getSingleton();
        void initialize();
        void terminate();
        void draw();
        dss::Camera& getCamera();
    };
} // namespace book
