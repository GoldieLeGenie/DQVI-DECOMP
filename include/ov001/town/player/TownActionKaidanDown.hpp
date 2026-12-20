#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownActionKaidan.hpp"

namespace twn {
    // DQ VI: walking down a staircase (the down part of the DQ V TownActionKaidan), vtable 0x02156b34
    struct TownActionKaidanDown : TownActionBase {
        TownKaidan downKaidan_;                     // 0x0C
        TownKaidan upKaidan_;                       // 0x40
        int kaidanBackWall_;                        // 0x74
        dss::Fix32 kaidanMaxH_;                     // 0x78
        dss::Fix32 downKaidanFixY_;                 // 0x7C
        int side1Wall_;                             // 0x80
        dss::Fix32Vector3 side1WallLine_;           // 0x84
        dss::Fix32Vector3 side1WallNormal_;         // 0x90
        int side2Wall_;                             // 0x9C
        dss::Fix32Vector3 side2WallLine_;           // 0xA0
        dss::Fix32Vector3 side2WallNormal_;         // 0xAC
        dss::Fix32Vector3 kaidanArea_[2];           // 0xB8

        static const dss::Fix32 kaidanSideFix;
        static const dss::Fix32 startSearchLen;

        virtual void execute();
        virtual void setupAction();
        void setKaidanArea(int polyNo);
        bool setSideFix(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, dss::Fix32Vector3& center, dss::Fix32Vector3& sideLine, dss::Fix32Vector3& sideNormal);
        void setPlayerFixPosition(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos);
    };
}
