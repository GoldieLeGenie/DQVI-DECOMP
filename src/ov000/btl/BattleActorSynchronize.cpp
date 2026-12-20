#pragma ipa file
#include "ov000/btl/BattleActorSynchronize.hpp"
#include "ov000/leveldata/MonsterSynchronize.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

#pragma thumb on

inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline dq6::level::MonsterSynchronize* dq6::level::MonsterSynchronize::getRecord(int index) { return (MonsterSynchronize*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned int dq6::level::MonsterSynchronize::getArraySize() { return binary_.getRecordCount(); }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

void btl::BattleActorSynchronize::startSynchronize(int monster, int action)
{
    for (int i = 0; i < dq6::level::MonsterSynchronize::getArraySize(); i++) {
        if (monster == dq6::level::MonsterSynchronize::getRecord(i)->monster &&
            action == dq6::level::MonsterSynchronize::getRecord(i)->action) {
            setSynchronize(i);
            return;
        }
    }
}

void btl::BattleActorSynchronize::setSynchronize(int index)
{
    int count = status::g_Monster.getCount();
    dq6::level::MonsterSynchronize* record = dq6::level::MonsterSynchronize::getRecord(index);
    if (status::g_Monster.isAlive(record->monster1)) {
        for (int i = 0; i < count; i++) {
            int monster = record->monster1;
            int index = status::g_Monster.getMonsterStatus(i).characterIndex_;
            if (index == monster) {
                int ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
                BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(0);
                int anim = record->anim1;
                BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(anim);
                break;
            }
        }
    }
    if (status::g_Monster.isAlive(record->monster2)) {
        for (int i = 0; i < count; i++) {
            int monster = record->monster2;
            int index = status::g_Monster.getMonsterStatus(i).characterIndex_;
            if (index == monster) {
                int ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
                BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(0);
                int anim = record->anim2;
                BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(anim);
                return;
            }
        }
    }
}
