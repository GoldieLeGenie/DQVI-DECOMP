#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"

namespace fld
{
    // DQ VI (iOS fld::FieldCollMap): one collision bit map, data/FIELD/COLLMAP/%s.bin (0x28 bytes)
    struct FieldCollMap {
        struct Header {
            int blockCount_;                         // 0x00
            short width_;                       // 0x04 in blocks
            short height_;                      // 0x06
        };

        int type_;                              // 0x00 dq6::COLLMAP_TYPE
        int fieldType_;                         // 0x04
        int blockW_;                            // 0x08
        int blockH_;                            // 0x0C
        Header* header_;                        // 0x10
        char* bits_;                            // 0x14 one bit per block, set: the block can be entered
        DataObject data_;                       // 0x18

        FieldCollMap();
        void setup(int type, int fieldType, char* name);
        bool isEnable(int x, int y);
        void setEnable(int x, int y, int flag);
        void cleanup();
        void reload(int type, int fieldType, char* name);
    };

    // DQ VI (iOS fld::CollMapChangeInfo): the collision blocks changed by the scripts, applied again when a
    // collision map is loaded
    struct CollMapChangeInfo {
        enum { CHANGE_MAX = 8 };

        struct Data {
            int type_;                          // 0x00
            int fieldType_;                     // 0x04
            int flag_;                          // 0x08
            int x_;                             // 0x0C
            int y_;                             // 0x10
        };

        Data data_[CHANGE_MAX];                 // 0x00
        int count_;                             // 0xA0

        void initialize();
        void setData(int type, int fieldType, int x, int y, int flag);
        void setCollMap(FieldCollMap* map);
    };

    // DQ VI (iOS fld::FieldCollMapUtility)
    struct FieldCollMapUtility {
        // name of the collision map file: <type>_<field><sub>, e.g. wlk_fieldu_a
        static bool getCollmapName(int type, int fieldType, char* name);
    };

    // DQ VI (iOS FieldCollMapManager): keeps the field symbols whose collision is erased
    struct FieldCollMapManager {
        enum { MAP_MAX = 2, KANBAN_MAX = 16, ERASE_MAX = 16 };

        FieldCollMap* moveColl_;                // 0x000 collision map of the player's move
        FieldCollMap* searchColl_;              // 0x004 collision map of the last isEnable
        FieldCollMap map_[MAP_MAX];             // 0x008
        CollMapChangeInfo changeInfo_;          // 0x058
        int kanbanCount_;                       // 0x0FC
        dss::Fix32Vector3 kanban_[KANBAN_MAX];  // 0x100 signboard symbols (FieldSymbolData type 0xB)
        int eraseSymbol_[ERASE_MAX];            // 0x1C0
        int eraseCount_;                        // 0x200

        static FieldCollMapManager* getSingleton();     // 0x02137e0c
        void initialzie();                              // iOS spelling
        void terminate();
        bool isEnable(int type, int fieldType, int x, int y);   // 0x02137f8c
        bool isMoveEnable(int x, int y);                  // 0x02137fc8
        bool isEnable(int type, int fieldType, const dss::Fix32Vector3& pos, dss::Fix32 r);   // 0x02137fd4
        void stageColl(int type, dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r, int flag); // 0x02138208
        void setupSearchCollMap(int type, int fieldType); // 0x021382b4
        void setupMoveCollMap(int type, int fieldType);   // 0x02138358
        void changeColl(int type, int fieldType, int x, int y, int flag);  // 0x021383e0
        dss::Fix32Vector3 symbolCompute(dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r, int flag); // 0x02138410
        dss::Fix32Vector3 collMapCompute(dss::Fix32Vector3& nextPos, dss::Fix32Vector3& nowPos, dss::Fix32 r); // 0x02138464
        void pushEraseCollSymbol(int uid);              // 0x021389b8
        void popEraseCollSymbol(int uid);               // 0x021389f8
        bool isEraseCollSymbol(int uid);                // 0x02138a50
        bool checkKanban(const dss::Fix32Vector3& pos); // 0x02138a7c
        bool checkSeaToDownKanban(const dss::Fix32Vector3& pos); // 0x02138af4
    };
} // namespace fld
