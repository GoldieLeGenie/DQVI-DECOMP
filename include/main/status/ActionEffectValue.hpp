#pragma once
#include <globaldefs.h>

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI (iOS status::ActionEffectValue): the damage and recovery values of an action
    struct ActionEffectValue {
        static int specialTargetEffectValue_;
        static int normalAttackFlag_;       // the value comes from the action itself, not from the attack

        static void execActionDefence(UseActionParam* useActionParam);
        static void execActionDefenceBasic(UseActionParam* useActionParam);
        static void addActionDefence(UseActionParam* useActionParam, int ratio);
        static void clearEffectValue();
        static void setEffectValue(UseActionParam* useActionParam, bool flag);
        static void setEffectValueNormalAttack(UseActionParam* useActionParam);
        static void setEffectValueBasic(UseActionParam* useActionParam);
        static void setEffectValueAdd(UseActionParam* useActionParam, int ratio, int offset);
        static void execEffectValueWithEquipment(UseActionParam* useActionParam);
        static void setEffectValueWithEquipmentAttack(UseActionParam* useActionParam);
        static short getEffectValueWithEquipmentAttackAI(int actionIndex, CharacterStatus* actor, CharacterStatus* target, short value);
        static void setEffectValueWithEquipmentDefence(UseActionParam* useActionParam);
        static int getDamageValueWithEquipmentDefence(int itemIndex, int actionIndex);
        static void setEffectValueWithEquipmentActionDefence(UseActionParam* useActionParam);
        static void setEffectValueException(UseActionParam* useActionParam);
        static int getTotalEffectValue(int actionIndex, CharacterStatus* actor, CharacterStatus* target, int value, int targetCount, int targetIndex);
        static int getEffectValue(int actionIndex, CharacterStatus* actor, CharacterStatus* target, int value, int targetCount, int targetIndex, int total);   // DS: int (iOS: bool)
        static void setEffectValueWithDoubleAttack(UseActionParam* useActionParam);
    };
} // namespace status
