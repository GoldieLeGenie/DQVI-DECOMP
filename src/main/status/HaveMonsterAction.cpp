#include "main/status/HaveMonsterAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/UseAction.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/RandomGenerator.hpp"

#pragma always_inline off

using namespace dq6::level;

inline MonsterData* MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short MonsterData::getAction1() { return action1; }
inline unsigned short MonsterData::getAction2() { return action2; }
inline unsigned short MonsterData::getAction3() { return action3; }
inline unsigned short MonsterData::getAction4() { return action4; }
inline unsigned short MonsterData::getAction5() { return action5; }
inline unsigned short MonsterData::getAction6() { return action6; }
inline unsigned char MonsterData::getAnimAll() { return animAll; }
inline unsigned char MonsterData::getAnim1() { return anim1; }
inline unsigned char MonsterData::getAnim2() { return anim2; }
inline unsigned char MonsterData::getAnim3() { return anim3; }
inline unsigned char MonsterData::getAnim4() { return anim4; }
inline unsigned char MonsterData::getAnim5() { return anim5; }
inline unsigned char MonsterData::getAnim6() { return anim6; }
inline char MonsterData::getInteger() { return (byte_2 & 0x6) >> 1; }
inline char MonsterData::getGroup1() { return (byte_1 & 0x2) >> 1; }
inline char MonsterData::getGroup2() { return (byte_1 & 0x4) >> 2; }
inline char MonsterData::getGroup3() { return (byte_1 & 0x8) >> 3; }
inline char MonsterData::getGroup4() { return (byte_1 & 0x10) >> 4; }
inline char MonsterData::getGroup5() { return (byte_1 & 0x20) >> 5; }
inline char MonsterData::getGroup6() { return (byte_1 & 0x40) >> 6; }
inline char MonsterData::getPattern() { return (byte_11 & 0x70) >> 4; }

int status::HaveMonsterAction::patternRate_[5][PATTERN_MAX] = {
    { 43, 42, 43, 43, 42, 43 },
    { 68, 58, 48, 38, 27, 17 },
    { 200, 40, 8, 4, 3, 1 },
    { 70, 70, 70, 16, 15, 15 },
    { 70, 70, 70, 16, 15, 15 },
};
int status::HaveMonsterAction::groupLoop_[4];
dss::BitFlag<unsigned int> status::HaveMonsterAction::groupControl_[4];

THUMB status::HaveMonsterAction::HaveMonsterAction() : haveStatusInfo_(0)
{
}

THUMB status::HaveMonsterAction::~HaveMonsterAction()
{
}

THUMB void status::HaveMonsterAction::setup(CharacterType type, int group, int index)
{
    groupIndex_ = group;
    index_ = index;
    type_ = type;
    clearGroupControl();
    actionIndex_ = 0;
    actionCount_ = 0;
    patternIndex_ = 0;
    patternFailedFlag_.clear();
    disablePattern_.clear();
    disablePattern2nd_.clear();
    if (type_ == MONSTER) {
        setupMonster();
    }
    loopCount_ = 0;
}

THUMB void status::HaveMonsterAction::setupMonster()
{
    brains_ = MonsterData::getRecord(index_)->getInteger();
    group_[0] = MonsterData::getRecord(index_)->getGroup1();
    group_[1] = MonsterData::getRecord(index_)->getGroup2();
    group_[2] = MonsterData::getRecord(index_)->getGroup3();
    group_[3] = MonsterData::getRecord(index_)->getGroup4();
    group_[4] = MonsterData::getRecord(index_)->getGroup5();
    group_[5] = MonsterData::getRecord(index_)->getGroup6();
    roundActionIndex_ = 0;
}

THUMB void status::HaveMonsterAction::setActionIndex(int actionIndex)
{
    actionIndex_ = actionIndex;
}

