#pragma once
#include <globaldefs.h>
#include "main/status/GameFlag.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "ov000/btl/BattleSelectTargetParam.hpp"
#include "main/dss/DssUtils.hpp"

namespace status {
    struct CharacterStatus;
    struct PlayerStatus;
}

namespace btl {
    // DQ VI layout (0x1AC bytes)
    struct AutoActionParam {
        static const int MONSTER_MAX = 12;

        enum ENABLE_TYPE {
            ENABLE_DAMAGE = 0,
            ENABLE_PRIORITY = 1,
            ENABLE_ALL = 2,
        };

        // vtable                                                   // 0x000
        status::CharacterStatus* player_;                           // 0x004
        int actionIndex_;                                           // 0x008
        int addActionIndex_;                                        // 0x00C the action added by the weapon
        int itemIndex_;                                             // 0x010
        int effectValue_;                                           // 0x014
        int targetCount_;                                           // 0x018
        short targetEffectValue_[MONSTER_MAX];                      // 0x01C
        short targetAddEffectValue_[MONSTER_MAX];                   // 0x034 effect of the added action
        short targetActionDefence_[MONSTER_MAX];                    // 0x04C
        short targetAddActionDefence_[MONSTER_MAX];                 // 0x064
        int lastEffectValue_[MONSTER_MAX];                          // 0x07C
        int targetGroupEffectValue_[5];                             // 0x0AC
        int targetGroupEffectValueCount_[5];                        // 0x0C0
        int maxGroup_;                                              // 0x0D4
        int maxIndex_;                                              // 0x0D8
        status::CharacterStatus* maxTarget_;                        // 0x0DC
        int maxDamageRateIndex_;                                    // 0x0E0
        int allDefeat_;                                             // 0x0E4
        short lastDamageRate_[MONSTER_MAX];                         // 0x0E8
        BattleSelectTargetParam battleSelectTargetParam_;           // 0x100

        static status::GameFlag actionFlag_[5];
        static int bossFlag_;
        static int turnCount_;
        static int commandType_;
        static dss::FlagArray<224> disableAction_;
        static int actionDefenceEnable_;
        static int enemyType_;

        AutoActionParam();
        ~AutoActionParam();
        int setup(int actionIndex, int itemIndex, status::CharacterStatus* player, ENABLE_TYPE type);
        void clear();
        virtual void setupBefore();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        void calcActionDefence();
        virtual void calcActionDefenceException();
        void calcTargetEffectValue();
        virtual void calcCorrectEffectValue();
        virtual void calcCorrectEffectValueException();
        virtual void calcGroupValue();
        void calcAllValue();
        virtual void calcTargetCount();
        virtual void calcSelectGroupPreview();
        void calcSelectGroup();
        void calcSelectIndex();
        int getSelectValue();
        void calcCorrectEffectValueMahokanta();
        void calcCorrectEffectValueFollowWind();
        void calcCorrectEffectValueSleep();
        void calcCorrectEffectValueSpazz();
        void calcCorrectEffectValueMyself();
        int getPriorityValue();
        int getDamageValue();
        void enableTargetMahotone(BattleSelectTargetParam& param);
        void enableTargetMahotoneForPlayer(BattleSelectTargetParam& monster, BattleSelectTargetParam& player);
        void enableTargetMahotoneToEnemy(BattleSelectTargetParam& monster, BattleSelectTargetParam& player);
        void enableTargetFubaha(BattleSelectTargetParam& player, BattleSelectTargetParam& monster);
        void enableTargetFollowWind(BattleSelectTargetParam& player, BattleSelectTargetParam& monster);
        void enableTargetMahokite(int action, BattleSelectTargetParam& monster, BattleSelectTargetParam& player);
        void enableTargetInstantDeath(int action, BattleSelectTargetParam& monster, BattleSelectTargetParam& player);
        void enableTargetDance(BattleSelectTargetParam& param);
        void enableTargetMpUse(BattleSelectTargetParam& param);
        void enableTargetDefenceDown(BattleSelectTargetParam& param);
        void enableMpZeroTargetEnable(int action, BattleSelectTargetParam& param);
        void enableNoMpZeroTargetEnable(BattleSelectTargetParam& param);
        bool checkTargetHaveMahotoneAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveMahotoneToEnemyAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveFubahaAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveFollowWindAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveMahokiteAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveInstantDeathAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveDanceAction(int index, BattleSelectTargetParam& param);
        bool checkTargetHaveMpUse(int index, BattleSelectTargetParam& param);
        void disableTarget2Count(int action, BattleSelectTargetParam& param);
        void disableTarget2CountInGroup(int group, int action, BattleSelectTargetParam& param);
        void disableTargetCountTwoOver(BattleSelectTargetParam& param);
        void disableTargetCountTwoUnder(BattleSelectTargetParam& param);
        void setAttackValuePriority(BattleSelectTargetParam& param);
        void disableDoubleAction(int action, BattleSelectTargetParam& param);
        void disableOnceUse(int action, BattleSelectTargetParam& param);
        void disableOnceUseInGroup(int group, int action, BattleSelectTargetParam& param);
        bool checkActionDefence(int index);
        static void setEnemyType();
        static int getEnemyType();
        static bool checkHeavyEnemy();
        static void setDisableAction();
        static bool isDisableAction(int action);
        void print();
    };

