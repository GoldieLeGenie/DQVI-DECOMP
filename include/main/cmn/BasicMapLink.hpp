#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn {
    // DQ VI (iOS BasicMapLink): replaces DQ V's ExtraMapLink
    enum LINK_TYPE {
        LINK_DEFAULT = 0,
        LINK_TOWN_TO_TOWN = 1,
        LINK_TOWN_TO_FIELD = 2,
        LINK_FIELD_TO_TOWN = 3,
        NOT_LINK_THIS_TOWN = 4,
        LINK_EXTRA_TOWN = 5,                    // setDirectLinkTownPosition
        EXIT_TOWN = 6,                          // setDirectLinkTownSurface
        RECT_FIELD_TO_TOWN = 7,
        LINK_FIELD_ABS_POS = 8,                 // setDirectFieldPosition, rect links to the field
        LINK_FIELD_TO_FIELD = 9,                // cmd_set_field_to_field_link
        LINK_TOWN_OFFSET = 10,
        LINK_TOWN_TO_TOWN_OFFSET = 11,
    };

    enum LINK_WHERE_TO {
        LINK_TO_TOWN = 0,
        LINK_TO_FIELD = 1,
    };

    struct MAP_LINK_DATA {
        dss::Fix32Vector3 offsetData;           // 0x00
        LINK_TYPE type;                         // 0x0C
        int nowId;                              // 0x10
        int nextId;                             // 0x14
        short nowMapNameId;                     // 0x18
        short nextMapNameId;                    // 0x1A
    };

    struct RECT_LINK_DATA {
        int type;                               // 0x00
        int nowId;                              // 0x04
        int nextId;                             // 0x08
        int nextMapNameId;                      // 0x0C
        dss::Fix32Vector3 posTopLeft;           // 0x10
        dss::Fix32Vector3 posBottomRight;       // 0x1C
        dss::Fix32Vector3 nextPos;              // 0x28
    };

    struct BasicMapLink {
        static const int NULL_SYMBOL_COUNT = 50;
        static const int LINK_DATA_COUNT = 30;
        static const int RECT_LINK_COUNT = 5;

        short nullSymbol_[NULL_SYMBOL_COUNT];   // 0x000
        int nullSymbolCount_;                   // 0x064
        MAP_LINK_DATA mapLinkData_[LINK_DATA_COUNT]; // 0x068
        int mapLinkDataCount_;                  // 0x3B0
        RECT_LINK_DATA rectLinkData_[RECT_LINK_COUNT]; // 0x3B4
        int rectLinkCount_;                     // 0x4B8
        int unused_4bc;                            // 0x4BC
        int linkType_;                          // 0x4C0
        int unused_4c4;                            // 0x4C4
        dss::Fix32Vector3 offset_;              // 0x4C8
        dss::Fix32Vector3 linkPos_;             // 0x4D4
        int unused_4e0;                            // 0x4E0
        int moveLink_;                          // 0x4E4 1 while the player stands on the link that was taken
        short linkDir_;                         // 0x4E8

        void setup();
        void execMapLink(LINK_WHERE_TO where, int index, int mapNameId);
        dss::Fix32Vector3& getLinkEndPosition(dss::Fix32Vector3& pos);
        short getLinkEndDirection(short dir);
        int checkFieldChangeLink(int symbol);
        void setDirectLinkTownSurface(int mapNameId, int exitIndex);
        void setDirectLinkTownPosition(int mapNameId, dss::Fix32Vector3& pos, short dir);
        void changeLinkData(int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId,
                            dss::Fix32Vector3& offset);
        void changeLinkData(int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId);
        int checkTownChangeLink(int surface);
        void setDirectFieldSymbol(int symbol, dss::Fix32Vector3& pos);
        void setTownINN();
        void setMonstarBookLink();
        int getFieldTypeBySurface(int surface);
        void eraseSurface(int surface, LINK_TYPE type, int mapNameId);
        int getFieldTypeBySymbol(int symbol);
        int checkFieldRectLinkNumber(dss::Fix32Vector3& pos);
        int checkFieldRectLinkByType(dss::Fix32Vector3& pos, int type);
        bool checkEraseSymbolNumber(int symbol);
        bool checkChangeLinkSymbolNumber(int symbol);
        void setDirectFieldPosition(int fieldType, dss::Fix32Vector3& pos, short dir);
        void setRuraLink();
        void setData(int index, int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId,
                     dss::Fix32Vector3& offset);
        int townPlayerMoveLink();
        int fieldPlayerMoveLink();
        bool isSymbolWalkTypeEnable(int symbol);
        void setNullSymbol(int symbol);
        bool checkNullSymbol(int symbol);
        void clearNullSymbol();
        int isSpecialLinkSymbol(int symbol);
    };

    extern BasicMapLink g_BasicMapLink;
}
