#include "ov000/btl/MonsterAnimInfo.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/ActionParam.hpp"

#pragma thumb on

inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline dq6::level::MonsterData* dq6::level::MonsterData::getRecord(int index) { return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned short dq6::level::MonsterData::getAnimIndex() { return animIndex; }
inline dq6::level::MonsterAnim* dq6::level::MonsterAnim::getRecord(int index) { return (MonsterAnim*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned int dq6::level::MonsterAnim::getArraySize() { return binary_.getRecordCount(); }
inline unsigned short dq6::level::MonsterAnim::getIndex() { return index; }
inline unsigned short dq6::level::MonsterAnim::getAction() { return action; }
inline unsigned char dq6::level::MonsterAnim::getAnim() { return anim; }

int btl::getMonsterAnimIndex(unsigned short monsterId, unsigned short actionId, unsigned short animId)
{
    int index = dq6::level::MonsterData::getRecord(monsterId)->getAnimIndex();
    for (int i = index; i < dq6::level::MonsterAnim::getArraySize(); i++) {
        if (dq6::level::MonsterAnim::getRecord(i)->getAction() == actionId && dq6::level::MonsterAnim::getRecord(i)->getAnim() == animId) {
            return i;
        }
        if (dq6::level::MonsterAnim::getRecord(i)->getIndex() != monsterId && dq6::level::MonsterAnim::getRecord(i)->getIndex() != 0) {
            return 0;
        }
    }
    return 0;
}

// DQ VI: actionIndex is an ActionParam record, its animAction is looked up
int btl::getMonsterAnimIndex(unsigned short monsterId, unsigned short actionIndex)
{
    int index = dq6::level::MonsterData::getRecord(monsterId)->getAnimIndex();
    int actionId = dq6::level::ActionParam::getRecord(actionIndex)->animAction;
    for (int i = index; i < dq6::level::MonsterAnim::getArraySize(); i++) {
        if (dq6::level::MonsterAnim::getRecord(i)->getAction() == actionId) {
            return i;
        }
        if (dq6::level::MonsterAnim::getRecord(i)->getIndex() != monsterId && dq6::level::MonsterAnim::getRecord(i)->getIndex() != 0) {
            return 0;
        }
    }
    return 0;
}
