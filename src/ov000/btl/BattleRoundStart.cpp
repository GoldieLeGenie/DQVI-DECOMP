#pragma ipa file
#include "ov000/btl/BattleRoundStart.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

void btl::BattleTaskCallFriend::initialize()
{
    bool enable = true;
    int group = status::UseActionFlag::getCallFriendMonsterGroup();
    int index = status::UseActionFlag::getCallFriendMonsterIndex();
    if (!BattleMonsterDraw2::getSingleton().isCallFriend(index)) {
        status::UseActionFlag::setCallFriend(false, 0, 0);
        enable = false;
    }
    if (group == -1) {
        bool found = false;
        if (status::g_Monster.getMonsterCountInGroupAlive(0) == 0) {
            group = 0;
            found = true;
        } else if (status::g_Monster.getMonsterCountInGroupAlive(1) == 0) {
            group = 1;
            found = true;
        } else if (status::g_Monster.getMonsterCountInGroupAlive(2) == 0) {
            group = 2;
            found = true;
        } else if (status::g_Monster.getMonsterCountInGroupAlive(3) == 0) {
            group = 3;
            found = true;
        }
        if (!found) {
            enable = false;
        }
    }
    if (!enable) {
        BattleMessage::setMessage(0xc3ba4, 0, 0, 0, true);
        BattleAutoFeed::setCursor();
        BattleAutoFeed::setMessage();
        return;
    }
    status::UseActionFlag::setCallFriend(false, 0, 0);
    int monster = status::g_Monster.add(group, index, false);
    short hp = status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().getHpMax() * (short)(DssRand::rand(25) + 76) / 100;
    if (hp == 0) {
        hp = 1;
    }
    status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().setHp(hp);
    status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().setStatusChangeRelease(true);
    int ctrl = status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().drawCtrlId_;
    BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(0x20);
    if (status::g_Monster.isSingled(index)) {
        TextAPI::setMACRO0(0x12, 0x60000000, index);
    } else {
        status::MonsterStatus& status = status::g_Monster.getMonsterStatus(monster);
        TextAPI::setMACRO0(0x12, 0x60000000, index, status.sortIndex_);
    }
    BattleMessage::setMessage(0xc3ba2, 0, 0, 0, true);
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

int btl::BattleTaskCallFriend::isEnd()
{
    return BattleAutoFeed::isEndResultMessage();
}

void btl::BattleRoundStart::initialize_user()
{
    if (status::UseActionFlag::isCallFriend()) {
        resister(0, &callFriend_);
    }
}

void btl::BattleRoundStart::terminate_user()
{
}

int btl::BattleRoundStart::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
