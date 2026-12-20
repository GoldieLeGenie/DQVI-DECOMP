#include "main/status/UseActionFlag.hpp"

// the static initializer calls the constructor (weak copy in BaseActionStatus.cpp)
template <>
dss::BitFlag<unsigned int>::BitFlag();

// DQ VI: this definition order gives the .bss layout of the ROM (the statics are not laid out in definition order)
dss::Flag status::UseActionFlag::flag_;
short status::UseActionFlag::execActionCount_[540];
dss::FlagArray<32> status::UseActionFlag::shovePlayerIndex_;
int status::UseActionFlag::maneManeGroup_;
int status::UseActionFlag::unk_40_;
int status::UseActionFlag::unk_3C_;
int status::UseActionFlag::eventBattle_;
int status::UseActionFlag::workParam_[4];
int status::UseActionFlag::unk_30_;
status::CharacterStatus* status::UseActionFlag::unk_2C_;
int status::UseActionFlag::unk_28_;
int status::UseActionFlag::unk_24_;
int status::UseActionFlag::unk_4C_;
int status::UseActionFlag::unk_1C_;
int status::UseActionFlag::unk_18_;
int status::UseActionFlag::unk_34_;
int status::UseActionFlag::unk_10_;
int status::UseActionFlag::unk_20_;
int status::UseActionFlag::unk_08_;
int status::UseActionFlag::callFriendGroup_;
int status::UseActionFlag::unk_0C_;
int status::UseActionFlag::callFriendIndex_;

THUMB void status::UseActionFlag::clear()
{
    flag_.clear();
    unk_40_ = 0;
    unk_3C_ = 0;
    unk_34_ = 0;
    unk_4C_ = 0;
    maneManeGroup_ = 0;
    unk_24_ = 0;
    unk_20_ = 0;
    shovePlayerIndex_.clear();
}

THUMB void status::UseActionFlag::setFailedNoUseMp(bool flag)
{
    if (flag) {
        flag_.set(FLAG_FAILED_NO_USE_MP);
    } else {
        flag_.remove(FLAG_FAILED_NO_USE_MP);
    }
}

THUMB void status::UseActionFlag::setCallFriend(bool flag, int monsterGroup, int monsterIndex)
{
    if (flag) {
        flag_.set(FLAG_CALLFRIEND);
    } else {
        flag_.remove(FLAG_CALLFRIEND);
    }
    callFriendGroup_ = monsterGroup;
    callFriendIndex_ = monsterIndex;
}

THUMB bool status::UseActionFlag::isCallFriend()
{
    return flag_.check(FLAG_CALLFRIEND);
}

THUMB int status::UseActionFlag::getCallFriendMonsterGroup()
{
    return callFriendGroup_;
}

THUMB int status::UseActionFlag::getCallFriendMonsterIndex()
{
    return callFriendIndex_;
}

THUMB void status::UseActionFlag::addExecActionCount(int actionIndex)
{
    execActionCount_[actionIndex]++;
}

THUMB void status::UseActionFlag::clearExecActionCount()
{
    for (int i = 0; i < 540; i++) {
        execActionCount_[i] = 0;
    }
}

// not original: the static initializer calls the constructors, and the FlagArray one is compiled
// (with BitFlag's inlined) before that
template struct dss::FlagArray<32>;
#pragma dont_inline on
