#pragma thumb on
#include "ov000/btl/AutoAction.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/leveldata/AIParam.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/btl/Encount.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/UseAction.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int dq6::level::ActionParam::getDirect() { return (byte_4E & 0x38) >> 3; }
inline char dq6::level::ActionParam::getFubaha() { return (byte_48 & 0x4) >> 2; }
inline char dq6::level::ActionParam::getMahokanta() { return (byte_49 & 0x8) >> 3; }
inline char dq6::level::ActionParam::getMohokite() { return (byte_49 & 0x10) >> 4; }
inline char dq6::level::ActionParam::getMahotoon() { return (byte_4B & 0x10) >> 4; }
inline char dq6::level::ActionParam::getFollowWind() { return (byte_4C & 0x8) >> 3; }
inline char dq6::level::ActionParam::getDance() { return byte_4C & 0x1; }
inline unsigned char dq6::level::ActionParam::getTypeID() { return typeID; }
inline dq6::level::AIParam* dq6::level::AIParam::getRecord(int index) { return (AIParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline unsigned int dq6::level::AIParam::getArraySize() { return binary_.getRecordCount(); }
inline int btl::BattleSelectTargetParam::getSourceCount() { return sourceCount_; }

status::GameFlag btl::AutoActionParam::actionFlag_[5];
int btl::AutoActionParam::commandType_;
int btl::AutoActionParam::turnCount_;
int btl::AutoActionParam::bossFlag_;
dss::FlagArray<224> btl::AutoActionParam::disableAction_;
int btl::AutoActionParam::enemyType_ = 2;
int btl::AutoActionParam::actionDefenceEnable_ = 1;

btl::AutoActionParam::AutoActionParam()
{
    clear();
}

btl::AutoActionParam::~AutoActionParam()
{
}

int btl::AutoActionParam::setup(int actionIndex, int itemIndex, status::CharacterStatus* player, ENABLE_TYPE type)
{
    clear();
    actionIndex_ = actionIndex;
    itemIndex_ = itemIndex;
    player_ = player;
    if (type == ENABLE_DAMAGE && !getDamageValue()) {
        return false;
    }
    if (type == ENABLE_PRIORITY && !getPriorityValue()) {
        return false;
    }
    setupTarget();
    setupBefore();
    calcActionDefence();
    calcActionDefenceException();
    if (!actionDefenceEnable_ && dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
        return true;
    }
    calcEffectValue();
    calcEffectValueException();
    calcTargetEffectValue();
    calcCorrectEffectValue();
    calcCorrectEffectValueException();
    calcGroupValue();
    calcAllValue();
    calcTargetCount();
    calcSelectGroupPreview();
    calcSelectGroup();
    calcSelectIndex();
    return true;
}

void btl::AutoActionParam::clear()
{
    actionIndex_ = 0;
    itemIndex_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        targetActionDefence_[i] = 0;
        targetAddActionDefence_[i] = 0;
        targetEffectValue_[i] = 0;
        targetAddEffectValue_[i] = 0;
        lastEffectValue_[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        targetGroupEffectValue_[i] = 0;
        targetGroupEffectValueCount_[i] = 0;
    }
    allDefeat_ = 0;
    actionDefenceEnable_ = 1;
    maxTarget_ = 0;
    maxIndex_ = -1;
    maxGroup_ = -1;
    maxDamageRateIndex_ = 0;
}

void btl::AutoActionParam::setupBefore()
{
}

void btl::AutoActionParam::setupTarget()
{
    battleSelectTargetParam_.clear();
    status::UseAction::UseType type = status::UseAction::getUseType(actionIndex_);
    if (type == status::UseAction::Enemy) {
        BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
    if (type == status::UseAction::Myself || type == status::UseAction::Friend) {
        BattleSelectTarget::setTargetPlayerWithDeath(&battleSelectTargetParam_, BattleSelectTarget::CONTAIN_CALLBACKMONSTER_);
    }
    targetCount_ = battleSelectTargetParam_.getSourceCount();
}

void btl::AutoActionParam::calcEffectValue()
{
    if (player_->characterType_ == PLAYER) {
        effectValue_ = dq6::level::ActionParam::getRecord(actionIndex_)->MonsterMin;
    }
    if (player_->characterType_ == MONSTER) {
        effectValue_ = dq6::level::ActionParam::getRecord(actionIndex_)->PlayerMin;
    }
    for (int i = 0; i < MONSTER_MAX; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

void btl::AutoActionParam::calcEffectValueException()
{
}

void btl::AutoActionParam::calcActionDefence()
{
    status::UseAction::getActionDefenceKind(actionIndex_);
    status::UseAction::getActionDefenceType(actionIndex_);
    actionDefenceEnable_ = 0;
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 2 || dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 1) {
        for (int i = 0; i < targetCount_; i++) {
            targetActionDefence_[i] = 1000;
        }
        actionDefenceEnable_ = 1;
        return;
    }
    for (int i = 0; i < targetCount_; i++) {
        targetActionDefence_[i] = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.actionDefence_.getEffectValueAI(actionIndex_);
        if (targetActionDefence_[i] != 0) {
            actionDefenceEnable_ = 1;
        }
    }
}

void btl::AutoActionParam::calcActionDefenceException()
{
}

void btl::AutoActionParam::calcTargetEffectValue()
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        lastEffectValue_[i] = (short)(targetActionDefence_[i] * targetEffectValue_[i] / 1000);
        lastEffectValue_[i] += (short)(targetAddActionDefence_[i] * targetAddEffectValue_[i] / 1000);
    }
}

void btl::AutoActionParam::calcCorrectEffectValue()
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        lastEffectValue_[i] = dss::clamp<int>(lastEffectValue_[i], 0, hp);
    }
}

