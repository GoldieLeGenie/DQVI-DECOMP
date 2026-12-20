#pragma thumb on
#include "main/status/PartyStatusMantan.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/action/NormalActionFlowManager.hpp"

#pragma always_inline off

THUMB void status::PartyStatusMantanRecovery::initialize()
{
    useActionParam_.clear();
    enable_ = 0;
    if (isRecoveryForMantan()) {
        enable_ = 1;
        if (!recoveryForMantan()) {
            enable_ = 0;
        }
    }
}

THUMB int status::PartyStatusMantanRecovery::isEnd()
{
    if (!enable_) {
        return true;
    }
    if (!action::NormalActionFlowManager::getSingleton()->execute()) {
        initialize();
        if (!enable_) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusMantanRecovery::isEnable()
{
    initialize();
    if (enable_) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusMantanRecovery::isRecoveryForMantan()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        PlayerStatus& player = g_Party.getPlayerStatus(i);
        if (!player.haveStatusInfo_.isDeath() && player.haveStatusInfo_.getHpMax() != player.haveStatusInfo_.getHp()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusMantanRecovery::recoveryForMantan()
{
    int hoimiCaster = -1;
    int hoimiTarget = -1;
    int behoimiCaster = -1;
    int behoimiTarget = -1;
    int behomaCaster = -1;
    int behomaTarget = -1;
    int behomazunCaster = -1;
    int hoimiRate[12];
    int hoimiMp[12];
    int behoimiRate[12];
    int behoimiMp[12];
    int behomaRate[12];
    int behomaMp[12];
    int behomazunRate[12];
    int behomazunMp[12];
    int behomazunTarget[12] = { -1 };
    for (int i = 0; i < 12; i++) {
        behomazunTarget[i] = -1;
    }
    for (int i = 0; i < 12; i++) {
        hoimiRate[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        hoimiMp[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behoimiRate[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behoimiMp[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behomaRate[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behomaMp[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behomazunRate[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        behomazunMp[i] = 0;
    }
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = count - 1; i >= 0; i--) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isAction(0xab)) {
            int mp = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(UseAction::getUseMp(0xab));
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getMp() >= mp) {
                hoimiTarget = calcRecoveryValue(0xab, hoimiRate, hoimiMp);
                hoimiCaster = i;
                break;
            }
        }
    }
    for (int i = count - 1; i >= 0; i--) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isAction(0xac)) {
            int mp = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(UseAction::getUseMp(0xac));
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getMp() >= mp) {
                behoimiTarget = calcRecoveryValue(0xac, behoimiRate, behoimiMp);
                behoimiCaster = i;
                break;
            }
        }
    }
    for (int i = count - 1; i >= 0; i--) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isAction(0xad)) {
            int mp = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(UseAction::getUseMp(0xad));
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getMp() >= mp) {
                behomaTarget = calcRecoveryValue(0xad, behomaRate, behomaMp);
                behomaCaster = i;
                break;
            }
        }
    }
    for (int i = count - 1; i >= 0; i--) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() && g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isAction(0xae)) {
            int mp = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(UseAction::getUseMp(0xae));
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getMp() >= mp) {
                calcRecoveryValue(0xae, behomazunRate, behomazunMp);
                getBehomalaTargetIndex(behomazunTarget);
                behomazunCaster = i;
                break;
            }
        }
    }
    int rate = -1;
    int actionIndex = 0;
    int mpCount = -1;
    int caster = -1;
    int target = -1;
    for (int i = 0; i < count; i++) {
        if (hoimiMp[i] != 0 && hoimiRate[i] > rate) {
            rate = hoimiRate[i];
            actionIndex = 0xab;
            caster = hoimiCaster;
            mpCount = hoimiMp[i];
            target = hoimiTarget;
        }
    }
    for (int i = 0; i < count; i++) {
        if (behoimiRate[i] != 0 && behoimiRate[i] > rate) {
            rate = behoimiRate[i];
            mpCount = behoimiMp[i];
            actionIndex = 0xac;
            caster = behoimiCaster;
            target = behoimiTarget;
        }
    }
    for (int i = 0; i < count; i++) {
        if (behomaMp[i] != 0 && behomaRate[i] > rate) {
            rate = behomaRate[i];
            actionIndex = 0xad;
            caster = behomaCaster;
            mpCount = behomaMp[i];
            target = behomaTarget;
        }
    }
    for (int i = 0; i < count; i++) {
        if (behomazunRate[i] != 0) {
            if (behomazunRate[i] > rate) {
                actionIndex = 0xae;
                rate = behomazunRate[i];
                caster = behomazunCaster;
            } else if (rate == behomazunRate[i] && behomazunMp[i] > mpCount) {
                actionIndex = 0xae;
                rate = behomazunRate[i];
                caster = behomazunCaster;
            }
        }
    }
    if (caster == -1) {
        return false;
    }
    useActionParam_.setActionIndex(actionIndex);
    g_Party.getPlayerStatus(caster).setActionCommand((SelectCommand)2, -1, actionIndex, 0);
    useActionParam_.actorCharacterStatus_ = &g_Party.getPlayerStatus(caster);
    if (actionIndex != 0xae) {
        useActionParam_.targetCount_ = 1;
        useActionParam_.setTargetCharacterStatus(0, &g_Party.getPlayerStatus(target));
    } else {
        int targetCount = 0;
        for (int i = 0; i < 12; i++) {
            if (behomazunTarget[i] != -1) {
                useActionParam_.setTargetCharacterStatus(targetCount, &g_Party.getPlayerStatus(i));
                targetCount++;
            }
        }
        useActionParam_.targetCount_ = targetCount;
    }
    action::NormalActionFlowManager::getSingleton()->setup(&useActionParam_);
    return true;
}