THUMB void status::HaveMonsterAction::setActionSelect(CallStart callStart, bool flag)
{
    if (haveStatusInfo_ == 0) {
        return;
    }
    if (type_ == MONSTER) {
        if (haveStatusInfo_->isMosyasExec()) {
            do {
                setActionSelectForMosyas(callStart, flag);
            } while (!isUseMp() || isMahoton() || isFizzleZone() || isNoDance());
        } else {
            setActionSelectForMonster(callStart, flag);
        }
    }
    if (callStart == StartRound) {
        roundActionIndex_ = actionIndex_;
    }
    haveStatusInfo_->setStrawOneSelect(false);
    if (actionIndex_ == 0x4d) {
        haveStatusInfo_->setStrawOneSelect(true);
    }
}

THUMB void status::HaveMonsterAction::setActionSelectForMosyas(CallStart callStart, bool flag)
{
    if (callStart == StartTurn && isPriorityAction(roundActionIndex_)) {
        return;
    }
    if (haveStatusInfo_->isMosyasExec()) {
        if (callStart == StartRound) {
            actionIndex_ = haveStatusInfo_->getMosyasActionIndex(0, flag);
        } else {
            actionIndex_ = haveStatusInfo_->getMosyasActionIndex(1, flag);
        }
    }
}

THUMB void status::HaveMonsterAction::setActionSelectForMonster(CallStart callStart, bool flag)
{
    if (callStart == StartTurn && isPriorityAction(roundActionIndex_)) {
        return;
    }
    if (haveStatusInfo_->isMosyasExec()) {
        if (callStart == StartRound) {
            actionIndex_ = haveStatusInfo_->getMosyasActionIndex(0, flag);
        } else {
            actionIndex_ = haveStatusInfo_->getMosyasActionIndex(1, flag);
        }
        return;
    }
    if (flag) {
        setLoopCount(true);
        removeGroupControl();
    }
    if (brains_ == 0) {
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        setGroupControl();
    }
    if (brains_ == 1) {
        int pattern = patternIndex_;
        if (patternFailedFlag_.flag_) {
            for (int i = 0; i < PATTERN_MAX; i++) {
                patternIndex_ = i;
                setActionIndexForMonster();
                checkRestMP_Mahoton();
            }
        }
        if (!flag && callStart == StartTurn) {
            patternIndex_ = pattern;
            if (!isActionDisable()) {
                setActionIndexForMonster();
                return;
            }
        }
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        setGroupControl();
    }
    if (brains_ == 2) {
        for (int i = 0; i < PATTERN_MAX; i++) {
            patternIndex_ = i;
            setActionIndexForMonster();
            checkRestMP_Mahoton();
        }
        if (!flag && callStart == StartRound && MonsterData::getRecord(index_)->getPattern() == 7) {
            return;
        }
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        if (callStart == 1 || callStart == 2) {
            setGroupControl();
        }
    }
    if (brains_ == 3) {
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
    }
}

