#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace dq6 {
    enum LandType {
        Sea = 0,
        Desert = 1,
        Mountain = 2,
        Lock = 3,
        Pond = 4,
        Bush = 5,
        Field = 6,
        Forest = 7,
        Floor = 8,
        Island = 9,
    };

    namespace level {
        struct FloorParam;
        struct BattleMap;
    }
}

namespace status {
    // DQ VI: setup takes the map id; the floor parameters set the flags (setupFloor)
    struct StageAttribute {
        static const int FLAG_TIMEZONE = 0x1;
        static const int FLAG_MAPICON = 0x2;
        static const int FLAG_SHOPICON = 0x4;
        static const int FLAG_CAMERAICON = 0x8;
        static const int FLAG_RULA = 0x10;
        static const int FLAG_RIREMITO = 0x20;
        static const int FLAG_LANARUTA = 0x40;
        static const int FLAG_BASHA_ENTER = 0x80;
        static const int FLAG_BASHA_ENABLE = 0x100;
        static const int FLAG_ENCOUNT = 0x200;
        static const int FLAG_EVENT_ENCOUNT = 0x400;
        static const int FLAG_RULA_DISABLE = 0x800;
        static const int FLAG_RIREMITO_DISABLE = 0x1000;
        static const int FLAG_ABORT_SAVE = 0x20000;
        static const int FLAG_OOGOE = 0x40000;              // floor param byte_1 bit 0
        static const int FLAG_SHOP_LIST_DISABLE = 0x80000;
        static const int FLAG_HIDDEN_CHARA_ALT1 = 0x100000;            // floor param byte_1 bits 2-3 == 1
        static const int FLAG_HIDDEN_CHARA_ALT2 = 0x200000;            // floor param byte_1 bits 2-3 == 2
        static const int FLAG_OPEN_MENU_DISABLE = 0x2000000;
        static const int FLAG_IKADA_AREA = 0x4000000;
        static const int FLAG_DISABLE_GROUND = 0x10000000;
        static const int FLAG_ENABLE_GROUND_FAILED = 0x20000000;
        static const int FLAG_KEEP_MODEL_TEXTURE = 0x40000000;        // floor param byte_1 bit 1

        dss::Flag flag_;                        // 0x00
        char mapName_[32];                      // 0x04
        int normalBtlMapIndex_;                 // 0x24
        int eventBtlMapIndex_;                  // 0x28
        int btlMapIndex_;                       // 0x2C battle map in use (normal, or the event one after setEvBtlMapToBtlMap)
        char* map_;                             // 0x30
        char btlMapName_[32];                   // 0x34
        unsigned short battleBackColor_;        // 0x54
        char* btlMap_;                          // 0x58
        char evBtlMapName_[32];                 // 0x5C
        char* evBtlMap_;                        // 0x7C
        int mapCorrectIndex_;                   // 0x80
        int shopDataIndex_;                     // 0x84
        int furnitureIndex_;                    // 0x88
        int timestop_;                          // 0x8C
        int unknown90_;                         // 0x90
        int unknown94_;                         // 0x94
        int field_;                             // 0x98 1: set up by setupField
        int fieldType_;                         // 0x9C setupField argument

        static int toramana_;

        StageAttribute();
        ~StageAttribute();
        void initialize();
        void setup(int mapId, int areaIndex);
        void setupField(int fieldType, int mapId);
        void setupFloor(int mapId);
        void cleanup();
        void setTimeZoneEnable(int flag);
        bool isTimeZoneEnable() const;
        bool isEnableGroundFailed() const;
        int getMapCorrectIndex();
        void setMapIcon(int flag);
        bool isMapIcon() const;
        void setShopIcon(int flag);
        bool isShopIcon() const;
        void setCameraIcon(int flag);
        bool isCameraIcon() const;
        bool isRula() const;
        void setRulaDisable(int flag);
        bool isRulaDisable() const;
        bool isRiremito() const;
        void setRiremitoDisable(int flag);
        bool isRiremitoDisable() const;
        void setShopListDisable(int flag);
        bool isShopListDisable() const;
        void setOpenMenuDisable(int flag);
        bool isOpenMenuDisable() const;
        void setCarriageEnter(int flag);
        bool isCarriageEnter() const;
        void setCarriageEnable(int flag);
        bool isCarriageEnable() const;
        void setEncount(int flag);
        bool isEncount() const;
        void setOogoe(int flag);
        bool isOogoe() const;
        void setHiddenCharaAlt1(int flag);
        bool isHiddenCharaAlt1() const;
        void setHiddenCharaAlt2(int flag);
        bool isHiddenCharaAlt2() const;
        void setAbortSave(int flag);
        void setIkadaArea(int flag);
        void setDisableGround(int flag);
        bool isDisableGround() const;
        void setEnableGroundFailed(int flag);
        bool isKeepModelTexture() const;
        void setKeepModelTexture(int flag);
        static void setToramana(int flag);
        static int isToramana();
        int getTimestopFlag();
        void setTimestopFlag(int flag);
        void setBtlMapName(const char* name);
        void setBtlMapNameOnField(int fieldType, int land);
        char* getBtlMapName();
        char* getEvBtlMapName();
        void setEvBtlMapToBtlMap();
        void setMapName(const char* name);
        char* getMapName() const;
        unsigned short getBattleMapBackColor();
        void setBtlMapIndex(int index);
        void setEvBtlMapIndex(int index);
        int getShopDataIndex();
        void setShopDataIndex(int index);
        static dq6::level::BattleMap* getBattleMap(int battleIndex);
    };

    extern StageAttribute g_StageAttribute;
}