void btl::AutoActionParam::calcCorrectEffectValueException()
{
    calcCorrectEffectValueMahokanta();
    calcCorrectEffectValueFollowWind();
    calcCorrectEffectValueSleep();
    calcCorrectEffectValueSpazz();
    calcCorrectEffectValueMyself();
}

void btl::AutoActionParam::calcGroupValue()
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        int group = battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_;
        targetGroupEffectValue_[group] += lastEffectValue_[i];
        if (lastEffectValue_[i] != 0) {
            targetGroupEffectValueCount_[group]++;
        }
    }
}

void btl::AutoActionParam::calcAllValue()
{
}

void btl::AutoActionParam::calcTargetCount()
{
    switch (status::UseAction::getUseArea(actionIndex_)) {
    case status::UseAction::Zero:
        break;
    case status::UseAction::One:
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() != 1) {
            for (int i = 0; i < 4; i++) {
                int count = battleSelectTargetParam_.getSourceCountForGroup(i);
                if (count != 0) {
                    targetGroupEffectValue_[i] = targetGroupEffectValue_[i] / count;
                }
            }
        }
        break;
    case status::UseAction::Group:
        break;
    case status::UseAction::All:
        for (int i = 0; i < 4; i++) {
            targetGroupEffectValue_[4] += targetGroupEffectValue_[i];
        }
        for (int i = 0; i < 4; i++) {
            targetGroupEffectValue_[i] = 0;
        }
        break;
    case status::UseAction::Horse:
        break;
    case status::UseAction::UsuallyHorse:
        break;
    case status::UseAction::BattleHorse:
        break;
    }
}

void btl::AutoActionParam::calcSelectGroupPreview()
{
}

void btl::AutoActionParam::calcSelectGroup()
{
    maxGroup_ = -1;
    int max = 0;
    for (int i = 0; i < 5; i++) {
        if (max < targetGroupEffectValue_[i]) {
            max = targetGroupEffectValue_[i];
            maxGroup_ = i;
        }
    }
    if (maxGroup_ != -1 && targetGroupEffectValue_[maxGroup_] == targetCount_ * 120000) {
        allDefeat_ = 1;
    }
}

