#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"

namespace dq6 {
namespace level {
    // DQ VI (iOS dq6::level::EncountTileBottomSea): encount tile id of each block, data/leveldata/dq6ds_encount_tile_bottomsea.dat
    struct EncountTileBottomSea {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[260];

        void setup();
        void cleanup();
    };

    // DQ VI (iOS dq6::level::EncountTileDown): encount tile id of each block, data/leveldata/dq6ds_encount_tile_down.dat
    struct EncountTileDown {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[260];

        void setup();
        void cleanup();
    };

    // DQ VI (iOS dq6::level::EncountTileDownSea): encount tile id of each block, data/leveldata/dq6ds_encount_tile_downsea.dat
    struct EncountTileDownSea {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[260];

        void setup();
        void cleanup();
    };

    // DQ VI (iOS dq6::level::EncountTileMiddle1): encount tile id of each block, data/leveldata/dq6ds_encount_tile_middle1.dat
    struct EncountTileMiddle1 {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[148];

        void setup();
        void cleanup();
    };

    // DQ VI (iOS dq6::level::EncountTileUp): encount tile id of each block, data/leveldata/dq6ds_encount_tile_up.dat
    struct EncountTileUp {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[260];

        void setup();
        void cleanup();
    };

    // DQ VI (iOS dq6::level::EncountTileUpSea): encount tile id of each block, data/leveldata/dq6ds_encount_tile_upsea.dat
    struct EncountTileUpSea {
        unsigned char* tile_;                   // 0x0

        static const unsigned int height_;
        static const unsigned int width_;
        static const char* filename_;
        static DataObject data_;
        static unsigned char dataRegion[260];

        void setup();
        void cleanup();
    };

}
}
