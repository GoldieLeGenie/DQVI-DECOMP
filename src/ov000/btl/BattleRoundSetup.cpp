#pragma ipa file
#include "ov000/btl/BattleRoundSetup.hpp"
#include "ov000/btl/BattleActorManager.hpp"

#pragma thumb on

void btl::BattleRoundSetup::initialize_user()
{
    BattleActorManager::getSingleton()->selectActor();
    BattleActorManager::getSingleton()->setActorOrder(false);
    for (int i = 0; i < 4; i++) {
        resister(i, (BaseTask*)BattleActorManager::getSingleton());
    }
}

void btl::BattleRoundSetup::terminate_user()
{
    BattleActorManager::getSingleton()->setActorAction();
    BattleActorManager::getSingleton()->setActorOrder(true);
}

void btl::BattleRoundSetup::initialize()
{
}

void btl::BattleRoundSetup::terminate()
{
}

void btl::BattleRoundSetup::execute()
{
}

int btl::BattleRoundSetup::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
