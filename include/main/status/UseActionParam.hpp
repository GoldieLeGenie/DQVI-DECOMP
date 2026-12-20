#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionMessage.hpp"
#include "main/status/UseActionFlag.hpp"

namespace status
{
    struct CharacterStatus;
    struct HaveItemSack;
    struct BaseHaveItem;

    struct UseActionParam {
        CharacterStatus* actorCharacterStatus_;     // 0x000
        CharacterStatus* targetCharacterStatus_[18];// 0x004
        int targetResult_[18];                      // 0x04C
        CharacterStatus* prevActorCharacterStatus_; // 0x094 the actor kept by setPreviousAction
        CharacterStatus* unknown098_;               // 0x098 the actor before an added action changed it
        int unknown09C_;                            // 0x09C set to 1 by clear
        CharacterStatus* saveTargetCharacterStatus_[18]; // 0x0A0 the targets before a change (ActionCheckTarget::saveTarget)
        int unknown0E8_;                            // 0x0E8
        BaseHaveItem* useBaseHaveItem_;             // 0x0EC the bag of the item used, null for the own items of the actor
        int actionIndex_;                           // 0x0F0
        int unknown0F4_;                            // 0x0F4
        int unknown0F8_;                            // 0x0F8
        int addActionIndex_;                        // 0x0FC
        int preActionIndex_;                        // 0x100
        unsigned char flag104_;                     // 0x104 counter (added actions, BattleActionActor)
        unsigned char flag105_;                     // 0x105 counter (ActionExecAdd)
        unsigned char flag106_;                     // 0x106 counter (ActionExecAdd)
        unsigned char flag107_;                     // 0x107 counter (ActionExecAdd)
        unsigned char targetCount_;                 // 0x108
        unsigned char saveTargetCount_;             // 0x109 targetCount_ when the targets were saved
        unsigned char currentTarget_;               // 0x10A index in targetCharacterStatus_
        unsigned char unknown10B_;                  // 0x10B the current target before an added action
        short unknown10C_;                          // 0x10C
        CharacterStatus* currentTargetStatus_;      // 0x110 the target of the current step (BattleActionFlowExecOneTask)
        int unknown114_;                            // 0x114
        int actionDefenceValue_;                    // 0x118 the defence of the target in 1/1000 (ActionEffectValue)
        int effectValue_;                           // 0x11C
        int effectValueOrg_;                        // 0x120 the effect value before the defence changes it
        int lastAttackEffectValue_;                 // 0x124 getLastUsuallyAttackEffectValue
        int playerEffectValue_;                     // 0x128
        int monsterEffectValue_;                    // 0x12C
        int unknown130_;                            // 0x130 the damage (setDamage)
        int unknown134_;                            // 0x134
        int unknown138_;                            // 0x138
        int unknown13C_;                            // 0x13C an mp value (ActionCheckActor, ActionEffectValue)
        UseActionMessage message_[18];              // 0x140
        int unknown650_;                            // 0x650
        int unknown654_;                            // 0x654
        int unknown658_;                            // 0x658
        int unknown65C_;                            // 0x65C

        UseActionParam() { clear(); }
        ~UseActionParam() {}
        void clear();
        void clearTargetCharacterStatus();
        void clearMessage();
        void setPlayerEffectValue(int value);
        void setMonsterEffectValue(int value);
        void setActionIndex(int index);
        CharacterStatus* getActorCharacterStatus();
        CharacterStatus* getTargetCharacterStatus(int index);
        int getCurrentTargetIndex();
        int getPlayerEffectValue();
        int getMonsterEffectValue();
        UseActionMessage& getUseActionMessage(int index);
        void setTargetCharacterStatus(int index, CharacterStatus* info);
        int getActionIndex();
        void setAddActionIndex(int actionIndex);
        void setTargetCount(int count);
        int getTargetCount();
        void setEffectValue(int value);
        int getEffectValue();
        void setResult(bool flag);
        int getActionDefenceValue();
        void setActorCharacterStatus(CharacterStatus* info);
        int getPreActionIndex();
        void setActionDefenceValue(int value);
        bool isResult();
        bool isTargetResult(int index);
        int getAddActionIndex();
        void clearAddActionIndex();
        int getItemSortIndex();
        void setCurrentTargetIndex(int index);
        void setItemSortIndex(int sortIndex);
        void setDamage(int dm);
        void setTargetResult(int index, int result);
        void setPreviousAction();
        void setPostAction();
        void setTargetForBakuretsuken();
        void setTargetForSpecialAll();
    };
} // namespace status