void btl::AutoActionParam::calcSelectIndex()
{
    maxIndex_ = -1;
    int max = 0;
    maxTarget_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (max < lastEffectValue_[i]) {
            max = lastEffectValue_[i];
            maxIndex_ = i;
            maxTarget_ = battleSelectTargetParam_.getSourceCharacterStatus(i);
        }
    }
}

int btl::AutoActionParam::getSelectValue()
{
    int value = -1;
    if (maxGroup_ != -1) {
        value = targetGroupEffectValue_[maxGroup_];
    }
    return value;
}

void btl::AutoActionParam::calcCorrectEffectValueMahokanta()
{
    if (!dq6::level::ActionParam::getRecord(actionIndex_)->getMahokanta()) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
        int found = false;
        dss::FlagArray<4> groups[MONSTER_MAX];
        for (int i = 0; i < MONSTER_MAX; i++) {
            groups[i].clear();
        }
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOKANTA)) {
                groups[i].set(target->characterGroup_);
                found = true;
            }
            if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOKANTA_ONCE)) {
                groups[i].set(target->characterGroup_);
                found = true;
            }
        }
        switch (status::UseAction::getUseArea(actionIndex_)) {
        case status::UseAction::Zero:
            break;
        case status::UseAction::One:
        case status::UseAction::Group:
            for (int group = 0; group < 4; group++) {
                bool flag = false;
                for (int i = 0; i < targetCount_; i++) {
                    if (groups[i].check(group)) {
                        flag = true;
                    }
                }
                if (flag) {
                    for (int i = 0; i < targetCount_; i++) {
                        if (group == battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_) {
                            lastEffectValue_[i] = 0;
                        }
                    }
                }
            }
            break;
        case status::UseAction::All:
            if (found) {
                for (int i = 0; i < targetCount_; i++) {
                    lastEffectValue_[i] = 0;
                }
            }
            break;
        case status::UseAction::Horse:
            break;
        case status::UseAction::UsuallyHorse:
            break;
        case status::UseAction::BattleHorse:
            break;
        }
    }
    else {
        int count = battleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < count; i++) {
            int flag = false;
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (player_ != target) {
                if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOKANTA)) {
                    flag = true;
                }
                if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOKANTA_ONCE)) {
                    flag = true;
                }
                if (flag) {
                    lastEffectValue_[i] = 0;
                }
            }
        }
    }
}

void btl::AutoActionParam::calcCorrectEffectValueFollowWind()
{
    if (!dq6::level::ActionParam::getRecord(actionIndex_)->getFollowWind()) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
        int found = false;
        dss::FlagArray<4> groups[MONSTER_MAX];
        for (int i = 0; i < MONSTER_MAX; i++) {
            groups[i].clear();
        }
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_OIKAZE)) {
                groups[i].set(target->characterGroup_);
                found = true;
            }
        }
        switch (status::UseAction::getUseArea(actionIndex_)) {
        case status::UseAction::Zero:
            break;
        case status::UseAction::One:
        case status::UseAction::Group:
            for (int group = 0; group < 4; group++) {
                bool flag = false;
                for (int i = 0; i < targetCount_; i++) {
                    if (groups[i].check(group)) {
                        flag = true;
                    }
                }
                if (flag) {
                    for (int i = 0; i < targetCount_; i++) {
                        if (group == battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_) {
                            lastEffectValue_[i] = 0;
                        }
                    }
                }
            }
            break;
        case status::UseAction::All:
            if (found) {
                for (int i = 0; i < targetCount_; i++) {
                    lastEffectValue_[i] = 0;
                }
            }
            break;
        case status::UseAction::Horse:
            break;
        case status::UseAction::UsuallyHorse:
            break;
        case status::UseAction::BattleHorse:
            break;
        }
    }
}

