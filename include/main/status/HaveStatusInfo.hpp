#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/ActionDefence.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/HaveJob.hpp"
#include "main/status/StatusChange.hpp"

namespace status {
    // DQ VI layout (0x4C0)
    struct HaveStatusInfo {
        enum Condition {
            ALIVE = 0x0,
            DEAD = 0x1,
            SLEEP = 0x2,
            CONFUSION = 0x3,
            SPAZZ = 0x4,
            SPELL = 0x5,
            POISON = 0x6,
        };
        enum MenuStatusChange {
            Manusa = 0x0,
            Mahoton = 0x1,
            Sleep = 0x2,
            Confusion = 0x3,
            Spazz = 0x4,
            Venom = 0x6,
            Curse = 0x7,
            MaxStatus = 0x8,
        };
        enum DiffStatus {
            BeforeAction = 0x0,
            ExecuteAction = 0x1,
            ResultAction = 0x2,
            SpecialAction = 0x3,
            MaxAction = 0x4,
        };

        // the flag words, named after the moment they are cleared: the battle,
        // the round, the actor, the action and the target
        // battleFlag_
        static const unsigned int FLAG_FUBAHA = 0x1;
        static const unsigned int FLAG_MAGIC_ATTACK = 0x2;
        static const unsigned int FLAG_DANCE_ATTACK = 0x4;
        static const unsigned int FLAG_DISAPPEAR = 0x8;
        static const unsigned int FLAG_ESCAPE = 0x10;
        static const unsigned int FLAG_ALL_KAISHIN = 0x20;
        static const unsigned int FLAG_CLOSE_DOOR = 0x40;
        static const unsigned int FLAG_DEATH_LESSLY = 0x80;
        static const unsigned int FLAG_MOSYAS_TARGET = 0x100;
        static const unsigned int FLAG_MOSYAS_EXEC = 0x200;
        static const unsigned int FLAG_MEGANTE_RING = 0x400;
        static const unsigned int FLAG_MEGAZARU_RING = 0x800;
        static const unsigned int FLAG_VENOM_ACTION = 0x1000;
        static const unsigned int FLAG_CALL_FRIEND = 0x2000;
        static const unsigned int FLAG_MONSTER_LEAVE = 0x4000;
        static const unsigned int FLAG_DEATH_LESSLY_DEATH = 0x8000;
        static const unsigned int FLAG_REBIRTH_RESERVED = 0x10000;
        static const unsigned int FLAG_SPIRIT_SONG = 0x20000;
        static const unsigned int FLAG_ASOBI_SELECT = 0x40000;
        static const unsigned int FLAG_FOLLOW_WIND = 0x80000;
        static const unsigned int FLAG_SHOVED = 0x400000;
        static const unsigned int FLAG_STRAW_ONE_SELECT = 0x800000;
        static const unsigned int FLAG_STRAW_ONE_SELECT_TARGET = 0x1000000;
        static const unsigned int FLAG_CHARACTER_CHANGE = 0x2000000;
        // roundFlag_
        static const unsigned int FLAG_STRAW_ONE_ACTOR = 0x1;
        static const unsigned int FLAG_STRAW_ONE_TARGET = 0x2;
        static const unsigned int FLAG_STRAW_ONE_EXEC = 0x4;
        static const unsigned int FLAG_MANE_MANE = 0x8;
        static const unsigned int FLAG_SLEEP_TURN = 0x10;
        static const unsigned int FLAG_STATUS_CHANGE_RELEASE = 0x20;
        static const unsigned int FLAG_ACTION_MULTIPLE = 0x40;
        static const unsigned int FLAG_ACTION_MULTIPLE_ANIMATION = 0x80;
        static const unsigned int FLAG_DEATH_FOR_RING = 0x100;
        static const unsigned int FLAG_MANEMANE_EXEC = 0x10000;
        static const unsigned int FLAG_ROUND_AFTER_RECOVERY_ACTION = 0x40000;
        // actorFlag_
        static const unsigned int FLAG_ACTION_DISABLE = 0x1;
        static const unsigned int FLAG_TSUKON1 = 0x8;
        static const unsigned int FLAG_TSUKON2 = 0x10;
        static const unsigned int FLAG_MISS = 0x20;
        static const unsigned int FLAG_MONSTER_CHANGE = 0x40;
        static const unsigned int FLAG_KILL_MYSELF = 0x80;
        static const unsigned int FLAG_IMMEDIATE_DEATH_ITEM = 0x100;
        static const unsigned int FLAG_SELF_IMMOLATION = 0x200;
        static const unsigned int FLAG_DISABLE_TEXTURE_CACHE = 0x400;
        static const unsigned int FLAG_COMMAND_RANDOM = 0x800;
        static const unsigned int FLAG_MAGIC_DISABLE = 0x1000;
        static const unsigned int FLAG_YAMABIKO_HAT = 0x40000;
        static const unsigned int FLAG_ACTION_EXEC = 0x80000;
        static const unsigned int FLAG_NO_EXEC_MESSAGE = 0x100000;
        static const unsigned int FLAG_NO_EXEC_MESSAGE2 = 0x200000;
        static const unsigned int FLAG_MEGAZARU_DANCE_SUCCESS = 0x400000;
        static const unsigned int FLAG_MEGAZARU_DANCE_EXECUTE = 0x800000;
        static const unsigned int FLAG_PARRY_EXECUTE = 0x1000000;
        static const unsigned int FLAG_PARRY_SUCCESS = 0x2000000;
        static const unsigned int FLAG_ACTION_ANIMATION_DISABLE = 0x4000000;
        static const unsigned int FLAG_ACTOR_JOUK = 0x8000000;
        static const unsigned int FLAG_MAHOKANTA_COUNTER = 0x10000000;
        static const unsigned int FLAG_ACTION_DESTROY = 0x20000000;
        static const unsigned int FLAG_NOT_ENOUGH_MP = 0x40000000;
        // actionFlag_
        static const unsigned int FLAG_MULTI_ATTACK = 0x2;
        static const unsigned int FLAG_KAISHIN = 0x4;
        static const unsigned int FLAG_SOUND_KAISHIN = 0x1000;
        static const unsigned int FLAG_SOUND_TSUKON = 0x2000;
        static const unsigned int FLAG_PRAY_RING_BREAK = 0x4000;
        static const unsigned int FLAG_ACTION_DEFENCE_SUCCESS = 0x8000;
        static const unsigned int FLAG_ASTORON_FAILED = 0x20000;
        static const unsigned int FLAG_CONDITION_ALIVE_ACTION = 0x40000;
        static const unsigned int FLAG_ZAORARU_FAILED = 0x40000;
        // targetFlag_
        static const unsigned int FLAG_MANUSA_FAILED = 0x1;
        static const unsigned int FLAG_CONDITION_ALIVE = 0x10;
        static const unsigned int FLAG_CONDITION_DEATH = 0x20;
        static const unsigned int FLAG_CONDITION_SPAZZ = 0x40;
        static const unsigned int FLAG_CONDITION_SLEEP = 0x80;
        static const unsigned int FLAG_CONDITION_MP0 = 0x100;
        static const unsigned int FLAG_CONDITION_MANUSA = 0x200;
        static const unsigned int FLAG_TARGET_JOUK = 0x400;
        static const unsigned int FLAG_TARGET_JOUK_FOR_TEST = 0x800;
        static const unsigned int FLAG_REBIRTH = 0x4000;
        static const unsigned int FLAG_IMMIDIATE_DEATH = 0x8000;
        static const unsigned int FLAG_MOSYAS_RELEASE = 0x20000;
        static const unsigned int FLAG_MEGAZARU_REBIRTH = 0x40000;
        static const unsigned int FLAG_MOSYAS_START = 0x400000;
        static const unsigned int FLAG_DEATH = 0x800000;
        static const unsigned int FLAG_ANIMATION_DAMAGE = 0x1000000;
        static const unsigned int FLAG_ANIMATION_IMMIDIATE_DEATH = 0x2000000;
        static const unsigned int FLAG_ANIMATION_DISAPPEAR = 0x4000000;
        static const unsigned int FLAG_ANIMATION_ESCAPE = 0x8000000;
        static const unsigned int FLAG_ANIMATION_REBIRTH = 0x10000000;
        static const unsigned int FLAG_MAHOKANTA_DEATH = 0x20000000;
        static const unsigned int FLAG_DAMAGE = 0x20000000;
        static const unsigned int FLAG_PARADHIN_IMMIDIATE_DEATH = 0x80000000;
        static const int STATUS_MAX = 500;              // strength, agility, protection, wisdom, cool
        static const int HP_MAX = 999;                  // hp and mp
        static const int PARAM_MAX = 9999;              // attack and defence
        static const unsigned int DEFENCE_ADD_MAX = 200;   // setDefenceAdd raises the defence to the base one + 200 at most

