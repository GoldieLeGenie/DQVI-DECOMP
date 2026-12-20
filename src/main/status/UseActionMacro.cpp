#include "main/status/UseActionMacro.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalSystem.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/text/TextAPI.hpp"
#include "main/util/PartUtility.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov001/town/TownFurniture.hpp"


// DQ VI: field (overlay 4) distance to a place, in steps

inline unsigned char dq6::level::ActionParam::getType()
{
    return type;
}

inline int dq6::level::ActionParam::getRange()
{
    return byte_4F & 0x7;
}

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline status::StatusChange& status::HaveStatusInfo::getStatusChange()
{
    return statusChange_;
}

// not original as a function: its table has to come before the one of the macro type 10 in .rodata
static inline void setMacroRandomMessage()
{
    int message[3] = { 0xf5726, 0xf5727, 0xf5728 };
    TextAPI::setMACRO0(0x107, 0x10000000, message[DssRand::rand(3)]);
}

status::MonsterStatus* status::localizeMonster;

THUMB void status::UseActionMacro::setBeforeMacro(CharacterStatus* actor, int actionIndex)
{
    TextAPI::setMACRO0(0x11, 0x70000000, UseAction::getWordDBIndex(actionIndex));
    int type = dq6::level::ActionParam::getRecord(actionIndex)->getType();
    if (type == dq6::level::ActionParam::KIND_BATTLE_ITEM || type == dq6::level::ActionParam::KIND_NORMAL_ITEM) {
        TextAPI::setMACRO0(0xa, 0x40000000, dq6::level::g_LevelDataUtility.getItemIndexFromAction(actionIndex));
    }
    if (actor->getSelectCommand() == 3) {
        TextAPI::setMACRO0(0xa, 0x40000000, actor->selectItemIndex_);
    }
    if (actor->getSelectCommand() == 4) {
        TextAPI::setMACRO0(0xa, 0x40000000, actor->selectItemIndex_);
    }
    if (actionIndex == 0xcb) {
        TextAPI::setMACRO1(0xd, 0x60000000, actor->characterIndex_);
    }
    if (actionIndex == 0x190 || actionIndex == 0x1b5) {
        MonsterStatus* list[MonsterParty::MONSTER_MAX] = {};
        for (int i = 0; i < MonsterParty::MONSTER_MAX; i++) {
            list[i] = NULL;
        }
        int count = 0;
        int battleCount = g_Monster.getCount();
        for (int i = 0; i < battleCount; i++) {
            if (actionIndex == 0x1b5) {
                if (g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
                    continue;
                }
                if (g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                    continue;
                }
                if (g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                    continue;
                }
            }
            if (g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
                continue;
            }
            list[count] = &g_Monster.getMonsterStatus(i);
            count++;
        }
        localizeMonster = list[DssRand::rand(count)];
        int monsterIndex = localizeMonster->characterIndex_;
        if (g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex, localizeMonster->sortIndex_);
        }
        if (localizeMonster->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::setMACRO2(0x12, 0x50000000, localizeMonster->mosyasIndex_, 1, -1);
        }
    }
}

