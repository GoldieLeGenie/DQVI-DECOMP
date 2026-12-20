#include "main/status/ExtraAction.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/btl/Encount.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/util/PartUtility.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

// DQ VI: the monster group table (a function-local singleton) and the group it gives a monster

inline char dq6::level::ActionParam::getMuchi()
{
    return byte_4A & 0x1;
}

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::HaveEquipment& status::HaveStatusInfo::getHaveEquipment()
{
    return haveEquipment_;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline CharacterType status::CharacterStatus::getCharacterType()
{
    return characterType_;
}

// DQ VI: this definition order gives the .bss layout of the ROM
int status::noUsuallyAttackDamage;
int status::lastUsuallyAttackEffectValue;
int status::callMonsterIndex;
int status::callMonsterCount;
int status::execCallFriend_;
int status::callMonsterFlag;
status::CharacterStatus* status::callMonsterStatus[12];

THUMB bool status::isNormalAttack(int actionIndex)
{
    if (actionIndex == 0x46) {
        return true;
    }
    if (actionIndex == 0x211) {
        return true;
    }
    return false;
}

THUMB bool status::isDoubleAction(status::CharacterStatus* actor, int actionIndex)
{
    if (actor == 0) {
        return false;
    }
    if (UseAction::isMultiF(actionIndex)) {
        if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x10)) {
            return true;
        }
        if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x3C)) {
            return true;
        }
        if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x44)) {
            return true;
        }
    }
    return false;
}

THUMB bool status::isMultiTargetEquipment(status::CharacterStatus* actor, int actionIndex)
{
    if (isGroupTargetEquipment(actor, actionIndex)) {
        return true;
    }
    if (isAllTargetEquipment(actor, actionIndex)) {
        return true;
    }
    return false;
}

THUMB int status::isGroupTargetEquipment(status::CharacterStatus* actor, int actionIndex)
{
    if (!dq6::level::ActionParam::getRecord(actionIndex)->getMuchi()) {
        return false;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x18)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x19)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x1A)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x1B)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x1C)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x1D)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x1F)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x49)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x4A)) {
        return true;
    }
    return false;
}

THUMB int status::isAllTargetEquipment(status::CharacterStatus* actor, int actionIndex)
{
    if (!dq6::level::ActionParam::getRecord(actionIndex)->getMuchi()) {
        return false;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x20)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x21)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x22)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x23)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x2B)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x4B)) {
        return true;
    }
    if (actor->getHaveStatusInfo().getHaveEquipment().isEquipment(0x4C)) {
        return true;
    }
    return false;
}

THUMB int status::getUsuallyAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    if (noUsuallyAttackDamage) {
        return 0;
    }
    int AT = actor->getHaveStatusInfo().getAttack(0);
    int DF = target->getHaveStatusInfo().getDefence(0);
    int DM = (AT - DF / 2) / 2;
    int X = 0;

    if (DM <= 0) {
        X = DssRand::rand(2);
    } else {
        if (target->getCharacterType() == PLAYER) {
            if (DM <= AT / 12) {
                X = DssRand::rand(AT / 12);
            } else if (DM < 8) {
                X = DM - 1 + DssRand::rand(3);
            } else {
                X = ((DM * 700) / 8 + (DssRand::rand(256) * ((DM * 100) / 4 + 100)) / 256) / 100;
            }
        }
        if (target->getCharacterType() == MONSTER) {
            if (DM < 8) {
                X = DM - 1 + DssRand::rand(3);
            } else {
                X = ((DM * 700) / 8 + (DssRand::rand(256) * ((DM * 100) / 4 + 100)) / 256) / 100;
            }
        }
    }

    lastUsuallyAttackEffectValue = X;
    if (actor->getHaveStatusInfo().isKaishin()) {
        X = getKaishinAttackEffectValue(actor, target);
    }
    return X;
}

THUMB int status::getLastUsuallyAttackEffectValue()
{
    return lastUsuallyAttackEffectValue;
}

