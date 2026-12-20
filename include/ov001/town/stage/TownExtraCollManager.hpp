#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace twn {
    struct TownExtraCollLinkData {
        int type;                               // 0x00
        int id;                                 // 0x04
        int objectId;                           // 0x08
        int flag;                               // 0x0C
        dss::Fix32Vector3 position;             // 0x10 DQ VI: last position (the box is moved when it changes)
    };

    struct TownExtraCollManager {
        static const int EXTRA_COLL_COUNT_MAX = 32;
        static const int RECT_COLL_COUNT_MAX = 4;

        TownExtraCollLinkData extraCollData_[EXTRA_COLL_COUNT_MAX];   // 0x000
        int extraCollCount_;                                        // 0x380
        dss::Rectangle<dss::Fix32> rect_[RECT_COLL_COUNT_MAX];      // 0x384
        int rectCollCount_;                                         // 0x3C4

        static dss::Fix32 sleepCharaW;
        static dss::Fix32 sleepCharaH;
        static dss::Fix32 sleepCharaY;

        ~TownExtraCollManager();
        static TownExtraCollManager& getSingleton();
        void setup();
        void resetCharaColl(int charaNo, int type);
        void addCharacterColl(int ctrl, int type);   // DQ VI: the box size comes from the CharaData record
        int isExtraCollChara(int objectNo, int& charaNo);
        void addSleepChara(int charaNo);
        void addMoveColl(int charNo, int type, dss::Fix32Vector3& nextPos);
        bool checkInArea(dss::Fix32Vector3& pos);
        void setCheckArea(dss::Fix32 a, dss::Fix32 b, dss::Fix32 c, dss::Fix32 d);
    };
}
