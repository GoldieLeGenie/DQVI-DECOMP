#pragma ipa file
#include "ov000/btl/BattleStartTask.hpp"

#pragma thumb on

void btl::BattleStartTask::initialize_user()
{
    encount_.clear();
    resister(0, &encount_);
    firstAttack_.clear();
    resister(1, &firstAttack_);
    status_.clear();
    resister(2, &status_);
    sleep_.clear();
    resister(3, &sleep_);
}

void btl::BattleStartTask::terminate_user()
{
}