THUMB int status::getUsuallyAttackEffectValueForAI(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int AT = actor->getHaveStatusInfo().getAttack(0);
    int DF = target->getHaveStatusInfo().getDefence(0);
    int DM = (AT - DF / 2) / 2;
    int X = 0;

    if (DM > 0) {
        if (target->getCharacterType() == PLAYER) {
            if (DM <= AT / 12) {
                X = DssRand::rand(AT / 12);
            } else if (DM < 8) {
                X = DM - 1;
            } else {
                X = (DM * 700) / 8 / 100;
            }
        }
        if (target->getCharacterType() == MONSTER) {
            if (DM < 8) {
                X = DM - 1 + DssRand::rand(3);
            } else {
                X = (DM * 700) / 8 / 100;
            }
        }
    }

    if (actor->getHaveStatusInfo().isKaishin()) {
        X = getKaishinAttackEffectValue(actor, target);
    }
    return X;
}

THUMB int status::getKaishinAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target)
{
    int AT = actor->getHaveStatusInfo().getAttack(0);
    target->getHaveStatusInfo().getDefence(0);
    return AT * (DssRand::rand(11) + 64) / 64;
}

THUMB int status::getMultiTargetEffectValue(int level, int value)
{
    switch (level) {
        case 0:
            break;
        case 1:
            if (value == 1) {
                value = 1;
            } else {
                value = value * 80 / 100;
            }
            break;
        case 2:
            if (value == 1) {
                value = 1;
            } else {
                value = value * 70 / 100;
            }
            break;
        case 3:
            if (value == 1) {
                value = 1;
            } else {
                value = value * 50 / 100;
            }
            break;
        case 4:
            value = value * 30 / 100;
            if (value == 0) {
                value = DssRand::rand(2);
            }
            break;
        default:
            value = value * 20 / 100;
            if (value == 0) {
                value = DssRand::rand(2);
            }
            break;
    }
    return value;
}

THUMB bool status::isPriorityAction(int actionIndex)
{
    if (actionIndex == 0x2B) {
        return true;
    }
    if (actionIndex == 0x47) {
        return true;
    }
    if (actionIndex == 0x48) {
        return true;
    }
    if (actionIndex == 0x4C) {
        return true;
    }
    if (actionIndex == 0x53) {
        return true;
    }
    if (actionIndex == 0x4E) {
        return true;
    }
    if (actionIndex == 0x4D) {
        return true;
    }
    if (actionIndex == 0x82) {
        return true;
    }
    if (actionIndex == 0x52) {
        return true;
    }
    if (actionIndex == 0x10C) {
        return true;
    }
    if (actionIndex == 0x89) {
        return true;
    }
    return false;
}

THUMB bool status::isRoundAfterAction(int actionIndex)
{
    if (actionIndex == 0x20F) {
        return true;
    }
    if (actionIndex == 0x213) {
        return true;
    }
    return false;
}

THUMB int status::getActionRandomVariation(int value, int under, int over)
{
    return (100 - under + DssRand::rand(under + over + 1)) * value / 100;
}

THUMB bool status::isExecRula()
{
    if (!g_StageAttribute.isRula()) {
        return false;
    }
    if (g_StageAttribute.isRulaDisable()) {
        return false;
    }
    return true;
}

THUMB bool status::isExecRiremito()
{
    if (!g_StageAttribute.isRiremito()) {
        return false;
    }
    if (g_StageAttribute.isRiremitoDisable()) {
        return false;
    }
    if (utl::PartUtility::isTownPart()) {
        return true;
    }
    return false;
}

THUMB bool status::isExecImpas()
{
    if (utl::PartUtility::isTownPart() == true) {
        int uid = twn::TownPlayerManager::getSingleton().getInpasMapObj();
        int coffer = twn::TownFurnitureManager::getSingleton()->checkCoffer(uid);
        if (uid == 0 || coffer == 0) {
            return false;
        }
        int furniture = twn::TownFurnitureManager::getSingleton()->getCofferType(uid);
        if (furniture == 0x37 || furniture == 0x2A) {
            return true;
        }
    }
    return false;
}

THUMB int status::isExecFloomi()
{
    return utl::PartUtility::isTownPart();
}

THUMB bool status::isExecToherosu()
{
    return g_StageAttribute.isEncount();
}

THUMB bool status::isExecOhgoe()
{
    return g_StageAttribute.isOogoe();
}