THUMB void status::HaveMonsterAction::setActionPatternForMonster(CallStart callStart)
{
    int pattern = MonsterData::getRecord(index_)->getPattern();
    patternIndex_ = 0;
    int* rate = patternRate_[pattern];
    struct Rate4 {
        int rate[4];
    };
    Rate4 rate3;
    Rate4 rate2 = { 8, 4, 3, 1 };
retry:
    switch (pattern) {
    case 0:
    case 1:
    case 2:
    case 3:
        patternIndex_ = dss::arrayToIndex(rate, DssRand::rand(256), PATTERN_MAX);
        if (pattern == 2 && disablePattern_.check(1) && disablePattern_.check(2)) {
            rate3 = rate2;
            patternIndex_ = dss::arrayToIndex(rate3.rate, DssRand::rand(16), 4) + 2;
        }
        break;
    case 4:
        while (true) {
            actionCount_ = dss::loop<long>(actionCount_, 0, 5);
            patternIndex_ = actionCount_;
            if (isActionAllDisable2nd()) {
                break;
            }
            bool disable = false;
            if (isActionDisable() || isActionDisable2nd()) {
                disable = true;
            }
            if (!disable) {
                break;
            }
            setLoopCount(false);
        }
        break;
    case 5:
        while (true) {
            actionCount_ = dss::loop<long>(actionCount_, 0, 2);
            switch (actionCount_) {
            case 0:
                patternIndex_ = DssRand::rand(2);
                break;
            case 1:
                patternIndex_ = DssRand::rand(2) + 2;
                break;
            case 2:
                patternIndex_ = DssRand::rand(2) + 4;
                break;
            }
            bool disable = false;
            switch (actionCount_) {
            case 0:
                if (disablePattern2nd_.check(1) && disablePattern2nd_.check(2)) {
                    disable = true;
                }
                break;
            case 1:
                if (disablePattern2nd_.check(4) && disablePattern2nd_.check(8)) {
                    disable = true;
                }
                break;
            case 2:
                if (disablePattern2nd_.check(0x10) && disablePattern2nd_.check(0x20)) {
                    disable = true;
                }
                break;
            }
            if (isActionAllDisable2nd() || !disable) {
                break;
            }
            setLoopCount(false);
        }
        break;
    case 6:
        while (true) {
            if (actionCount_ % 2 == 0) {
                patternIndex_ = 0;
            } else {
                patternIndex_ = DssRand::rand(5) + 1;
            }
            if (isActionAllDisable2nd()) {
                break;
            }
            bool disable = true;
            if (patternIndex_ == 0) {
                if (!isActionDisable() && !disablePattern2nd_.check(disable)) {
                    disable = false;
                }
            } else {
                for (int i = disable; i < PATTERN_MAX; i++) {
                    if (!disablePattern2nd_.check(1 << i)) {
                        disable = false;
                    }
                }
            }
            if (!disable) {
                break;
            }
            setLoopCount(false);
        }
        break;
    case 7:
        groupLoop_[groupIndex_] = dss::loop<long>(groupLoop_[groupIndex_], 0, 5);
        patternIndex_ = groupLoop_[groupIndex_];
        groupLoop_[groupIndex_]++;
        break;
    }
    if (callStart == StartTurn) {
        int actionIndex = getActionIndexForPattern();
        if (actionIndex == 0x47) {
            setLoopCount(true);
            goto retry;
        }
        if (actionIndex == 0x48) {
            setLoopCount(true);
            goto retry;
        }
    }
    if (!getRestNum()) {
        patternIndex_ = PATTERN_NONE;
        return;
    }
    if (!checkGroupControl()) {
        setLoopCount(false);
        goto retry;
    }
    if (isActionAllDisable()) {
        patternIndex_ = PATTERN_NONE;
        return;
    }
    if (isActionAllDisable2nd()) {
        patternIndex_ = PATTERN_NONE;
        return;
    }
    if (isActionDisable() || isActionDisable2nd()) {
        setLoopCount(false);
        setRestOne();
        if (!isRestOneAction2nd()) {
            goto retry;
        }
        if (!checkGroupControl()) {
            goto retry;
        }
        if (isActionAllDisable()) {
            patternIndex_ = PATTERN_NONE;
            return;
        }
        if (isActionAllDisable2nd()) {
            patternIndex_ = PATTERN_NONE;
            return;
        }
        if (isActionDisable()) {
            goto retry;
        }
        if (isActionDisable2nd()) {
            goto retry;
        }
    }
}

THUMB void status::HaveMonsterAction::setActionIndexForMonster()
{
    if (loopCount_) {
        patternIndex_ = loopCount_ - 1;
    }
    switch (patternIndex_) {
    case 0:
        actionIndex_ = MonsterData::getRecord(index_)->getAction1();
        break;
    case 1:
        actionIndex_ = MonsterData::getRecord(index_)->getAction2();
        break;
    case 2:
        actionIndex_ = MonsterData::getRecord(index_)->getAction3();
        break;
    case 3:
        actionIndex_ = MonsterData::getRecord(index_)->getAction4();
        break;
    case 4:
        actionIndex_ = MonsterData::getRecord(index_)->getAction5();
        break;
    case 5:
        actionIndex_ = MonsterData::getRecord(index_)->getAction6();
        break;
    case 6:
        break;
    case PATTERN_NONE:
        actionIndex_ = 0x211;
        break;
    }
}

