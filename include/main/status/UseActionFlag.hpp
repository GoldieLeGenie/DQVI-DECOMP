#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status
{
    struct CharacterStatus;

    // DQ VI: the statics are the iOS ones; only the ones the code reads have their names, the others are
    // named by their offset in the .bss (from 0x020d5fc8)
    struct UseActionFlag {
        static const unsigned int FLAG_BREAK_PRAY_RING = 0x1;
        static const unsigned int FLAG_FAILED_NO_USE_MP = 0x2;
        static const unsigned int FLAG_CALLFRIEND = 0x4;
        static const unsigned int FLAG_ZAORARU_INVALID = 0x8;

        static int callFriendIndex_;                    // 0x00
        static dss::Flag flag_;                         // 0x04
        static int unk_08_;
        static int unk_0C_;
        static int unk_10_;
        static int callFriendGroup_;                    // 0x14
        static int unk_18_;
        static int unk_1C_;
        static int unk_20_;
        static int unk_24_;
        static int unk_28_;
        static CharacterStatus* unk_2C_;                // the second macro target of the result messages
        static int unk_30_;
        static int unk_34_;
        static int eventBattle_;
        static int unk_3C_;
        static int unk_40_;
        static int maneManeGroup_;                      // the group the Mane Mane actor had chosen
        static dss::FlagArray<32> shovePlayerIndex_;    // 0x48 the players shoved away (by player index)
        static int unk_4C_;
        static int workParam_[4];                       // 0x50
        static short execActionCount_[540];             // 0x60

        UseActionFlag();
        ~UseActionFlag();
        static void clear();
        static void setFailedNoUseMp(bool flag);
        static void setCallFriend(bool flag, int monsterGroup, int monsterIndex);
        static bool isCallFriend();
        static int getCallFriendMonsterGroup();
        static int getCallFriendMonsterIndex();
        static void addExecActionCount(int actionIndex);
        static void clearExecActionCount();
    };
} // namespace status