void btl::AutoActionParam::calcCorrectEffectValueSleep()
{
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getTypeID() != dq6::level::ActionParam::ACTIONTYPE_PATH_1) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
        int found = false;
        dss::FlagArray<4> groups[MONSTER_MAX];
        for (int i = 0; i < MONSTER_MAX; i++) {
            groups[i].clear();
        }
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                groups[i].set(target->characterGroup_);
                found = true;
            }
        }
        switch (status::UseAction::getUseArea(actionIndex_)) {
        case status::UseAction::Zero:
            break;
        case status::UseAction::One:
        case status::UseAction::Group:
            for (int group = 0; group < 4; group++) {
                bool flag = false;
                for (int i = 0; i < targetCount_; i++) {
                    if (groups[i].check(group)) {
                        flag = true;
                    }
                }
                if (flag) {
                    for (int i = 0; i < targetCount_; i++) {
                        if (group == battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_) {
                            lastEffectValue_[i] = 0;
                        }
                    }
                }
            }
            break;
        case status::UseAction::All:
            if (found) {
                for (int i = 0; i < targetCount_; i++) {
                    lastEffectValue_[i] = 0;
                }
            }
            break;
        case status::UseAction::Horse:
            break;
        case status::UseAction::UsuallyHorse:
            break;
        case status::UseAction::BattleHorse:
            break;
        }
    }
}

void btl::AutoActionParam::calcCorrectEffectValueSpazz()
{
    bool spazz = false;
    if (dq6::level::ActionParam::getRecord(actionIndex_)->typeID == dq6::level::ActionParam::ACTIONTYPE_MAHI) {
        spazz = true;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->typeID == dq6::level::ActionParam::ACTIONTYPE_NEMURI) {
        spazz = true;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->typeID == dq6::level::ActionParam::ACTIONTYPE_PATH_1) {
        spazz = true;
    }
    if (!spazz) {
        return;
    }
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
        int found = false;
        dss::FlagArray<4> groups[MONSTER_MAX];
        for (int i = 0; i < MONSTER_MAX; i++) {
            groups[i].clear();
        }
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
                groups[i].set(target->characterGroup_);
                found = true;
            }
        }
        switch (status::UseAction::getUseArea(actionIndex_)) {
        case status::UseAction::Zero:
            break;
        case status::UseAction::One:
        case status::UseAction::Group:
            for (int group = 0; group < 4; group++) {
                bool flag = false;
                for (int i = 0; i < targetCount_; i++) {
                    if (groups[i].check(group)) {
                        flag = true;
                    }
                }
                if (flag) {
                    for (int i = 0; i < targetCount_; i++) {
                        if (group == battleSelectTargetParam_.getSourceCharacterStatus(i)->characterGroup_) {
                            lastEffectValue_[i] = 0;
                        }
                    }
                }
            }
            break;
        case status::UseAction::All:
            if (found) {
                for (int i = 0; i < targetCount_; i++) {
                    lastEffectValue_[i] = 0;
                }
            }
            break;
        case status::UseAction::Horse:
            break;
        case status::UseAction::UsuallyHorse:
            break;
        case status::UseAction::BattleHorse:
            break;
        }
    }
}

