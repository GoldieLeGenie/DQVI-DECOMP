#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"

// one entry per excel table: how the table is loaded
struct ExcelBinaryInfo {
    int uic_;                                   // 0x0
};

namespace dq6 {
namespace level {
    struct EncountSeaTile1 {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountSeaTile2 {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountTile1 {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountTile2 {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountTile3 {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountFairyTile {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };
    struct EncountDarkTile {
        unsigned char* tile_;                   // 0x0

        static const int ID_;
        static const unsigned int width_;
        static const unsigned int height_;
        static DataObject data_;

        unsigned char getTile(unsigned int x, unsigned int y);
    };

    struct LevelData {
        DataObject info_;                       // 0x00
        // encount tile id of each block of the world maps (read by btl::EncountTile)
        unsigned char* encountFieldUp_;         // 0x10
        unsigned char* encountSeaUp_;           // 0x14
        unsigned char* encountFieldDown_;       // 0x18
        unsigned char* encountSeaDown_;         // 0x1C
        unsigned char* encountFieldMiddle1_;    // 0x20
        unsigned char* encountSeaBottom_;       // 0x24

        LevelData();
        ~LevelData();
        void setup();
        int getLoadType(int index);
        void setupBattle();
        void cleanupBattle();
        void setupField();
        void cleanupField();
        void setupTown();
        void cleanupTown();
    };

    extern LevelData levelData;

    extern const unsigned char EncountTile1_array[260];
    extern const unsigned char EncountTile2_array[260];
    extern const unsigned char EncountTile3_array[260];
    extern const unsigned char EncountSeaTile1_array[260];
    extern const unsigned char EncountSeaTile2_array[260];
    extern const unsigned char EncountDarkTile_array[20];
    extern const unsigned char EncountFairyTile_array[20];
}
}
