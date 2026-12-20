#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"

using menu::MenuStatusInfo;

THUMB void BattleMenuSub_HISTORY::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    commandChara_ = -1;
    update_ = 1;
    history_ = 1;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        BattleMenuPlayerControl::getSingleton()->flashStatus(i);
    }
}

THUMB void BattleMenuSub_HISTORY::menuExecute()
{
}

THUMB void BattleMenuSub_HISTORY::menuDraw()
{
    if (history_ != 0) {
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        drawBattleHistory(commandChara_);
    }
}

THUMB void BattleMenuSub_HISTORY::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (update_ == 0) {
        return;
    }
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        if (BattleMenuPlayerControl::getSingleton()->flashStatus(i)) {
            redraw_ = 1;
        }
    }
    int chara = BattleMenuPlayerControl::getSingleton()->activeChara_;
    for (int i = 0; i < count; i++) {
        int changed;
        if (i == chara) {
            changed = BattleMenuPlayerControl::getSingleton()->makePlayerHistory();
        } else {
            changed = BattleMenuPlayerControl::getSingleton()->resetPlayerHistory(i);
        }
        if (changed) {
            isRedraw_ = 1;
        }
    }
    if (isRedraw_ != 0) {
        redraw_ = 1;
        isRedraw_ = 0;
    }
}