THUMB bool status::isExecKuchibue()
{
    bool result = false;
    if (g_StageAttribute.isEncount() && btl::Encount::getSingleton()->enable_) {
        if (utl::PartUtility::isTownPart() == true) {
            if (twn::TownPlayerManager::getSingleton().isSaveAndBattleOK() == true) {
                result = true;
            }
        } else {
            btl::Encount::getSingleton()->forceEncount();
            result = true;
        }
    }
    return result;
}

THUMB bool status::isExecShinobiashi()
{
    return g_StageAttribute.isEncount();
}

THUMB bool status::isExecRemilama()
{
    if (utl::PartUtility::isTownPart()) {
        return true;
    }
    return false;
}

THUMB bool status::isExecMarmaidHarp()
{
    if (utl::PartUtility::isFieldPart()) {
        return fld::FieldPlayerManager::getSingleton().isGoToFieldSea();
    }
    return false;
}

THUMB void status::initCallMonster()
{
    callMonsterIndex = 0;
    callMonsterCount = 0;
    for (int i = 0; i < 12; i++) {
        callMonsterStatus[i] = 0;
    }
}

THUMB void status::setCallMonsterCount(int count)
{
    callMonsterCount = count;
}

THUMB int status::getCallMonsterCount()
{
    return callMonsterCount;
}

THUMB status::CharacterStatus* status::getCallMonsterStatus(int index)
{
    return callMonsterStatus[index];
}

THUMB void status::setCallMonsterStatus(int index, status::CharacterStatus* monster)
{
    callMonsterStatus[index] = monster;
}

// not inlined by callDifferentMonster (the status code is optimized for size, which inlines it otherwise)
THUMB __declspec(noinline) void status::addCallMonster(status::CharacterStatus* monster)
{
    callMonsterStatus[callMonsterCount] = monster;
    callMonsterCount++;
    monster->getHaveStatusInfo().setCallFriend(true);
    int hpMax = monster->getHaveStatusInfo().getHpMax();
    short rate = DssRand::rand(25) + 76;
    short hp = hpMax * rate / 100;
    if (hp == 0) {
        hp = 1;
    }
    monster->getHaveStatusInfo().setHp(hp);
}

THUMB void status::setCallMonster(bool flag)
{
    callMonsterFlag = flag;
}

THUMB bool status::callDifferentMonster(int monsterGroup, int monsterIndex)
{
    callMonsterIndex = monsterIndex;
    if (btl::BattleMonsterDraw2::getSingleton().isCallFriend(monsterIndex)
        && btl::BattleMonsterDraw2::getSingleton().getMonsterCount() < 12 && g_Monster.getCount() < 12) {
        if (monsterGroup != -1) {
            if (g_Monster.getMonsterCountInGroup(monsterGroup) == 8) {
                return false;
            }
            if (g_Monster.getMonsterCountInGroup(monsterGroup) == 8) {
                return false;
            }
            int ctrl = g_Monster.add(monsterGroup, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
        monsterGroup = g_Monster.getMonsterGroupForMonsterIndex(monsterIndex);
        if (monsterGroup == -1) {
            int tableGroup = DeadMonsterCollection::getSingleton()->searchCoffinGroup(monsterIndex);
            if (g_Monster.getMonsterCountInGroupAlive(tableGroup) == 0) {
                monsterGroup = tableGroup;
            }
        }
        if (monsterGroup != -1) {
            if (g_Monster.getMonsterCountInGroup(monsterGroup) == 8) {
                return false;
            }
            int ctrl = g_Monster.add(monsterGroup, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
        if (g_Monster.getMonsterCountInGroupAlive(0) == 0) {
            int ctrl = g_Monster.add(0, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
        if (g_Monster.getMonsterCountInGroupAlive(1) == 0) {
            int ctrl = g_Monster.add(1, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
        if (g_Monster.getMonsterCountInGroupAlive(2) == 0) {
            int ctrl = g_Monster.add(2, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
        if (g_Monster.getMonsterCountInGroupAlive(3) == 0) {
            int ctrl = g_Monster.add(3, monsterIndex, false);
            if (ctrl == -1) {
                return false;
            }
            addCallMonster(&g_Monster.getMonsterStatus(ctrl));
            setCallMonster(true);
            return true;
        }
    }
    return false;
}

THUMB void status::setExecCallFriend(int value)
{
    execCallFriend_ = value;
}

THUMB int status::isExecCallFriend()
{
    return execCallFriend_;
}