        int index_;                                     // 0x000
        CharacterType characterType_;                   // 0x004
        ActionDefence actionDefence_;                   // 0x008
        int effectValue_;                               // 0x03C
        int effectValueMax_;                            // 0x040
        int effectValueMin_;                            // 0x044
        int effectValueCount_;                          // 0x048
        int effectValueTotal_;                          // 0x04C
        int effectValue2_;                              // 0x050 the second value of setUseActionEffectValue
        int effectValue2Total_;                         // 0x054
        int specialTargetDamage_;                       // 0x058
        int specialTargetCount_;                        // 0x05C
        int addDamage_;                                 // 0x060 the mp of an added effect (UseActionMacro::setAddMacro)
        int drawCtrlId_;                                // 0x064
        int noDamage_;                                  // 0x068 hp and mp do not change
        int allEquipment_;                              // 0x06C an equipped item can be equipped again
        short unused_70;                          // 0x070
        short unused_72;                          // 0x072
        short defenceAdd2_;                             // 0x074 defence raised or lowered in battle
        short agilityChange_;                           // 0x076
        short attackChange_;                            // 0x078
        int maneManeActionIndex_;                       // 0x07C the action copied by Mane Mane
        int unused_80;                            // 0x080
        int path1CasterIndex_;                            // 0x084
        int asobiActionIndex_;                          // 0x088 the action chosen for a gadabout (BattleActor::setAsobiActionSelect)
        dss::BitFlag<unsigned int> battleFlag_;         // 0x08C
        dss::BitFlag<unsigned int> roundFlag_;          // 0x090
        dss::BitFlag<unsigned int> actorFlag_;          // 0x094
        dss::BitFlag<unsigned int> actionFlag_;         // 0x098
        dss::BitFlag<unsigned int> targetFlag_;         // 0x09C
        dss::BitFlag<unsigned int> commandTypeDebug_;   // 0x0A0 the debug command (AutoAction::setDebugAction)
        HaveStatus haveStatus_;                         // 0x0A4
        HaveItem haveItem_;                             // 0x0E4
        HaveAction haveAction_;                         // 0x120
        HaveEquipment haveEquipment_;                   // 0x198
        HaveJob haveJob_;                               // 0x1BC
        StatusChange statusChange_;                     // 0x200
        int mosyasCount_;                               // 0x4B8 the Mosyas copies in a row (getMosyasActionIndex)
        short joukCount_;                         // 0x4BC
        short damagedCount_;                         // 0x4BE

