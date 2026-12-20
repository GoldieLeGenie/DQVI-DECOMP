#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/ExtraAction.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

#pragma always_inline off

template <> inline int dss::max<int>(int a, int b)
{
    return (a > b) ? a : b;
}

template <> inline int dss::min<int>(int a, int b)
{
    return (a < b) ? a : b;
}

template <> inline int dss::clamp<int>(int a, int b, int c)
{
    return min(max(a, b), c);
}

THUMB status::DeadMonsterCollection::DeadMonsterCollection()
{
}

THUMB status::DeadMonsterCollection::~DeadMonsterCollection()
{
}

THUMB status::DeadMonsterCollection* status::DeadMonsterCollection::getSingleton()
{
    static DeadMonsterCollection s_instance;
    return &s_instance;
}

THUMB void status::DeadMonsterCollection::initialize()
{
    g_Monster.setDropItem(0);
    g_Monster.setDropItemMonster(-1);
    for (int i = 0; i < COFFIN_MAX; i++) {
        coffin_[i].cleanup();
    }
    coffinCount_ = 0;
}

THUMB void status::DeadMonsterCollection::clearBeatMonsterData()
{
    beatCount_ = 0;
    escapeCount_ = 0;
    takeUpCount_ = 0;
    callMonsterInfo_ = 0;
}

THUMB void status::DeadMonsterCollection::retireActor()
{
    g_Monster.getCount();
    if (g_Monster.getBattleCount() == 1) {
        checkDeathMonster();
        return;
    }
    if (g_Monster.getBattleCount()) {
        checkDeathMonster();
        return;
    }
    checkDeathMonster();
}

THUMB void status::DeadMonsterCollection::checkDeathMonster()
{
    int count = g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        HaveStatusInfo& info = g_Monster.getMonsterStatus(i).haveStatusInfo_;
        if (!info.isDeath()) {
            continue;
        }
        if (info.isEscapeFlag()) {
            escapeCount_++;
            continue;
        }
        if (info.isDisappearFlag() && g_Monster.getMonsterStatus(i).isTakeUpMonsterDrop()) {
            takeUpCount_++;
            continue;
        }
        if (!info.isDeath() || info.isRebirthReserved()) {
            continue;
        }
        if (!g_Monster.getMonsterStatus(i).isTakeUpMonsterDrop()) {
            beatCount_++;
            execMonsterDeath(i);
            g_Monster.getMonsterStatus(i).setTakeUpMonsterDrop(true);
        }
        unsigned short monsterIndex = callMonsterInfo_;
        switch (callMonsterInfo_ & 0xffff0000) {
        case 0x10000:
            if (monsterIndex != g_Monster.getMonsterIndex(i)) {
                callMonsterInfo_ = g_Monster.getMonsterIndex(i) | 0x20000;
            }
            break;
        case 0x20000:
            break;
        case 0x40000:
            if (monsterIndex != g_Monster.getMonsterIndex(i)) {
                callMonsterInfo_ = g_Monster.getMonsterIndex(i) | 0x20000;
            } else {
                callMonsterInfo_ = g_Monster.getMonsterIndex(i) | 0x10000;
            }
            break;
        default:
            callMonsterInfo_ = g_Monster.getMonsterIndex(i) | 0x40000;
            break;
        }
    }
    clearDeadMonster();
    setCallMonster(false);
}

THUMB void status::DeadMonsterCollection::clearDeadMonster()
{
    MonsterStatus* dead[12] = { 0 };
    for (int i = 0; i < 12; i++) {
        dead[i] = 0;
    }
    int count = g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        MonsterStatus& monster = g_Monster.getMonsterStatus(i);
        HaveStatusInfo& info = monster.haveStatusInfo_;
        if (info.isDeath()) {
            dead[i] = &monster;
            if (info.isEscapeFlag() || info.isDisappearFlag()) {
                info.setEscapeFlag(false);
                info.setDisappearFlag(false);
            } else {
                addCoffin(i);
            }
        }
    }
    for (int i = 0; i < count; i++) {
        if (dead[i]) {
            g_Monster.MonsterPartyWithDraw::del(dead[i]);
        }
    }
}

THUMB int status::DeadMonsterCollection::searchCoffinGroup(int monsterIndex)
{
    int i;
    int count = coffinCount_;
    for (i = 0; i < count; i++) {
        CoffinStatus& coffin = coffin_[i];
        if (monsterIndex == coffin.monsterIndex_) {
            return coffin.group_;
        }
    }
    return -1;
}

THUMB void status::DeadMonsterCollection::addCoffinCount()
{
    coffinCount_++;
    coffinCount_ = dss::clamp<int>(coffinCount_, 0, 9);
}

THUMB void status::DeadMonsterCollection::subCoffinCount()
{
    coffinCount_--;
    coffinCount_ = dss::clamp<int>(coffinCount_, 0, 9);
}

