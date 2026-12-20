#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"

namespace cmn
{
    struct PlayerManager {
        static const int SCRIPT_SEARCH_OBJECT_NUM = 16;

        // vtable                               // 0x00 (0x020a0dfc)
        int charaColl_;                         // 0x04 (DQ VI: no flagMapLink_)
        MoveBase scriptMove_;                   // 0x08
        int scriptSearchUid_[SCRIPT_SEARCH_OBJECT_NUM]; // 0x54
        int talkRefresh_;                       // 0x94

        static int locked_;

        PlayerManager();
        ~PlayerManager();
        static void setLock(bool flag);
        static bool isLock();
        void setScriptSearchObject(int uid);
        void delScriptSearchObject(int uid);
        void resetTalkRefresh();
        void setTownCharaColl(bool charaColl);
        // DQ VI vtable (0x020a0e04): 26 slots, names known for the ones used so far
        virtual void setPosition(dss::Fix32Vector3& position) = 0;     // 0x00
        virtual dss::Fix32Vector3& getPosition() = 0;                  // 0x04
        virtual short getDirection() = 0;                              // 0x08
        virtual void setDirection(short direction) = 0;                // 0x0C
        virtual void resetParty() = 0;                                 // 0x10
        virtual void requestCharacterReload() = 0;                                 // 0x14
        virtual int getPartyDrawCount() = 0;                           // 0x18
        virtual void resetDrawPartyCount() = 0;                        // 0x1C
        virtual void setPartyDrawOne() = 0;                            // 0x20
        virtual void setDrawPartyNone() = 0;                           // 0x24
        virtual void setAnimation(int flag) = 0;                       // 0x28
        virtual void setDistance() = 0;                                      // 0x2C
        virtual void setMemberColor(int index, unsigned short color) = 0; // 0x30
        virtual unsigned short getDamageColor(int type) = 0;           // 0x34
        virtual void changePlayerPose(int index, int charaIndex) = 0;  // 0x38
        virtual void changeAllPartyPose(int pose) = 0;                                 // 0x3C
        virtual void setMoveToFirstFlag() = 0;                         // 0x40
        virtual bool getMoveToFirstFlag() = 0;                         // 0x44
        virtual bool isEqalNextPos(int index) = 0;                     // 0x48
        virtual bool checkScriptSearch() = 0;                          // 0x4C
        virtual void resetAlpha() = 0;                                 // 0x50
        virtual void setPartyDrawAlpha(int index, char alpha) = 0;                                 // 0x54
        virtual char getPartyDrawAlpha(int index) = 0;                 // 0x58
        virtual void setAlphaAll(char alpha) = 0;                                 // 0x5C
        virtual void addPartyDrawAlpha(int index, char alpha) = 0;     // 0x60
        virtual void setStartEraseParty() = 0;                                 // 0x64
    };
} // namespace cmn