        static int debugMosyasAction_;                  // the action every Mosyas copies when set
        static int apathy_;                             // set: the players' base stats are 0, hp max 1, mp max 0
        static HaveItem changeHaveItem_;                // the bag getChangeAgility tries an item in

        static void initialize();
        HaveStatusInfo();
        ~HaveStatusInfo();
        void setup(int index, bool flag);
        void cleanup();
        void setupStatus(int index, bool flag);
        StatusChange& getStatusChange();
        HaveEquipment& getHaveEquipment();
        HaveAction& getHaveAction();
        HaveItem& getHaveItem();                        // inline
        HaveStatus& getHaveStatus();                    // inline
        void setupActionDefence();
        void setupActionDefence(int index, bool flag);
        int getCharaIndex();
        int getPlayerIndex() const;
        int getIconIndex();
        void levelup(int level);
        short getStrength(int effect);
        void addStrength(short value);
        short getStrengthOrg();
        short getAgility(int effect);
        short getAgilityOrg();
        short getAgilityChange();
        short getProtection(int effect);
        short getProtectionOrg();
        void addProtection(short value);
        void addWisdom(short value);
        short getWisdom(int effect);
        short getWisdomOrg();
        void addCool(short value);
        short getCool(int effect);
        short getCoolOrg();
        int getExp() const;
        void addExp(int exp);
        int getLevelupExp() const;
        int getGold() const;
        void setHp(short hp);
        short getHp() const;
        void addHp(short hp);
        void execDeath();
        void execDeathAfterAction();
        int getMosyasActionIndex(int flag, int count);
        void setHpMax(short hp);
        short getHpMax() const;
        void addHpMax(short hp);
        short getHpMaxOrg() const;
        void setHpMaxEffect();
        void setMp(short mp);
        short getMp() const;
        void addMp(int mp);
        void setMpMax(short mp);
        void addMpMax(short mp);
        short getMpMax() const;
        short getMpMaxOrg() const;
        void setMpMaxEffect();
        short getAttack(int effect);
        short getBaseAttack();
        short setAttackChange();
        short getBaseDefence();
        short getDefence(int effect);
        bool isZeroDefence();
        short setDefenceAdd(int actionIndex);
        short getDefenceAdd() const;                    // inline: defenceAdd2_
        short getDefenceAdd2();
        void clearDefenceAdd2();
        short setDefenceSub(int actionIndex);
        short getChangeStrength(int itemIndex) const;
        short getChangeAgility(int itemIndex);
        short getChangeWisdom(int itemIndex);
        short getChangeCool(int itemIndex) const;
        short getChangeAttack(int itemIndex) const;
        short getChangeDefence(int itemIndex) const;
        void clearJob();
        void changeJob(DQ6_PLAYER_JOB job, bool flag);
        void addJobAction(bool flag);
        void levelupJob(int level);
        void levelupJobExec(bool flag);
        void addJobExp(int exp, int flag);              // flag: BOOL (int) in DS
        short getJobChangeStrength(DQ6_PLAYER_JOB job);
        short getJobChangeAgility(DQ6_PLAYER_JOB job);
        short getJobChangeProtection(DQ6_PLAYER_JOB job);
        short getJobChangeWisdom(DQ6_PLAYER_JOB job);
        short getJobChangeCool(DQ6_PLAYER_JOB job);
        short getJobChangeAttack(DQ6_PLAYER_JOB job);
        short getJobChangeDefence(DQ6_PLAYER_JOB job);
        short getJobChangeHpMax(DQ6_PLAYER_JOB job);
        short getJobChangeMpMax(DQ6_PLAYER_JOB job);
        short getBaseStrength(DQ6_PLAYER_JOB job) const;
        short getBaseAgility(DQ6_PLAYER_JOB job) const;
        short getBaseProtection(DQ6_PLAYER_JOB job) const;
        short getBaseWisdom(DQ6_PLAYER_JOB job) const;
        short getBaseCool(DQ6_PLAYER_JOB job) const;
        short getBaseHpMax(DQ6_PLAYER_JOB job) const;
        short getBaseMpMax(DQ6_PLAYER_JOB job) const;
        short getJobStrength(DQ6_PLAYER_JOB job, short value) const;
        short getJobAgility(DQ6_PLAYER_JOB job, short value) const;
        short getJobProtection(DQ6_PLAYER_JOB job, short value) const;
        short getJobWisdom(DQ6_PLAYER_JOB job, short value) const;
        short getJobCool(DQ6_PLAYER_JOB job, short value) const;
        short getJobHpMax(DQ6_PLAYER_JOB job, short value) const;
        short getJobMpMax(DQ6_PLAYER_JOB job, short value) const;
        int getJobUseMp(int mp);
        bool isNearDeath() const;
        bool isPlayer() const;                          // inline: haveStatus_.isPlayer() (TextHook)
        bool isDeath() const;
        bool isDeathWithBoss() const;
        void setDeath();
        void rebirth();
        void setEquipment(int index);
        static void setEquipment(HaveItem& haveItem, HaveEquipment& haveEquipment, int index);
        void resetEquipment(int index);
        void resetEquipment(ItemType itemType);
        void clearAllItem();
        int setItemEquipment(int itemIndex);
        bool isEquipEnable(int itemIndex) const;
        void execThrow(int index);
        void recovery();
        void revival();
        int getCommandType() const;
        void setUseActionEffectValue(int value, int value2);
        void clearUseActionEffectValue();
        void setSpecialTargetDamage(int value);
        int getSpecialTargetDamage();
        void addSpecialTargetCount();
        void setFubahaFlag(bool flag);
        bool isFubahaFlag();
        void setFollowWindFlag(bool flag);
        bool isFollowWindFlag();
        void setMagicAttackFlag(bool flag);
        bool isMagicAttackFlag();
        void setDanceAttackFlag(bool flag);
        bool isDanceAttackFlag();
        void setDisappearFlag(bool flag);
        bool isDisappearFlag();
        void setEscapeFlag(bool flag);
        bool isEscapeFlag();
        void setAllKaishin(bool flag);
        bool isAllKaishin();
        void setCloseDoor(bool flag);
        bool isCloseDoor();
        void setDeathLessly(bool flag);
        void setMosyasExec(bool flag);
        bool isMosyasExec();
        void setMosyasTarget(bool flag);
        bool isMosyasTarget();
        void setMeganteRing(bool flag);
        bool isMeganteRing();
        void setMegazaruRing(bool flag);
        bool isMegazaruRing();
        void setVenomAction(bool flag);
        bool isVenomAction();
        void setCallFriend(bool flag);
        bool isCallFriend();
        void setMonsterLeave(bool flag);
        bool isMonsterLeave();
        bool isDeathLesslyDeath();
        void setRebirthReserved(bool flag);
        bool isRebirthReserved();
        void setSpiritSong(bool flag);
        void setAsobiSelect(bool flag);
        bool isAsobiSelect();
        void setShoved(bool flag);
        bool isShoved();
        void setStrawOneSelect(bool flag);
        bool isStrawOneSelect();
        void setStrawOneSelectTarget(bool flag);
        bool isStrawOneSelectTarget();
        void setCharacterChange(bool flag);
        bool isCharacterChange();
        void setStrawOneActor(bool flag);
        bool isStrawOneActor();
        void setStrawOneTarget(bool flag);
        bool isStrawOneTarget();
        void setStrawOneExec(bool flag);
        bool isStrawOneExec();
        void setManeMane(bool flag);
        bool isManeMane();
        bool isSleepTurn();
        void setStatusChangeRelease(bool flag);
        bool isStatusChangeRelease();
        void setActionMultiple(bool flag);
        bool isActionMultiple();
        void setActionMultipleAnimation(bool flag);
        bool isActionMultipleAnimation();
        void setDeathForRing(bool flag);
        bool isDeathForRing();
        void setRoundAfterRecoveryAction(bool flag);
        bool isRoundAfterRecoveryAction();
        void setActionDisable(bool flag);
        bool isActionDisable();
        void setTsukon1(bool flag);
        bool isTsukon1();
        void setTsukon2(bool flag);
        bool isTsukon2();
        void setMiss(bool flag);
        bool isMiss();
        void setMonsterChange(bool flag);
        bool isMonsterChange();
        void setKillMyself(bool flag);
        bool isKillMyself();
        void setImmediateDeathItem(bool flag);
        bool isImmediateDeathItem();
        bool isSelfImmolation();
        void setDisableTextureCache(bool flag);
        bool isCommandRandom();
        void setManemaneExec(bool flag);
        bool isManemaneExec();
        void setYamabikoHat(bool flag);
        bool isYamabikoHat();
        void setActionExec(bool flag);
        void setNoExecMessage(bool flag);
        bool isNoExecMessage();
        void setNoExecMessage2(bool flag);
        bool isNoExecMessage2();
        void setMegazaruDanceSuccess(bool flag);
        bool isMegazaruDanceSuccess();
        void setMegazaruDanceExecute(bool flag);
        bool isMegazaruDanceExecute();
        void setParryExecute(bool flag);
        bool isParryExecute();
        void setParrySuccess(bool flag);
        bool isParrySuccess();
        void setActionAnimationDisable(bool flag);
        bool isActionAnimationDisable();
        void setMagicDisable(bool flag);
        bool isMagicDisable();
        void setActorJouk(bool flag);
        bool isActorJouk();
        void setMahokantaCounter(bool flag);
        void setActionDestroy(bool flag);
        bool isActionDestroy();
        void setNotEnoughMp(bool flag);
        bool isNotEnoughMp();
        void setMultiAttack(bool flag);
        bool isMultiAttack();
        void setKaishin(bool flag);
        bool isKaishin();
        void setSoundKaishin(bool flag);
        bool isSoundKaishin();
        void setSoundTsukon(bool flag);
        bool isSoundTsukon();
        void setPrayRingBreak(bool flag);
        bool isPrayRingBreak();
        void setActionDefenceSuccess(bool flag);
        bool isActionDefenceSuccess();
        void setManusaFailed(bool flag);
        bool isManusaFailed();
        void setAstoronFailed(bool flag);
        bool isAstoronFailed();
        void setConditionAliveAction(bool flag);
        void setZaoraruFailed(bool flag);
        bool isZaoraruFailed();
        void setConditionAlive(bool flag);
        bool isConditionAlive();
        void setConditionDeath(bool flag);
        bool isConditionDeath();
        void setConditionSpazz(bool flag);
        bool isConditionSpazz();
        void setConditionSleep(bool flag);
        bool isConditionSleep();
        void setConditionMP0(bool flag);
        bool isConditionMP0();
        void setConditionManusa(bool flag);
        bool isConditionManusa();
        void setTargetJouk(bool flag);
        bool isTargetJouk();
        void setTargetJoukForTest(bool flag);
        void setRebirth(bool flag);
        bool isRebirth();
        void setImmidiateDeath(bool flag);
        bool isImmidiateDeath();
        void setMosyasRelease(bool flag);
        bool isMosyasRelease();
        void setMegazaruRebirth(bool flag);
        bool isMegazaruRebirth();
        void setMosyasStart(bool flag);
        bool isMosyasStart();
        void setAnimationDamage(bool flag);
        bool isAnimationDamage();
        void setAnimationImmidiateDeath(bool flag);
        bool isAnimationImmidiateDeath();
        void setAnimationDisappear(bool flag);
        bool isAnimationDisappear();
        bool isAnimationEscape();
        void setAnimationRebirth(bool flag);
        bool isAnimationRebirth();
        void setMahokantaDeath(bool flag);
        bool isMahokantaDeath();
        void setParadhinImmidiateDeath(bool flag);
        bool isParadhinImmidiateDeath();
        void setDamage(bool flag);
        void setDrawCtrlId(int ctrl);
        int getDrawCtrlId();                     // DQ VI inline: drawCtrlId_
        void releaseMosyas();
        void execStartOfBattle();
        void execEndOfBattle();
        void execStartOfRound();
        void execEndOfRound();
        void execStartOfActor();
        void execStartOfAction();
        void execStartOfTarget();
        void execEndOfTarget();
        bool isActionEnable();
        bool isActionEnableWithoutDragoram();
        bool isActionEnableForMacro();
        int getManeManeActionIndex();
    };
}