THUMB void status::DeadMonsterCollection::addCoffin(int index)
{
    MonsterStatus& monster = g_Monster.getMonsterStatus(index);
    int position;
    if (monster.haveStatusInfo_.drawCtrlId_ >= 0 && !monster.haveStatusInfo_.isRebirthReserved()) {
        position = btl::BattleMonsterDraw2::getSingleton().getMonsterPositionGround(monster.haveStatusInfo_.drawCtrlId_);
    } else {
        position = monster.positionGround_;
    }
    int count = coffinCount_;
    if (count < 9) {
        int sortIndex = monster.sortIndex_;
        int group = monster.characterGroup_;
        int monsterIndex = monster.characterIndex_;
        coffin_[count].setup(monsterIndex, group, sortIndex, position, monster.haveStatusInfo_.getMp());
        addCoffinCount();
    }
}

THUMB int status::DeadMonsterCollection::reviveDeadMonster(int coffinIndex)
{
    CoffinStatus& coffin = coffin_[coffinIndex];
    int ctrl = -1;
    int group = searchFreeGroup(coffin.group_, coffin.monsterIndex_);
    if (group < 0) {
        return -1;
    }
    if (btl::BattleMonsterDraw2::getSingleton().isCallFriend(coffin.monsterIndex_) &&
        btl::BattleMonsterDraw2::getSingleton().getMonsterCount() < 12 &&
        g_Monster.getMonsterCountInGroupExist(coffin.group_) < 8 && g_Monster.getCount() < 12) {
        MonsterParty::sortCountEnable_ = 0;
        ctrl = g_Monster.addNoDraw(group, coffin.monsterIndex_, coffin.positionGround_);
        MonsterStatus& monster = g_Monster.getMonsterStatus(ctrl);
        monster.haveStatusInfo_.setDeath();
        monster.haveStatusInfo_.setMp(coffin.mp_);
        monster.haveStatusInfo_.setRebirthReserved(true);
        if (!g_Monster.isSameSortIndex(coffin.monsterIndex_, coffin.sortIndex_)) {
            monster.sortIndex_ = coffin.sortIndex_;
        }
        monster.positionGround_ = coffin.positionGround_;
    }
    if (ctrl == -1) {
        return ctrl;
    }
    for (; coffinIndex < COFFIN_MAX - 1; coffinIndex++) {
        coffin_[coffinIndex].monsterIndex_ = coffin_[coffinIndex + 1].monsterIndex_;
        coffin_[coffinIndex].group_ = coffin_[coffinIndex + 1].group_;
        coffin_[coffinIndex].sortIndex_ = coffin_[coffinIndex + 1].sortIndex_;
        coffin_[coffinIndex].positionGround_ = coffin_[coffinIndex + 1].positionGround_;
        coffin_[coffinIndex].mp_ = coffin_[coffinIndex + 1].mp_;
    }
    coffin_[COFFIN_MAX - 1].cleanup();
    subCoffinCount();
    return ctrl;
}

THUMB int status::DeadMonsterCollection::searchFreeGroup(int group, int monsterIndex)
{
    if (!g_Monster.getMonsterCountInGroupExist(group)) {
        return group;
    }
    if (monsterIndex == g_Monster.getMondeterIndexFromGroupIndex(group)) {
        return group;
    }
    int freeGroup = g_Monster.getMonsterGroupForMonsterIndex(monsterIndex);
    if (freeGroup < 0) {
        for (int i = 0; i < 4; i++) {
            if (!g_Monster.getMonsterCountInGroupExist(i)) {
                freeGroup = i;
                break;
            }
        }
    }
    return freeGroup;
}

THUMB void status::DeadMonsterCollection::execMonsterDeath(int index)
{
    MonsterStatus& monster = g_Monster.getMonsterStatus(index);
    if (monster.haveStatusInfo_.isEscapeFlag() == true) {
        return;
    }
    g_Party.battleExp_ += monster.haveStatusInfo_.getExp();
    g_Party.battleGold_ += monster.haveStatusInfo_.getGold();
    int bookIndex = g_BattleResult.getMonsterBookIndex(monster.characterIndex_);
    if (bookIndex != -1) {
        g_BattleResult.addMonsterCount(bookIndex);
        g_BattleResult.regenesisMonsterLevel(bookIndex, PartyStatusUtility::getMaxLevel());
    }
}

THUMB status::CoffinStatus::CoffinStatus()
{
}

THUMB status::CoffinStatus::~CoffinStatus()
{
}

THUMB void status::CoffinStatus::setup(int monsterIndex, int group, int sortIndex, int positionGround, short mp)
{
    monsterIndex_ = monsterIndex;
    group_ = group;
    sortIndex_ = sortIndex;
    positionGround_ = positionGround;
    mp_ = mp;
}

THUMB void status::CoffinStatus::cleanup()
{
    monsterIndex_ = -1;
    group_ = -1;
    sortIndex_ = -1;
    positionGround_ = 0;
    mp_ = 0;
}
