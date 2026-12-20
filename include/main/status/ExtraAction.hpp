#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/CharacterStatus.hpp"

namespace status
{
    bool isNormalAttack(int actionIndex);                   // DQ VI: actions 0x46 and 0x211
    bool isDoubleAction(CharacterStatus* actor, int actionIndex);
    bool isMultiTargetEquipment(CharacterStatus* actor, int actionIndex);  // DQ VI: group or all
    int isGroupTargetEquipment(CharacterStatus* actor, int actionIndex);    // DQ VI: int (compared by isMultiTargetEquipment)
    int isAllTargetEquipment(CharacterStatus* actor, int actionIndex);
    int getUsuallyAttackEffectValue(CharacterStatus* actor, CharacterStatus* target);
    int getLastUsuallyAttackEffectValue();                  // DQ VI: the value before the critical hit
    int getUsuallyAttackEffectValueForAI(CharacterStatus* actor, CharacterStatus* target);
    int getKaishinAttackEffectValue(CharacterStatus* actor, CharacterStatus* target);
    int getMultiTargetEffectValue(int level, int value);             // DQ VI: value lowered by level (80, 70, 50, 30, 20 %)
    bool isPriorityAction(int actionIndex);
    bool isRoundAfterAction(int actionIndex);               // DQ VI: actions 0x20f and 0x213
    int getActionRandomVariation(int value, int under, int over);    // DQ VI: a second copy, the other one is in RandomVariation
    bool isExecRula();
    bool isExecRiremito();
    bool isExecImpas();
    int isExecFloomi();                                 // DQ VI: town part
    bool isExecToherosu();                              // DQ VI: StageAttribute::isEncount
    bool isExecOhgoe();                                 // DQ VI: StageAttribute::isOogoe
    bool isExecKuchibue();                              // DQ VI: an encounter can be forced
    bool isExecShinobiashi();
    bool isExecRemilama();                              // DQ VI: town part
    bool isExecMarmaidHarp();                           // DQ VI: field part, asks the field player manager
    void initCallMonster();
    void setCallMonsterCount(int count);
    int getCallMonsterCount();
    CharacterStatus* getCallMonsterStatus(int index);
    void setCallMonsterStatus(int index, CharacterStatus* monster);
    void addCallMonster(CharacterStatus* monster);
    void setCallMonster(bool flag);
    bool callDifferentMonster(int monsterGroup, int monsterIndex);
    void setExecCallFriend(int value);
    int isExecCallFriend();

    extern CharacterStatus* callMonsterStatus[12];
    extern int callMonsterIndex;
    extern int callMonsterCount;
    extern int callMonsterFlag;
    extern int execCallFriend_;
    extern int lastUsuallyAttackEffectValue;
    extern int noUsuallyAttackDamage;
} // namespace status