THUMB int status::HaveMonsterAction::getActionIndexForPattern()
{
    if (loopCount_) {
        patternIndex_ = loopCount_ - 1;
    }
    switch (patternIndex_) {
    case 0:
        return MonsterData::getRecord(index_)->getAction1();
    case 1:
        return MonsterData::getRecord(index_)->getAction2();
    case 2:
        return MonsterData::getRecord(index_)->getAction3();
    case 3:
        return MonsterData::getRecord(index_)->getAction4();
    case 4:
        return MonsterData::getRecord(index_)->getAction5();
    case 5:
        return MonsterData::getRecord(index_)->getAction6();
    }
    return 0;
}

THUMB int status::HaveMonsterAction::getActionIndex(int pattern)
{
    switch (pattern) {
    case 0:
        return MonsterData::getRecord(index_)->getAction1();
    case 1:
        return MonsterData::getRecord(index_)->getAction2();
    case 2:
        return MonsterData::getRecord(index_)->getAction3();
    case 3:
        return MonsterData::getRecord(index_)->getAction4();
    case 4:
        return MonsterData::getRecord(index_)->getAction5();
    case 5:
        return MonsterData::getRecord(index_)->getAction6();
    }
    return 0;
}

THUMB int status::HaveMonsterAction::getActionAnimation()
{
    if (loopCount_) {
        patternIndex_ = loopCount_ - 1;
    }
    switch (patternIndex_) {
    case 0:
        return MonsterData::getRecord(index_)->getAnim1();
    case 1:
        return MonsterData::getRecord(index_)->getAnim2();
    case 2:
        return MonsterData::getRecord(index_)->getAnim3();
    case 3:
        return MonsterData::getRecord(index_)->getAnim4();
    case 4:
        return MonsterData::getRecord(index_)->getAnim5();
    case 5:
        return MonsterData::getRecord(index_)->getAnim6();
    }
    return MonsterData::getRecord(index_)->getAnimAll();
}

THUMB void status::HaveMonsterAction::setActionFailed(int actionIndex)
{
    int pattern = patternIndex_;
    for (int i = 0; i < PATTERN_MAX; i++) {
        patternIndex_ = i;
        setActionIndexForMonster();
        patternFailedFlag_.set(1 << i);
    }
    patternIndex_ = pattern;
}

THUMB __declspec(noinline) void status::HaveMonsterAction::setActionDisable(bool flag)
{
    if (flag) {
        disablePattern_.set(1 << patternIndex_);
    } else {
        disablePattern_.remove(1 << patternIndex_);
    }
}

THUMB bool status::HaveMonsterAction::isActionDisable()
{
    return disablePattern_.check(1 << patternIndex_);
}

THUMB bool status::HaveMonsterAction::isActionAllDisable()
{
    if ((disablePattern_.flag_ & 0x3f) == 0x3f) {
        return true;
    }
    return false;
}

THUMB void status::HaveMonsterAction::setActionDisable2nd()
{
    disablePattern2nd_.set(1 << patternIndex_);
}

THUMB bool status::HaveMonsterAction::isActionDisable2nd()
{
    return disablePattern2nd_.check(1 << patternIndex_);
}

THUMB bool status::HaveMonsterAction::isActionAllDisable2nd()
{
    if ((disablePattern2nd_.flag_ & 0x3f) == 0x3f) {
        return true;
    }
    return false;
}

THUMB bool status::HaveMonsterAction::isRestOneAction2nd()
{
    int count = 0;
    int rest = -1;
    for (int i = 0; i < PATTERN_MAX; i++) {
        if (disablePattern2nd_.check(1 << i)) {
            count++;
        } else {
            rest = i;
        }
    }
    if (count == 5) {
        patternIndex_ = rest;
        return true;
    }
    return false;
}

THUMB void status::HaveMonsterAction::setRestOne()
{
    int enable[PATTERN_MAX] = { 1, 1, 1, 1, 1, 1 };
    for (int i = 0; i < PATTERN_MAX; i++) {
        if (disablePattern_.check(1 << i)) {
            enable[i] = 0;
        }
        if (disablePattern2nd_.check(1 << i)) {
            enable[i] = 0;
        }
        if (groupControl_[groupIndex_].flag_ & (1 << i)) {
            enable[i] = 0;
        }
    }
    int count = 0;
    int rest = 0;
    for (int i = 0; i < PATTERN_MAX; i++) {
        if (enable[i]) {
            count++;
            rest = i;
        }
    }
    if (count == 1) {
        patternIndex_ = rest;
    }
}

