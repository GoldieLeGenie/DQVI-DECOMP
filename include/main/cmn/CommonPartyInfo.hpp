#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn
{
    enum PARTY_RIDE_ON_TYPE {
        RIDE_ON_NONE = 0,
        RIDE_ON_TOWN_BALLOON = 1,
        RIDE_ON_SHIP_IKADA = 2,
        RIDE_ON_CARPET = 3,
        RIDE_ON_CASTLE = 4,
        RIDE_DRAGON = 5,
    };

    enum MENU_ACTION {
        MENU_ACTION_NONE = 0,
        MENU_RURA_SUCCESS = 1,
        MENU_RURA_FAILED = 2,
        MENU_RURA_AFTER = 3,
        MENU_RIREMIT = 4,
        MENU_RANARUTA = 5,
        MENU_TALK = 6,
        MENU_SEARCH = 7,
        MENU_KIMERA = 8,
        MENU_SORATOBU_START = 9,
        MENU_SORATOBU_SWITCH = 10,
        MENU_SORATOBU_END = 11,
        TABI_LINK = 12,
        RANA_START = 13,
        MAGIC_CARPET = 14,
        MASTER_DRAGON = 15,
        MASTER_DRAGON_DIRECT = 16,
        TENKU_CASTLE = 17,
        TRUCK_LINK = 18,
        SCOPE = 19,
        BALLON_HORN = 20,
    };

    // DQ VI: a much smaller structure (0x84 bytes, 0x02125090); ActionBase::position_ and dirIdx_ refer to
    // position_ and dirIdx_
    struct CommonPartyInfo {
        dss::Fix32Vector3 position_;            // 0x00
        dss::Fix32Vector3 startPos_;            // 0x0C
        dss::Fix32Vector3 iceStartPos_;               // 0x18
        int menuAction_;                     // 0x24 cmn::MENU_ACTION asked by the menu (search, talk...)
        int rideOnType_;                          // 0x28
        int prevLocation_;                      // 0x2C set when entering the casino
        int playerMoved_;                          // 0x30
        int isOnIce_;                          // 0x34
        int keepRideOn_;                          // 0x38
        int isClimbing_;                          // 0x3C
        int playFallSe_;                             // 0x40 1
        int ctrlID_;                            // 0x44 character the player talks to (materiel menu owner)
        int iceCount_;                             // 0x48
        int climbSurfaceId_;                             // 0x4C -1
        int drawSelfChara_;                             // 0x50
        short dirIdx_;                          // 0x54
        int unused_58;                          // 0x58
        int unused_5c;                          // 0x5C
        int unused_60;                          // 0x60
        int unused_64;                          // 0x64
        int unused_68;                          // 0x68
        int widenSymbolSearch_;                             // 0x6C
        int unused_70;                             // 0x70
        int unused_74;                             // 0x74 1
        int unused_78;                             // 0x78 -1
        int unused_7c;                             // 0x7C -1
        int unused_80;                             // 0x80 100

        CommonPartyInfo();
        short& getDirIdx2();
        void initialize();
        void callCarriage();
        int isAbortSaveTown();
        int isAbortSaveDungeon();
    };

    extern CommonPartyInfo g_cmnPartyInfo;
} // namespace cmn
