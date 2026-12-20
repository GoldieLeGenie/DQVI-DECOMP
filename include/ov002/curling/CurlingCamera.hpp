#pragma once
#include <globaldefs.h>
#include "main/dss/Camera.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): the camera of the curling, following the stone
    struct CurlingCamera {
        dss::DualCamera camera_;             // 0x000
        int endCamera_;                         // 0x110 moving to the end camera
        int linearMove_;                        // 0x114 target moving from moveStart_ to moveEnd_
        int moveFrame_;                         // 0x118
        int moveCount_;                         // 0x11C
        int moveSpeed_;                         // 0x120 frames per step (2: fast)
        dss::Fix32Vector3 moveStart_;           // 0x124
        dss::Fix32Vector3 moveEnd_;             // 0x130

        CurlingCamera();
        ~CurlingCamera();
        static CurlingCamera* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void setLinearMove(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int frame);
        void abortLinearMove();
        void setCameraFast(bool fast);
        void setEndCamera();
        void resetMoveFlag();
        bool isEndCamera();
    };
}
