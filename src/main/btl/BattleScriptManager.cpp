#include "main/btl/BattleScriptManager.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptFlagCommand.hpp"
#include "main/status/BattleResult.hpp"


inline int status::BattleResult::isPlayerVictory()
{
    return playerVictory_;
}

btl::BattleScriptManager btl::gBattleScriptManager;

#pragma thumb on
btl::BattleScriptManager::BattleScriptManager()
{
    setDataInit_ = 0;
}

void btl::BattleScriptManager::clear()
{
    setDataInit_ = 0;
    for (int i = 0; i < SET_BATTLE_END_FLAG_COUNT; i++) {
        flagInfo_[i].flagNo = 0;
        flagInfo_[i].flagType = 0;
        flagInfo_[i].type = 0;
    }
}

void btl::BattleScriptManager::setScriptBattleResult(int flagType, int flagNo, int victory)
{
    flagInfo_[victory].flagNo = flagNo;
    flagInfo_[victory].flagType = flagType;
    switch (victory) {
    case 0:
        setDataInit_ |= 1;
        flagInfo_[victory].type = 1;
        break;
    case 1:
        setDataInit_ |= 2;
        flagInfo_[victory].type = 2;
        break;
    }
}

void btl::BattleScriptManager::checkScriptBattleResult()
{
    if (setDataInit_ != 0) {
        for (int i = 0; i < SET_BATTLE_END_FLAG_COUNT; i++) {
            if (flagInfo_[i].type & setDataInit_) {
                PARAM_SET_FLAG param;
                param.type = flagInfo_[i].flagType;
                param.index = flagInfo_[i].flagNo;
                param.flag = 0;
                if (status::g_BattleResult.isPlayerVictory() == 1) {
                    param.flag = flagInfo_[i].type == 1 ? 1 : 0;
                    status::g_BattleResult.demolitionPartyTalk_ = 1;
                } else {
                    param.flag = flagInfo_[i].type == 2 ? 1 : 0;
                }
                cmdSetFlag(&param);
            }
        }
    }
    clear();
}