void btl::AutoActionParam::calcCorrectEffectValueMyself()
{
    if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 1) {
        for (int i = 0; i < targetCount_; i++) {
            if (player_ != battleSelectTargetParam_.getSourceCharacterStatus(i)) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}

int btl::AutoActionParam::getPriorityValue()
{
    int index = dq6::level::g_LevelDataUtility.getAIParamIndex(actionIndex_);
    switch (bossFlag_) {
    case 1:
        return dq6::level::AIParam::getRecord(index)->priority[0];
    case 2:
        return dq6::level::AIParam::getRecord(index)->priority[1];
    case 3:
        return dq6::level::AIParam::getRecord(index)->priority[2];
    case 4:
        return dq6::level::AIParam::getRecord(index)->priority[3];
    }
    return 0;
}

int btl::AutoActionParam::getDamageValue()
{
    int index = dq6::level::g_LevelDataUtility.getAIParamIndex(actionIndex_);
    switch (bossFlag_) {
    case 0:
        return dq6::level::AIParam::getRecord(index)->damage[0];
    case 1:
        return dq6::level::AIParam::getRecord(index)->damage[1];
    case 2:
        return dq6::level::AIParam::getRecord(index)->damage[2];
    case 3:
        return dq6::level::AIParam::getRecord(index)->damage[3];
    case 4:
        return dq6::level::AIParam::getRecord(index)->damage[4];
    }
    return 0;
}

void btl::AutoActionParam::enableTargetMahotone(BattleSelectTargetParam& param)
{
    targetCount_ = param.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (!checkTargetHaveMahotoneAction(i, param)) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetMahotoneForPlayer(BattleSelectTargetParam& monster, BattleSelectTargetParam& player)
{
    int count = 0;
    targetCount_ = monster.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (checkTargetHaveMahotoneAction(i, monster)) {
            count++;
        }
    }
    if (count == 0) {
        targetCount_ = player.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetMahotoneToEnemy(BattleSelectTargetParam& monster, BattleSelectTargetParam& player)
{
    int count = 0;
    int monsterCount = monster.getSourceCount();
    for (int i = 0; i < monsterCount; i++) {
        if (checkTargetHaveMahotoneToEnemyAction(i, monster)) {
            count++;
        }
    }
    int playerCount = player.getSourceCount();
    for (int i = 0; i < playerCount; i++) {
        if (count == 0) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetFubaha(BattleSelectTargetParam& player, BattleSelectTargetParam& monster)
{
    int count = 0;
    targetCount_ = monster.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (checkTargetHaveFubahaAction(i, monster)) {
            count++;
        }
    }
    if (count == 0) {
        targetCount_ = player.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetFollowWind(BattleSelectTargetParam& player, BattleSelectTargetParam& monster)
{
    int count = 0;
    targetCount_ = monster.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (checkTargetHaveFollowWindAction(i, monster)) {
            count++;
        }
    }
    if (count == 0) {
        targetCount_ = player.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetMahokite(int action, BattleSelectTargetParam& monster, BattleSelectTargetParam& player)
{
    if (actionIndex_ != action) {
        return;
    }
    bool flag = false;
    targetCount_ = monster.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (checkTargetHaveMahokiteAction(i, monster)) {
            flag = true;
        }
    }
    if (!flag) {
        targetCount_ = player.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetInstantDeath(int action, BattleSelectTargetParam& monster, BattleSelectTargetParam& player)
{
    if (actionIndex_ != action) {
        return;
    }
    int flag = false;
    int monsterCount = monster.getSourceCount();
    for (int i = 0; i < monsterCount; i++) {
        if (checkTargetHaveInstantDeathAction(i, monster)) {
            flag = true;
        }
    }
    if (!flag) {
        monsterCount = player.getSourceCount();
        for (int i = 0; i < monsterCount; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetDance(BattleSelectTargetParam& param)
{
    targetCount_ = param.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (!checkTargetHaveDanceAction(i, param)) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetMpUse(BattleSelectTargetParam& param)
{
    targetCount_ = param.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (!checkTargetHaveMpUse(i, param)) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableTargetDefenceDown(BattleSelectTargetParam& param)
{
    targetCount_ = param.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (param.getSourceCharacterStatus(i)->haveStatusInfo_.getDefenceAdd2() >= 0) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::enableMpZeroTargetEnable(int action, BattleSelectTargetParam& param)
{
    if (actionIndex_ != action) {
        return;
    }
    if (player_->haveStatusInfo_.getMp() == 0 && player_->haveStatusInfo_.getMpMax() != 0) {
        return;
    }
    targetCount_ = param.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        lastEffectValue_[i] = 0;
    }
}

void btl::AutoActionParam::enableNoMpZeroTargetEnable(BattleSelectTargetParam& param)
{
    int flag = true;
    int count = param.getSourceCount();
    for (int i = 0; i < count; i++) {
        if (param.getSourceCharacterStatus(i)->haveStatusInfo_.getMp() != 0) {
            flag = false;
        }
    }
    if (flag) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

bool btl::AutoActionParam::checkTargetHaveMahotoneAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getMahotoon()) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveMahotoneToEnemyAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getMahotoon() && dq6::level::ActionParam::getRecord(action)->getDirect() == 3) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveFubahaAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getFubaha()) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveFollowWindAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getFollowWind()) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveMahokiteAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getMohokite()) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveInstantDeathAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (action == 0x13) {
            count++;
        }
        if (action == 0x14) {
            count++;
        }
        if (action == 0x15) {
            count++;
        }
        if (action == 0x17) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveDanceAction(int index, BattleSelectTargetParam& param)
{
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->getDance()) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

bool btl::AutoActionParam::checkTargetHaveMpUse(int index, BattleSelectTargetParam& param)
{
    if (param.getSourceCharacterStatus(index)->haveStatusInfo_.getMp() == 0) {
        return false;
    }
    status::CharacterStatus* target = param.getSourceCharacterStatus(index);
    int count = 0;
    for (int i = 0; i < 6; i++) {
        int action = target->haveMonsterAction_.getActionIndex(i);
        if (dq6::level::ActionParam::getRecord(action)->useMP != 0) {
            count++;
        }
    }
    if (count != 0) {
        return true;
    }
    return false;
}

void btl::AutoActionParam::disableTarget2Count(int action, BattleSelectTargetParam& param)
{
    if (actionIndex_ == action) {
        disableTarget2CountInGroup(0, action, param);
        disableTarget2CountInGroup(1, action, param);
        disableTarget2CountInGroup(2, action, param);
        disableTarget2CountInGroup(3, action, param);
    }
}

void btl::AutoActionParam::disableTarget2CountInGroup(int group, int action, BattleSelectTargetParam& param)
{
    bool many = false;
    bool unused = false;
    if (param.getSourceCountForGroup(group) > 1) {
        many = true;
    }
    if (!actionFlag_[group].check(action)) {
        unused = true;
    }
    if (!many || !unused) {
        int count = param.getSourceCount();
        for (int i = 0; i < count; i++) {
            if (group == param.getSourceGroup(i)) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}

void btl::AutoActionParam::disableTargetCountTwoOver(BattleSelectTargetParam& param)
{
    if (param.getSourceCount() < 2) {
        for (int i = 0; i < MONSTER_MAX; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::disableTargetCountTwoUnder(BattleSelectTargetParam& param)
{
    if (param.getSourceCount() > 2) {
        for (int i = 0; i < MONSTER_MAX; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::setAttackValuePriority(BattleSelectTargetParam& param)
{
    int count = param.getSourceCount();
    int maxAttack = -1;
    int priority = 1;
    for (int i = 0; i < count; i++) {
        if (param.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            lastEffectValue_[i] = 0;
        }
        else if (param.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_BAIKIRUTO)) {
            lastEffectValue_[i] = 0;
        }
        else if (maxAttack < param.getSourceCharacterStatus(i)->haveStatusInfo_.getAttack(0)) {
            maxAttack = param.getSourceCharacterStatus(i)->haveStatusInfo_.getAttack(0);
            if (lastEffectValue_[i] != 0) {
                lastEffectValue_[i] += priority;
            }
            priority++;
        }
    }
    if (bossFlag_ == 2) {
        for (int i = 0; i < count; i++) {
            if (param.getSourceCharacterStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 1 && lastEffectValue_[i] != 0) {
                lastEffectValue_[i] += priority;
            }
        }
    }
}

void btl::AutoActionParam::disableDoubleAction(int action, BattleSelectTargetParam& param)
{
    dq6::level::ActionParam::ACTIONTYPE type = (dq6::level::ActionParam::ACTIONTYPE)dq6::level::ActionParam::getRecord(action)->typeID;
    int count = param.getSourceCount();
    for (int i = 0; i < count; i++) {
        if (param.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(type)) {
            lastEffectValue_[i] = 0;
        }
        if (param.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            lastEffectValue_[i] = 0;
        }
    }
}

void btl::AutoActionParam::disableOnceUse(int action, BattleSelectTargetParam& param)
{
    if (actionIndex_ == action) {
        disableOnceUseInGroup(0, action, param);
        disableOnceUseInGroup(1, action, param);
        disableOnceUseInGroup(2, action, param);
        disableOnceUseInGroup(3, action, param);
    }
}

void btl::AutoActionParam::disableOnceUseInGroup(int group, int action, BattleSelectTargetParam& param)
{
    if (actionFlag_[group].check(action)) {
        int count = param.getSourceCount();
        for (int i = 0; i < count; i++) {
            lastEffectValue_[i] = 0;
        }
    }
}

bool btl::AutoActionParam::checkActionDefence(int index)
{
    if (targetActionDefence_[index] == 0) {
        targetEffectValue_[index] = 0;
        return false;
    }
    return true;
}

void btl::AutoActionParam::setEnemyType()
{
    if (Encount::getSingleton()->encountData_.teamAddEnable_ != 0) {
        enemyType_ = 0;
    }
    else if (checkHeavyEnemy()) {
        enemyType_ = 1;
    }
    else {
        enemyType_ = 2;
    }
}

int btl::AutoActionParam::getEnemyType()
{
    return enemyType_;
}

bool btl::AutoActionParam::checkHeavyEnemy()
{
    int maxAttack = 0;
    status::CharacterStatus* monster = 0;
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        if (maxAttack < status::g_Monster.getMonsterStatus(i).haveStatusInfo_.getAttack(0)) {
            maxAttack = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.getAttack(0);
            monster = &status::g_Monster.getMonsterStatus(i);
        }
    }
    if (!monster) {
        return false;
    }
    status::CharacterStatus* player = 0;
    int maxDefence = -1;
    status::g_Party.setBattleModeCarriageOutside();
    count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ != 6
            && maxDefence < status::g_Party.getPlayerStatus(i).haveStatusInfo_.getDefence(0)) {
            maxDefence = status::g_Party.getPlayerStatus(i).haveStatusInfo_.getDefence(0);
            player = &status::g_Party.getPlayerStatus(i);
        }
    }
    int damage = status::getUsuallyAttackEffectValueForAI(monster, player);
    if (player->haveStatusInfo_.getHpMax() / 3 <= damage) {
        return true;
    }
    return false;
}

void btl::AutoActionParam::setDisableAction()
{
    disableAction_.clear();
    int action = 0;
    for (unsigned int i = 0; i < dq6::level::AIParam::getArraySize(); i++) {
        if (getEnemyType() == 0) {
            if (dq6::level::AIParam::getRecord(i)->condition1Event == 99) {
                action = dq6::level::AIParam::getRecord(i)->id;
            }
        }
        else if (getEnemyType() == 1) {
            if (dq6::level::AIParam::getRecord(i)->condition1Heavy == 99) {
                action = dq6::level::AIParam::getRecord(i)->id;
            }
        }
        else {
            if (dq6::level::AIParam::getRecord(i)->condition1Normal == 99) {
                action = dq6::level::AIParam::getRecord(i)->id;
            }
        }
        disableAction_.set(action);
    }
}

bool btl::AutoActionParam::isDisableAction(int action)
{
    return disableAction_.check(action);
}

void btl::AutoActionParam::print()
{
}
