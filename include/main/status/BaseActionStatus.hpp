#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/leveldata/ActionParam.hpp"

namespace status
{
    struct CharacterStatus;

    // DQ VI (iOS status::BaseActionStatus): the effect of each action type on a target
    struct BaseActionStatus {
        enum MonsterDrop {
            MonsterDropNone = 0,
        };

        // .bss (0x020d5f24): playerEffectValue_ 0x00, effectValue_ 0x04, actionIndex_ 0x08, meganteDamage_ 0x0C,
        // the message flags 0x10-0x40, work_ 0x44, flag_ 0x48, effectValueBasic_ 0x4C, monsterEffectValue_ 0x50
        static int playerEffectValue_;
        static int effectValue_;
        static int actionIndex_;
        static int meganteDamage_;
        static int poisonMessFlag_;
        static int dragoramMessFlag_;
        static int parameterDisable_;
        static int path1MessFlag_;
        static int mahotoneMessFlag_;
        static int manusaMessFlag_;
        static int baikirutoMessFlag_;
        static int spazzMessFlag_;
        static int sleepMessFlag_;
        static int confusionMessFlag_;
        static int mahokantaMessFlag_;
        static int execCallKingSlime_;
        static int eventBattle_;
        static int work_;
        static dss::BitFlag<unsigned int> flag_;
        static int effectValueBasic_;
        static int monsterEffectValue_;

        static void clear();
        static void setEffectValue(int effectValue, int playerEffectValue, int monsterEffectValue, int effectValueBasic);
        static int getEffectValue(CharacterStatus* target);
        static bool actionTypeDamage(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypeRecovery(CharacterStatus* target);
        static bool actionTypeInstantDeath(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypeRebirth(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypeAddMP(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypeSubMP(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypeStatusClear(CharacterStatus* target);
        static void statusChangeReleaseAll(CharacterStatus* target, bool flag);
        static int actionTypeCallFriend(CharacterStatus* target);
        static bool actionTypePartyReorder(CharacterStatus* target);
        static void actionTypeChangeTactics();
        static bool actionTypeDisappear(CharacterStatus* target);
        static bool actionTypeAddStrength(CharacterStatus* target);
        static bool actionTypeAddAgility(CharacterStatus* target);
        static bool actionTypeAddProtection(CharacterStatus* target);
        static bool actionTypeAddWisdom(CharacterStatus* target);
        static bool actionTypeAddCool(CharacterStatus* target);
        static bool actionTypeAddMaxHp(CharacterStatus* target);
        static bool actionTypeAddMaxMp(CharacterStatus* target);
        static void actionTypeAstoron(CharacterStatus* target);
        static void actionTypeAstoronMonster(CharacterStatus* target);
        static bool actionTypeSpazz(CharacterStatus* target);
        static bool actionTypeSleep(CharacterStatus* target);
        static bool actionTypeNormalSleep(CharacterStatus* target);
        static void actionTypeManusa(CharacterStatus* target);
        static void actionTypeMabushiihikari(CharacterStatus* target);
        static bool actionTypeBaikiruto(CharacterStatus* target);
        static bool actionTypeDefenceAdd(CharacterStatus* target);
        static bool actionTypeDefenceSub(CharacterStatus* target);
        static void actionTypeActionDefenceChange(CharacterStatus* target);
        static void actionTypeFubaha(CharacterStatus* target);
        static void actionTypeMahokanta(CharacterStatus* target);
        static void actionTypeMahotan(CharacterStatus* target);
        static void actionTypeOikaze(CharacterStatus* target);
        static bool actionTypeMosyas(CharacterStatus* actor, CharacterStatus* target);
        static void actionTypePowerSave(CharacterStatus* target);
        static bool actionTypeMahoton(CharacterStatus* target);
        static void actionTypeDragoram(CharacterStatus* target);
        static void actionTypeConfusion(CharacterStatus* target);
        static bool actionTypePath1(CharacterStatus* actor, CharacterStatus* target);
        static bool actionTypePoison(CharacterStatus* target);
        static bool actionTypeVenom(CharacterStatus* target);
        static void actionTypeCloseDoor(CharacterStatus* target);
        static void actionTypeMahokite(CharacterStatus* target);
        static void actionTypeDefence(CharacterStatus* actor, CharacterStatus* target);
        static void actionTypeFizzleZone(CharacterStatus* target);
        static bool actionTypeToherosu(CharacterStatus* target);
        static bool actionTypeSinobiasi(CharacterStatus* target);
        static bool actionTypeMsgOnly(CharacterStatus* target);
        static bool actionTypeMsgSuccess();
        static bool actionTypeMsgFailed();
        static bool actionTypeOdorifuji(CharacterStatus* target);
        static void actionTypeParameterChange(CharacterStatus* target);
        static bool actionTypeMikawashiKyaku(CharacterStatus* target);
        static void actionTypeSpiritSong(CharacterStatus* target);
        static void actionTypeShove(CharacterStatus* target);
        static void statusChangeReleaseOne(CharacterStatus* target, dq6::level::ActionParam::ACTIONTYPE type, bool flag);
        static int actionTypeNone(CharacterStatus* actor, CharacterStatus* target);
        static int actionTypeNoneUsually(int actionIndex);
        static void characterClearOut(CharacterStatus* target, MonsterDrop drop);

        // the message flags read by ActionExecMessage
        static bool isPath1Message() { return path1MessFlag_; }
        static bool isMahotoneMessage() { return mahotoneMessFlag_; }
        static bool isManusaMessage() { return manusaMessFlag_; }
        static bool isBaikirutoMessage() { return baikirutoMessFlag_; }
        static bool isSpazzMessage() { return spazzMessFlag_; }
        static bool isSleepMessage() { return sleepMessFlag_; }
        static bool isConfusionMessage() { return confusionMessFlag_; }
        static bool isExecCallKingSlime() { return execCallKingSlime_; }
        static bool isEventBattle() { return eventBattle_; }
    };
} // namespace status
