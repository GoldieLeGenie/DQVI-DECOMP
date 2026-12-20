#include "ov000/status/MonsterParty.hpp"
#include "main/status/BattleResult.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

#pragma always_inline off

using dq6::level::MonsterData;

inline MonsterData* MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline int status::MonsterStatus::getMonsterIndex() { return characterIndex_; }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

THUMB inline status::MonsterParty::~MonsterParty() {}

int status::MonsterParty::sortCount_[SORT_MAX];

status::MonsterPartyWithDraw status::g_Monster;

THUMB int status::MonsterPartyWithDraw::add(int monsterGroup, int monsterIndex, bool flag)
{
    int ctrlId = MonsterParty::add(monsterGroup, monsterIndex, true);
    int bookIndex = g_BattleResult.getMonsterBookIndex(monsterIndex);
    if (bookIndex != -1) {
        g_BattleResult.setMonsterEncount(bookIndex, true);
    }
    int ctrlIdDraw = btl::BattleMonsterDraw2::getSingleton().setup(monsterGroup, monsterIndex, flag);
    monster_[ctrlId].getHaveStatusInfo().setDrawCtrlId(ctrlIdDraw);
    if (!flag) {
        monster_[ctrlId].getHaveStatusInfo().execStartOfBattle();
        if (monsterIndex == 0x6a) {
            dss::Fix32Vector3 position(0, 0, 0);
            btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).setPosition(position);
        } else {
            btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).startAnimation(0x21);
        }
    }
    return ctrlId;
}

THUMB int status::MonsterPartyWithDraw::addNoDraw(int monsterGroup, int monsterIndex, int param)
{
    int ctrlId = MonsterParty::add(monsterGroup, monsterIndex, true);
    int bookIndex = g_BattleResult.getMonsterBookIndex(monsterIndex);
    if (bookIndex != -1) {
        g_BattleResult.setMonsterEncount(bookIndex, true);
    }
    monster_[ctrlId].getHaveStatusInfo().setHp(0);
    monster_[ctrlId].getHaveStatusInfo().setDrawCtrlId(-1);
    btl::BattleMonsterDraw2::getSingleton().setAddNoDrawParam(param);
    int ctrlIdDraw = btl::BattleMonsterDraw2::getSingleton().setup(monsterGroup, monsterIndex, false);
    btl::BattleMonsterDraw2::getSingleton().getMonster(ctrlIdDraw).startAnimation(0x21);
    monster_[ctrlId].getHaveStatusInfo().setDrawCtrlId(ctrlIdDraw);
    monster_[ctrlId].getHaveStatusInfo().execStartOfBattle();
    return ctrlId;
}

THUMB void btl::BattleMonsterDraw2::setAddNoDrawParam(int param)
{
    addNoDrawParam_ = param;
}

THUMB void status::MonsterPartyWithDraw::del(int ctrl)
{
    int ctrlIdDraw = monster_[ctrl].getHaveStatusInfo().drawCtrlId_;
    if (ctrlIdDraw != -1) {
        btl::BattleMonsterDraw2::getSingleton().cleanup(ctrlIdDraw, true);
    }
    MonsterParty::del(ctrl);
}

THUMB void status::MonsterPartyWithDraw::del(MonsterStatus* monster)
{
    int ctrlIdDraw = monster->getHaveStatusInfo().drawCtrlId_;
    if (ctrlIdDraw != -1) {
        btl::BattleMonsterDraw2::getSingleton().cleanup(ctrlIdDraw, true);
    }
    MonsterParty::del(monster);
}

THUMB void status::MonsterParty::checkDropItemMonster(int index)
{
    MonsterStatus& monster = getMonsterStatus(index);
    if (monster.getHaveStatusInfo().isDeath() && !monster.getHaveStatusInfo().isEscapeFlag() && !monster.getHaveStatusInfo().isDisappearFlag()) {
        int count = getCount();
        for (int i = 0; i < count; i++) {
            if (&getMonsterStatus(i) == &monster) {
                checkDropItem(i);
            }
        }
    }
}

THUMB void status::MonsterParty::checkDropItem(int ctrl)
{
    int monsterIndex = getMonsterStatus(ctrl).getMonsterIndex();
    if (getMonsterStatus(ctrl).getHaveStatusInfo().isEscapeFlag() || getMonsterStatus(ctrl).getHaveStatusInfo().isDisappearFlag()) {
        return;
    }
    if (MonsterData::getRecord(monsterIndex)->ratio) {
        partyMonster_ = getMonsterStatus(ctrl).getMonsterIndex();
    }
    if (MonsterData::getRecord(monsterIndex)->item != 0 && !dropFlag_) {
        dropItem_ = getMonsterStatus(ctrl).getDropItem();
        dropItemMonster_ = monsterIndex;
        if ((char)(MonsterData::getRecord(dropItemMonster_)->byte_12 & 0xf) == 1) {
            dropFlag_ = 1;
        }
    }
}

THUMB void status::MonsterParty::setDropItem(int item)
{
    dropItem_ = item;
}

THUMB int status::MonsterParty::getDropItem()
{
    return dropItem_;
}

THUMB void status::MonsterParty::setDropItemMonster(int monster)
{
    dropItemMonster_ = monster;
}

THUMB int status::MonsterParty::getDropItemMonster()
{
    return dropItemMonster_;
}

THUMB bool status::MonsterParty::isDemolition()
{
    int alive = 0;
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (getMonsterStatus(i).isBattleEnable()) {
            alive++;
        }
    }
    if (alive == 0) {
        return true;
    }
    return false;
}

THUMB void status::MonsterParty::setNoDamageEnable(int flag)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        getMonsterStatus(i).getHaveStatusInfo().noDamage_ = flag;
    }
}

THUMB status::MonsterPartyWithDraw::MonsterPartyWithDraw()
{
}