THUMB int status::HaveMonsterAction::getRestNum()
{
    int enable[PATTERN_MAX] = { 1, 1, 1, 1, 1, 1 };
    for (int i = 0; i < PATTERN_MAX; i++) {
        if (disablePattern_.check(1 << i)) {
            enable[i] = 0;
        }
        if (disablePattern2nd_.check(1 << i)) {
            enable[i] = 0;
        }
        if (groupControl_[groupIndex_].flag_ & (1 << i)) {
            enable[i] = 0;
        }
    }
    int count = 0;
    for (int i = 0; i < PATTERN_MAX; i++) {
        if (enable[i]) {
            count++;
        }
    }
    return count;
}

THUMB bool status::HaveMonsterAction::isUseMp()
{
    if (haveStatusInfo_ == 0) {
        return true;
    }
    int mp = UseAction::getUseMp(actionIndex_);
    if (mp == 0xff && haveStatusInfo_->getMp() > 0) {
        return true;
    }
    if (haveStatusInfo_->getMp() >= mp) {
        return true;
    }
    return false;
}

THUMB int status::HaveMonsterAction::isMahoton()
{
    if (haveStatusInfo_ == 0) {
        return false;
    }
    if ((char)((ActionParam::getRecord(actionIndex_)->byte_4B & 0x10) >> 4)) {
        return haveStatusInfo_->statusChange_.isEnable(ActionParam::ACTIONTYPE_MAHOTON);
    }
    return false;
}

THUMB int status::HaveMonsterAction::isFizzleZone()
{
    if (haveStatusInfo_ == 0) {
        return false;
    }
    if ((char)((ActionParam::getRecord(actionIndex_)->byte_4B & 0x10) >> 4)) {
        return haveStatusInfo_->statusChange_.isEnable(ActionParam::ACTIONTYPE_FIZZLEZONE);
    }
    return false;
}

THUMB int status::HaveMonsterAction::isNoDance()
{
    if (haveStatusInfo_ == 0) {
        return false;
    }
    if ((char)(ActionParam::getRecord(actionIndex_)->byte_4C & 0x1)) {
        return haveStatusInfo_->statusChange_.isEnable(ActionParam::ACTIONTYPE_ODORIFUJI);
    }
    return false;
}

THUMB bool status::HaveMonsterAction::checkRestMP_Mahoton()
{
    if (!isUseMp() || isMahoton() || isFizzleZone() || isNoDance()) {
        setActionDisable(true);
        return false;
    }
    setActionDisable(false);
    return true;
}

THUMB void status::HaveMonsterAction::setLoopCount(bool flag)
{
    switch (MonsterData::getRecord(index_)->getPattern()) {
    case 4:
        actionCount_++;
        break;
    case 5:
        if (!flag) {
            actionCount_++;
        }
        break;
    case 6:
        if (!flag) {
            actionCount_++;
        }
        break;
    }
}

THUMB void status::HaveMonsterAction::clearGroupControl()
{
    for (int i = 0; i < 4; i++) {
        groupControl_[i].flag_ = 0;
    }
}

THUMB void status::HaveMonsterAction::setGroupControl()
{
    if (patternIndex_ <= 6 && group_[patternIndex_]) {
        groupControl_[groupIndex_].flag_ |= 1 << patternIndex_;
    }
}

THUMB void status::HaveMonsterAction::removeGroupControl()
{
    if (patternIndex_ <= 6 && group_[patternIndex_]) {
        groupControl_[groupIndex_].flag_ &= ~(1 << patternIndex_);
    }
}

THUMB bool status::HaveMonsterAction::checkGroupControl()
{
    if (group_[patternIndex_]) {
        int control = groupControl_[groupIndex_].flag_;
        if (control & (1 << patternIndex_)) {
            return false;
        }
    }
    return true;
}

THUMB void status::HaveMonsterAction::startBattle()
{
    for (int i = 0; i < 4; i++) {
        groupLoop_[i] = 0;
    }
}

THUMB void status::HaveMonsterAction::execStartOfRound()
{
    disablePattern2nd_.clear();
}