THUMB int status::PartyStatusMantanRecovery::calcRecoveryValue(int actionIndex, int* rate, int* mp)
{
    int damage[12];
    for (int i = 0; i < 12; i++) {
        damage[i] = 0;
    }
    int localRate[12];
    for (int i = 0; i < 12; i++) {
        localRate[i] = 0;
    }
    int localMp[12];
    for (int i = 0; i < 12; i++) {
        localMp[i] = 0;
    }
    calcRecoveryLocal(actionIndex, damage, localRate, localMp);
    g_Party.setBattleMode();
    return calcRecoveryLocalMax(g_Party.getCount(), damage, localRate, localMp, rate, mp);
}

THUMB void status::PartyStatusMantanRecovery::calcRecoveryLocal(int actionIndex, int* damage, int* rate, int* mp)
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            PlayerStatus& player = g_Party.getPlayerStatus(i);
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getHpMax() != player.haveStatusInfo_.getHp()) {
                PlayerStatus& player2 = g_Party.getPlayerStatus(i);
                PlayerStatus& player3 = g_Party.getPlayerStatus(i);
                int hp = player2.haveStatusInfo_.getHp();
                int hpMax = player3.haveStatusInfo_.getHpMax();
                damage[i] = hpMax - hp;
                rate[i] = UseAction::getEffectValueForAvarage(actionIndex) * 100 / damage[i];
                if (actionIndex == 0xad) {
                    rate[i] = 100;
                }
                if (rate[i] > 100) {
                    rate[i] = 100;
                }
                mp[i] = rate[i] / UseAction::getUseMp(actionIndex);
            }
        }
    }
    if (actionIndex == 0xae) {
        int total = 0;
        for (int i = 0; i < count; i++) {
            total += rate[i];
        }
        for (int i = 0; i < count; i++) {
            if (rate[i] != 0) {
                rate[i] = total;
                mp[i] = total / UseAction::getUseMp(actionIndex);
                if (rate[i] > 100) {
                    rate[i] = 100;
                }
            }
        }
    }
}

THUMB int status::PartyStatusMantanRecovery::calcRecoveryLocalMax(int count, int* damage, int* rate, int* mp, int* maxRate, int* maxMp)
{
    int index = -1;
    int bestRate = -1;
    int bestMp = -1;
    for (int i = 0; i < count; i++) {
        if (damage[i] != 0) {
            if (rate[i] > bestRate) {
                bestMp = mp[i];
                index = i;
                bestRate = rate[i];
            }
            if (bestRate == rate[i] && bestMp < mp[i]) {
                index = i;
                bestRate = rate[i];
                bestMp = mp[i];
            }
        }
    }
    maxRate[index] = bestRate;
    maxMp[index] = bestMp;
    return index;
}

THUMB void status::PartyStatusMantanRecovery::getBehomalaTargetIndex(int* target)
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            PlayerStatus& player = g_Party.getPlayerStatus(i);
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getHpMax() != player.haveStatusInfo_.getHp()) {
                target[i] = i;
            }
        }
    }
}