THUMB void status::UseActionMacro::setExecMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex)
{
    TextAPI::setMACRO0(0x11, 0x70000000, UseAction::getWordDBIndex(actionIndex));
    int type = dq6::level::ActionParam::getRecord(actionIndex)->getType();
    if (type == dq6::level::ActionParam::KIND_BATTLE_ITEM || type == dq6::level::ActionParam::KIND_NORMAL_ITEM) {
        TextAPI::setMACRO0(0xa, 0x40000000, dq6::level::g_LevelDataUtility.getItemIndexFromAction(actionIndex));
    }
    if (actor->getSelectCommand() == 3) {
        TextAPI::setMACRO0(0xa, 0x40000000, actor->selectItemIndex_);
    }
    if (actor->getSelectCommand() == 4) {
        TextAPI::setMACRO0(0xa, 0x40000000, actor->selectItemIndex_);
    }
    setMacroExecMessage(actionIndex, actor, target);
    if (actionIndex == 0x1f0) {
        TextAPI::setMACRO0(0xa, 0x40000000, 0xc0);
        UseActionFlag::workParam_[0] = 0xc0;
    }
    if (actionIndex == 0x1f1) {
        TextAPI::setMACRO0(0xa, 0x40000000, 0xc1);
        UseActionFlag::workParam_[0] = 0xc1;
    }
    if (actionIndex == 0x1f3) {
        TextAPI::setMACRO0(0xa, 0x40000000, UseActionFlag::workParam_[0]);
    }
    if (actionIndex == 0xcb) {
        TextAPI::setMACRO1(0xd, 0x60000000, actor->characterIndex_);
    }
    if (actionIndex == 0x190 || actionIndex == 0x1b5) {
        int monsterIndex = localizeMonster->characterIndex_;
        if (g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex, localizeMonster->sortIndex_);
        }
        if (localizeMonster->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::setMACRO2(0x12, 0x50000000, localizeMonster->mosyasIndex_, 1, -1);
        }
    }
    if (actor->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)
        && actor->haveStatusInfo_.getStatusChange().getActionIndex(dq6::level::ActionParam::ACTIONTYPE_PATH_1) == 0x1b6) {
        TextAPI::setMACRO0(0x106, 0x50000000, actor->haveStatusInfo_.path1CasterIndex_);
    }
}

THUMB void status::UseActionMacro::setResultMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex)
{
    TextAPI::setMACRO0(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    setMacroResultMessage(actionIndex, actor, target);
    if (actionIndex == 0x51) {
        TextAPI::setMACRO0(0, 0x70000000, actionIndex);
    }
    setMacroTarget2(UseActionFlag::unk_2C_);
    if (actor->haveStatusInfo_.isStrawOneExec()) {
        setMacroTarget3(actor->strawTarget3_);
        setMacroTarget4(actor->strawTarget4_);
    }
    if (actor && actor->haveStatusInfo_.isParryExecute()) {
        setMacroTarget2(UseActionFlag::unk_2C_);
    }
}

THUMB void status::UseActionMacro::setSpecialMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex)
{
    TextAPI::setMACRO0(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    setMacroSpecialMessage(actionIndex, actor, target);
    if (actionIndex == 0xcb) {
        TextAPI::setMACRO2(0xd, 0x60000000, UseActionFlag::workParam_[0]);
    }
    if (actionIndex == 0x193) {
        int list[8] = {};
        for (int i = 0; i < 8; i++) {
            list[i] = 0;
        }
        int count = 0;
        g_Party.setBattleMode();
        int partyCount = g_Party.getCount();
        for (int i = 0; i < partyCount; i++) {
            if (g_Party.isInsideCarriage(i)) {
                continue;
            }
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
                continue;
            }
            list[count] = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
            count++;
        }
        TextAPI::setMACRO2(0x12, 0x50000000, list[DssRand::rand(count)]);
    }
    if (actionIndex == 0x19f) {
        TextAPI::setMACRO0(0xd, 0x60000000, UseActionFlag::workParam_[0]);
    }
    if (actionIndex == 0x1a1 && actor->characterType_ == 0) {
        TextAPI::setMACRO0(0xd, 0x60000000, UseActionFlag::workParam_[0]);
    }
    if (target->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)
        && target->haveStatusInfo_.getStatusChange().getActionIndex(dq6::level::ActionParam::ACTIONTYPE_PATH_1) == 0x1b6) {
        TextAPI::setMACRO0(0x106, 0x50000000, target->haveStatusInfo_.path1CasterIndex_);
    }
}

THUMB void status::UseActionMacro::setAddMacro(CharacterStatus* actor, CharacterStatus* target, int actionIndex)
{
    if (target && target->haveStatusInfo_.addDamage_) {
        TextAPI::setMACRO0(0x51, 0xf0000000, target->haveStatusInfo_.addDamage_);
    }
}

THUMB void status::UseActionMacro::setStatusChangeMacro(int actionIndex, CharacterStatus* actor)
{
    TextAPI::setMACRO0(0x19, 0x70000000, UseActionFlag::workParam_[0]);
    if (UseActionFlag::workParam_[0] == 0x118) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x1a);
    }
}

