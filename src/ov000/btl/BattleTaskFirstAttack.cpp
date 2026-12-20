#pragma ipa file
#include "ov000/btl/BattleTaskFirstAttack.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/menu/BattleMenu.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

btl::BattleTaskFirstAttack btl::g_BattleTaskFirstAttack;

void btl::BattleExecFirstAttack::initialize()
{
    int type;
    messageShown_ = 0;
    FirstAttack firstAttack = BattleActorManager::getSingleton()->getFirstAttack();
    if (firstAttack == FirstAttackPlayer) {
        type = DssRand::rand(2);
    } else if (firstAttack == FirstAttackMonster) {
        gBattleMenuSub_HISTORY.history_ = 1;
        type = DssRand::rand(2) + 2;
    } else {
        return;
    }
    BattleMessage::openEncountMessage();
    s_draw->waitRequest_ = 2;
    int message = 0;
    int callType = status::g_Monster.getMonsterCallType();
    switch (type) {
    case 0:
        if (callType == 0) {
            message = 0xc38f2;
        }
        if (callType == 1) {
            message = 0xc38f4;
        }
        if (callType == 2) {
            message = 0xc38f6;
        }
        break;
    case 1:
        if (callType == 0) {
            message = 0xc38f8;
        }
        if (callType == 1) {
            message = 0xc38fa;
        }
        if (callType == 2) {
            message = 0xc38fc;
        }
        break;
    case 2:
        if (callType == 0) {
            message = 0xc38fe;
        }
        if (callType == 1) {
            message = 0xc3900;
        }
        if (callType == 2) {
            message = 0xc3902;
        }
        break;
    case 3:
        if (callType == 0) {
            message = 0xc3904;
        }
        if (callType == 1) {
            message = 0xc3906;
        }
        if (callType == 2) {
            message = 0xc3908;
        }
        break;
    }
    if (callType == 2) {
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
    } else {
        TextAPI::setMACRO0(0xd, 0x60000000, status::g_Monster.getMonsterCallIndex());
    }
    BattleMessage::addEncountMessage(message);
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
    BattleAutoFeed::setEncountMessage();
    messageShown_ = 1;
}

int btl::BattleExecFirstAttack::isEnd()
{
    if (BattleAutoFeed::isEndEncountMessage() || messageShown_ == 0) {
        return true;
    }
    return false;
}

void btl::BattleTaskFirstAttack::initialize_user()
{
    resister(0, &exec_);
}

void btl::BattleTaskFirstAttack::terminate_user()
{
}

int btl::BattleTaskFirstAttack::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