    struct AttackAutoActionParam : AutoActionParam {
        int attackKind_;                                            // 0x1AC

        AttackAutoActionParam();                                    // inline (AutoAction.cpp)
        ~AttackAutoActionParam();
        virtual void setupBefore();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcActionDefenceException();
        virtual void calcCorrectEffectValue();
        virtual void calcTargetCount();
        virtual void calcSelectGroupPreview();
    };

    struct RecoveryAutoActionParam : AutoActionParam {
        RecoveryAutoActionParam();                                  // inline (AutoAction.cpp)
        ~RecoveryAutoActionParam();
        virtual void setupTarget();
        virtual void calcEffectValue();
        virtual void calcEffectValueException();
        virtual void calcCorrectEffectValue();
        virtual void calcTargetCount();
        bool isMemberHpDown(int persent);
        bool isMemberDeath();
        int getMemberSpazz();
        int getMemberVenom();
        int getMemberSleep();
    };

    struct AssistAutoActionParam : AutoActionParam {
        int baseCondition_;                                         // 0x1AC

        static BattleSelectTargetParam playerBattleSelectTargetParam_;
        static BattleSelectTargetParam monsterBattleSelectTargetParam_;

        AssistAutoActionParam();
        ~AssistAutoActionParam();                                   // inline (AutoAction.cpp)
        virtual void calcEffectValue();
        virtual void calcCorrectEffectValue();
        void checkBaseCondition(int condition);
        virtual void calcSelectGroupPreview();
    };

    // DQ VI layout (0xE8E8, the global autoAction is defined in BattleActor.cpp)
    struct AutoAction {
        static const int ATTACK_MAX = 0x42;
        static const int RECOVERY_MAX = 0x10;
        static const int DEFENCE_MAX = 8;
        static const int ASSIST_MAX = 0x30;
        static const int ACTION_MAX = ATTACK_MAX + RECOVERY_MAX + DEFENCE_MAX + ASSIST_MAX;

        status::PlayerStatus* player_;                              // 0x0000
        int attackCount_;                                           // 0x0004
        int allDefeat_;                                             // 0x0008 an attack action defeats every target
        int recoveryCount_;                                         // 0x000C
        int defenceCount_;                                          // 0x0010
        int assistCount_;                                           // 0x0014
        int attackMaxIndex_;                                        // 0x0018
        int recoveryMaxIndex_;                                      // 0x001C
        int defenceMaxIndex_;                                       // 0x0020
        int assistMaxIndex_;                                        // 0x0024
        AttackAutoActionParam attackActionParam_[ATTACK_MAX];       // 0x0028
        RecoveryAutoActionParam recoveryActionParam_[RECOVERY_MAX]; // 0x6F88
        AssistAutoActionParam defenceActionParam_[DEFENCE_MAX];     // 0x8A48 the assist actions of the base condition only (AIParam)
        AssistAutoActionParam assistActionParam_[ASSIST_MAX];       // 0x97C8
        int unused_e8c8;                                      // 0xE8C8
        int unused_e8cc;                                      // 0xE8CC
        int turnCount_;                                             // 0xE8D0
        int debugCount_;                                            // 0xE8D4
        int selectAction_;                                          // 0xE8D8
        int selectGroup_;                                           // 0xE8DC
        int selectTarget_;                                          // 0xE8E0
        int fewMonsters_;                                      // 0xE8E4 0 in the command mode 1 against 6 monsters or more

        static int attackActionRatio_;

        AutoAction();
        ~AutoAction();
        void clear();
        void setup(status::PlayerStatus* player, int count, int round);
        void record(int actionIndex);
        void selectAction();
        void selectMaxAction();
        void setRandomAction();
        void setSelectAction();
        void add(int actionIndex, int itemIndex);
        bool validAction(int actionIndex);
        void selectMaxActionAttack();
        void selectMaxActionAssist();
        void selectMaxActionDefence();
        void selectMaxActionRecovery();
        void setSelectAttackAction(bool flag);
        void setForceSelectNormalAttack();
        void setSelectRecoveryAction();
        void setSelectAssistAction();
        void setAssistAction();
        void setForceDefenceAction();
        void setDefenceAction();
        void setRecoveryAction();
        void setRebirthAction();
        void setAntiSpazzAction();
        void setAntiVenomAction();
        void setAntiSleepAction();
        void setAction(int actionIndex, int itemIndex, int groupIndex, int targetIndex, status::CharacterStatus* target);
        void setDebugAction();
        void setDebugDefenceAction();
        void setDebugConfuseAction();
        void setDebugNormalAttackAction(int count);
        void setDebugParupunteAction();
        void setDebugMoreMemoryAction();
    };

    extern AutoAction autoAction;
}