THUMB void status::UseActionMacro::setMacroExecMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target)
{
    int value = 0;
    if (target) {
        value = target->haveStatusInfo_.effectValue_;
    }
    switch (dq6::level::ActionParam::getRecord(actionIndex)->macroType) {
        case 1:
            TextAPI::setMACRO0(0, 0x70000000, actionIndex);
            break;
        case 3:
            TextAPI::setMACRO0(4, 0x70000000, actionIndex);
            break;
        case 7:
            if (dq6::level::ActionParam::getRecord(actionIndex)->getRange() == 2) {
                TextAPI::setMACRO0(0xd, 0x60000000, target->characterIndex_);
            } else {
                TextAPI::setMACRO0(0xd, 0x60000000, g_Monster.getMonsterCallIndex());
            }
            break;
        case 10: {
            int message[16] = {
                0xf5729, 0xf572a, 0xf572b, 0xf572c, 0xf572d, 0xf572e, 0xf572f, 0xf5730,
                0xf5731, 0xf5732, 0xf5733, 0xf5734, 0xf5735, 0xf5736, 0xf5737, 0xf5738,
            };
            TextAPI::setMACRO0(0x108, 0x10000000, message[DssRand::rand(16)]);
            break;
        }
        case 12:
            TextAPI::setMACRO0(0x80, 0x50000000, actor->haveStatusInfo_.getPlayerIndex());
            break;
        case 15: {
            int message = 0;
            switch (UseActionFlag::workParam_[0]) {
                case 0:
                    message = 0xf5384;
                    break;
                case 1:
                    message = 0xf5385;
                    break;
                case 2:
                    message = 0xf5388;
                    break;
                case 3:
                    message = 0xf5386;
                    break;
                case 4:
                    message = 0xf5387;
                    break;
                case 5:
                    message = 0xf5389;
                    break;
            }
            TextAPI::setMACRO0(0x83, 0x10000000, message);
            break;
        }
        case 16:
            TextAPI::setMACRO0(0x4d, 0xf0000000, value);
            break;
        case 17:
            TextAPI::setMACRO0(0x51, 0xf0000000, value);
            break;
        case 18:
            TextAPI::setMACRO0(0x52, 0xf0000000, value);
            break;
        case 19:
            setMacroRandomMessage();
            break;
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 13:
        case 14:
        case 20:
            break;
    }
}

THUMB void status::UseActionMacro::setMacroResultMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target)
{
    int value = 0;
    if (target) {
        value = target->haveStatusInfo_.effectValue_;
    }
    TextAPI::setMACRO0(0x104, 0x70000000, actionIndex);
    switch (dq6::level::ActionParam::getRecord(actionIndex)->macroType) {
        case 7:
            TextAPI::setMACRO0(0xd, 0x60000000, g_Monster.getMonsterCallIndex());
            break;
        case 16:
            TextAPI::setMACRO0(0x4d, 0xf0000000, value);
            break;
        case 17:
            TextAPI::setMACRO0(0x51, 0xf0000000, value);
            break;
        case 18:
            TextAPI::setMACRO0(0x52, 0xf0000000, value);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 19:
        case 20:
            break;
    }
}

THUMB void status::UseActionMacro::setMacroSpecialMessage(int actionIndex, CharacterStatus* actor, CharacterStatus* target)
{
    int value = 0;
    if (target) {
        value = target->haveStatusInfo_.effectValue_;
    }
    TextAPI::setMACRO2(0x2b, 0xf0000000, target->haveStatusInfo_.effectValue_);
    switch (dq6::level::ActionParam::getRecord(actionIndex)->specialMacroType) {
        case 1:
            TextAPI::setMACRO0(0, 0x70000000, actionIndex);
            break;
        case 2:
            TextAPI::setMACRO0(2, 0x50000000, static_cast<MonsterStatus*>(target)->mosyasIndex_);
            break;
        case 3:
            TextAPI::setMACRO0(4, 0x70000000, actionIndex);
            break;
        case 4:
            if (gGlobalSystem.isCurrentPart(7) == 1) {
                int x = 0;
                int y = 0;
                fld::FieldSymbolManager::getSingleton().searchSymbol(x, y);
                if (x <= 0) {
                    TextAPI::setMACRO0(0x59, 0xf0000000, x < 0 ? -x : x);
                } else {
                    TextAPI::setMACRO0(0x5a, 0xf0000000, x < 0 ? -x : x);
                }
                if (y >= 0) {
                    TextAPI::setMACRO0(0x5b, 0xf0000000, y < 0 ? -y : y);
                } else {
                    TextAPI::setMACRO0(0x5c, 0xf0000000, y < 0 ? -y : y);
                }
            }
            break;
        case 5:
            TextAPI::setMACRO0(0x82, 0xc0000000, g_Global.nextMapNameId);
            break;
        case 6:
            TextAPI::setMACRO0(0xa, 0x40000000, g_StageTemporary.anahoriItem_);
            TextAPI::setMACRO0(0x32, 0xf0000000, g_StageTemporary.anahoriGold_);
            break;
        case 7:
            TextAPI::setMACRO0(0xd, 0x60000000, g_Monster.getMonsterCallIndex());
            break;
        case 11:
            if (utl::PartUtility::isTownPart()) {
                TextAPI::setMACRO0(0x3d, 0xf0000000, twn::TownFurnitureManager::getSingleton()->searchItem());
            }
            break;
        case 13:
            TextAPI::setMACRO0(0x118, 0x90000000, (unsigned int)(g_MenuStatusWork.contestAndOogoeShop_[1] + 0x59) + 0x12c);
            break;
        case 14:
            TextAPI::setMACRO0(0x105, 0x50000000, UseActionFlag::workParam_[0]);
            break;
        case 16:
            TextAPI::setMACRO0(0x4d, 0xf0000000, value);
            break;
        case 17:
            TextAPI::setMACRO0(0x51, 0xf0000000, value);
            break;
        case 18:
            TextAPI::setMACRO0(0x17, 0x10000000, UseActionFlag::workParam_[0]);
            TextAPI::setMACRO0(0x52, 0xf0000000, value);
            break;
        case 0:
        case 8:
        case 9:
        case 10:
        case 12:
        case 15:
        case 19:
        case 20:
            break;
    }
}

THUMB void status::UseActionMacro::setMacroTarget2(CharacterStatus* target)
{
    if (target == NULL) {
        return;
    }
    if (target->characterType_ == 0) {
        TextAPI::setMACRO2(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    }
    if (target->characterType_ == 1) {
        int monsterIndex = target->characterIndex_;
        if (g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO2(0x12, 0x60000000, monsterIndex, static_cast<MonsterStatus*>(target)->sortIndex_);
        }
        if (target->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::setMACRO2(0x12, 0x50000000, static_cast<MonsterStatus*>(target)->mosyasIndex_, 1, -1);
        }
    }
}

THUMB void status::UseActionMacro::setMacroTarget3(CharacterStatus* target)
{
    if (target == NULL) {
        return;
    }
    if (target->characterType_ == 0) {
        TextAPI::setMACRO3(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    }
    if (target->characterType_ == 1) {
        int monsterIndex = target->characterIndex_;
        if (g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO3(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO3(0x12, 0x60000000, monsterIndex, static_cast<MonsterStatus*>(target)->sortIndex_);
        }
        if (target->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::setMACRO3(0x12, 0x50000000, static_cast<MonsterStatus*>(target)->mosyasIndex_, 1, -1);
        }
    }
}

THUMB void status::UseActionMacro::setMacroTarget4(CharacterStatus* target)
{
    if (target == NULL) {
        return;
    }
    if (target->characterType_ == 0) {
        TextAPI::setMACRO4(0x12, 0x50000000, target->haveStatusInfo_.getPlayerIndex());
    }
    if (target->characterType_ == 1) {
        int monsterIndex = target->characterIndex_;
        if (g_Monster.isSingled(monsterIndex)) {
            TextAPI::setMACRO4(0x12, 0x60000000, monsterIndex);
        } else {
            TextAPI::setMACRO4(0x12, 0x60000000, monsterIndex, static_cast<MonsterStatus*>(target)->sortIndex_);
        }
        if (target->haveStatusInfo_.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::setMACRO4(0x12, 0x50000000, static_cast<MonsterStatus*>(target)->mosyasIndex_, 1, -1);
        }
    }
}
