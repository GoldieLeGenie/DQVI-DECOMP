#include "main/script/ScriptPlayerCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCharacterManager.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

bool cmd_set_Van_and_Basha(void* param);                            // ov001 ScriptPlayerCommandTown

struct PARAM_PARTY_DISPLAY_DQ6 {
    unsigned int type;                  // 0: show/hide, 1: show only the hero, 2: carriage (town)
    unsigned int flag;
};

struct PARAM_SET_PARTY_DIRECTION_DQ6 {
    unsigned int flag;                  // 0: release the direction
    unsigned int playerNO;
    unsigned int direction;
};

struct PARAM_IS_NEW_CHAMP_PC {
    unsigned int rank;
};

struct PARAM_SET_GET_ON {
    unsigned int flag;
};

struct PARAM_CHANGE_TRANSLUCENCE_PC {
    unsigned int index;
    unsigned int alpha;
};

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus()
{
    return haveStatus_;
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

inline status::HaveAction& status::HaveStatusInfo::getHaveAction()
{
    return haveAction_;
}

inline status::HaveItem& status::HaveStatusInfo::getHaveItem()
{
    return haveItem_;
}

inline char* status::PlayerData::getNameString()
{
    return name_;
}

inline status::HaveItem& status::PlayerData::getHaveItem()
{
    return haveItem_;
}

inline status::PlayerData& status::PlayerDataAll::getPlayerData(int index)
{
    return playerData_[index];
}

inline void status::BasePartyStatus::setCarriage(int flag)
{
    carriage_ = flag;
}

inline int status::BasePartyStatus::isCarriage()
{
    return carriage_;
}

inline void cmn::PartyMoveAction::setMemberState(int no, short state)
{
    partyData_[no].state |= state;
}

inline void cmn::PartyMoveAction::setMemberDir(int index, short dir)
{
    partyData_[index].direction = dir;
}

// the hp of a player outside the party (1 at most while the apathy is set)
inline short getPlayerDataHp(status::PlayerData& data)
{
    if (status::HaveStatusInfo::apathy_ != 0) {
        if (data.baseStatus_.hp_ == 0) {
            return 0;
        }
        return 1;
    }
    return data.baseStatus_.hp_;
}

// the party movement of the town and field player managers (DQ VI layout: town 0x1A34, field 0x230)
inline cmn::PartyMoveAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x1A34);
}

inline cmn::PartyMoveAction& getFieldPartyMove(fld::FieldPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x230);
}

inline dss::Fix32Vector3& fld::FieldPlayerManager::getPosition()
{
    return **(dss::Fix32Vector3**)((char*)this + 0x984);
}

inline void fld::FieldPlayerManager::setDirection(short idx)
{
    **(short**)((char*)this + 0x988) = idx;
}

// DQ VI party draw layouts (the header ones are still DQ V's): town at TownPlayerManager 0x98, field at
// FieldPlayerManager 0x26C
struct TownPartyDrawView {
    int vtable_;                                 // 0x0000
    char chara_[8][0x280];                      // 0x0004 DisplayCharacter
    char dataObject_[0x84];                        // 0x1404
    int countReal_;                             // 0x1488
    void setMemberShadow(int index, int flag) { ((DisplayCharacter*)chara_[index])->setShadowFlag(flag); }
};

struct FieldPartyDrawView {
    char chara_[8][0xD8];                       // 0x000 SpriteCharacter
    char unused_6c0[8];                            // 0x6C0
    int countReal_;                             // 0x6C8
    void setShadowFlag(int index, int flag) { ((SpriteCharacter*)chara_[index])->setShadowFlag(flag); }
};

// the party talk data is fetched after the player index (the arguments are evaluated right to left)
inline void setAddPlayer(cmn::PartyTalk& talk, int index)
{
    talk.setAddPlayer(index);
}

bool cmd_isMonster(void* scriptParam)
{
    PARAM_ISMONSTER* param = (PARAM_ISMONSTER*)scriptParam;
    bool ret = false;
    if (cmn::g_cmnPartyInfo.drawSelfChara_ != 0) {
        ret = true;
    }
    if (param->flag == 0) {
        return ret;
    }
    if (ret == false) {
        return true;
    }
    return false;
}

bool cmd_set_player_ride_on(void* scriptParam)
{
    PARAM_SET_PLAYER_RIDE_ON* param = (PARAM_SET_PLAYER_RIDE_ON*)scriptParam;
    int ride = 0;
    switch (param->flag) {
    case 0:
        cmn::g_cmnPartyInfo.menuAction_ = 0x1A;
        break;
    case 1:
        ride = 2;
        cmn::g_cmnPartyInfo.menuAction_ = 0x19;
        break;
    case 2:
        ride = 4;
        cmn::g_cmnPartyInfo.menuAction_ = 0x17;
        break;
    case 3:
        cmn::g_cmnPartyInfo.menuAction_ = 0x11;
        break;
    case 4:
        cmn::g_cmnPartyInfo.menuAction_ = 0x1B;
        break;
    }
    cmn::g_cmnPartyInfo.rideOnType_ = ride;
    cmn::g_cmnPartyInfo.keepRideOn_ = 1;
    return true;
}

bool cmd_set_player_shadow_town(void* scriptParam)
{
    PARAM_SET_PLAYER_SHADOW* param = (PARAM_SET_PLAYER_SHADOW*)scriptParam;
    TownPartyDrawView& partyDraw = *(TownPartyDrawView*)((char*)&twn::TownPlayerManager::getSingleton() + 0x98);
    if (param->index == 0) {
        int count = partyDraw.countReal_;
        for (int i = 0; i < count; i++) {
            partyDraw.setMemberShadow(i, param->flag);
        }
    } else {
        partyDraw.setMemberShadow(param->index, param->flag);
    }
    return true;
}

bool cmd_set_player_shadow_field(void* scriptParam)
{
    PARAM_SET_FIELD_PLAYER_SHADOW* param = (PARAM_SET_FIELD_PLAYER_SHADOW*)scriptParam;
    FieldPartyDrawView& partyDraw = *(FieldPartyDrawView*)((char*)&fld::FieldPlayerManager::getSingleton() + 0x26C);
    int count = partyDraw.countReal_;
    for (int i = 0; i < count; i++) {
        partyDraw.setShadowFlag(i, param->enable);
    }
    return true;
}

bool cmdCharacterSetPartyQuit(void* scriptParam)
{
    PARAM_SET_PARTY_QUIT* param = (PARAM_SET_PARTY_QUIT*)scriptParam;
    status::g_Party.setAllPlayerMode();
    int delIndex = param->index;
    delIndex = status::g_Party.getSortIndex(delIndex);
    if (delIndex != -1) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(delIndex).getHaveStatusInfo().getPlayerIndex());
        status::g_Party.del(delIndex);
        if (param->flag == 1) {
            int carriageOutCount = status::g_Party.getCarriageOutCount();
            int count = status::g_Party.getCount();
            if (carriageOutCount < 4 && count > 4) {
                status::g_Party.reorder(0, 1, 2, 3);
            }
        }
        cmn::GameManager::getSingleton().resetParty();
    }
    return true;
}

bool cmdCharacterSetPartyJoin(void* scriptParam)
{
    PARAM_SET_PARTY_JOIN* param = (PARAM_SET_PARTY_JOIN*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int partyCount = status::g_Party.getCount();
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    int addIndex = param->index;
    int pos = param->pos - 1;
    for (int i = 0; i < partyCount; i++) {
        if (addIndex == status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex()) {
            return true;
        }
    }
    status::PlayerDataAll::setRuidaFlag(addIndex, false);
    status::g_Party.add(addIndex);
    if (pos != -1 && pos < carriageOutCount) {
        int count = 0;
        int playerPos[4] = {-1};
        for (int i = 0; i < 4; i++) {
            playerPos[i] = -1;
        }
        playerPos[pos] = carriageOutCount;
        for (int i = 0; i < carriageOutCount + 1; i++) {
            if (playerPos[i] != -1) {
                i++;
            }
            playerPos[i] = count;
            count++;
        }
        status::g_Party.reorder(playerPos[0], playerPos[1], playerPos[2], playerPos[3]);
    }
    setAddPlayer(cmn::PartyTalk::getSingleton(), param->index);
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

// DQ VI (iOS cmdPartyJoin): a map character joins the party
bool cmdPartyJoin(void* scriptParam)
{
    PARAM_PARTY_JOIN* param = (PARAM_PARTY_JOIN*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int ctrl = getPlacementCtrlId(param->objNo);
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    int pos = param->pos - 1;
    status::g_Party.add(param->index);
    if (pos != -1 && pos < carriageOutCount) {
        int count = 0;
        int playerPos[4] = {-1};
        for (int i = 0; i < 4; i++) {
            playerPos[i] = -1;
        }
        playerPos[pos] = carriageOutCount;
        for (int i = 0; i < carriageOutCount + 1; i++) {
            if (playerPos[i] != -1) {
                i++;
            }
            playerPos[i] = count;
            count++;
        }
        status::g_Party.reorder(playerPos[0], playerPos[1], playerPos[2], playerPos[3]);
    }
    setAddPlayer(cmn::PartyTalk::getSingleton(), param->index);
    cmn::GameManager::getSingleton().resetParty();
    if (utl::PartUtility::isTownPart()) {
        TownCharacterManager::getSingleton()->setDisplay(ctrl, false);
        TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
    } else if (utl::PartUtility::isFieldPart()) {
        fld::FieldCharacterManager::getSingleton()->character_[ctrl]->setVisible(false);
    }
    return true;
}

bool cmdSetPartyTotalRecovery(void* scriptParam)
{
    PARAM_SET_PARTY_TOTAL_RECOVERY* param = (PARAM_SET_PARTY_TOTAL_RECOVERY*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
        switch (param->flag) {
        case 0:
            if (statusInfo.isDeath() == false) {
                statusInfo.revival();
            }
            break;
        case 1:
            statusInfo.revival();
            statusInfo.getStatusChange().clear();
            break;
        case 2:
            statusInfo.setHp(statusInfo.getHpMax());
            break;
        case 3:
            statusInfo.setMp(statusInfo.getMpMax());
            break;
        }
    }
    if (param->flag == 1) {
        cmn::GameManager::getSingleton().resetParty();
    }
    return true;
}

bool cmdIsPartyOrder(void* scriptParam)
{
    PARAM_IS_PARTY_ORDER* param = (PARAM_IS_PARTY_ORDER*)scriptParam;
    status::g_Party.setNormalMode();
    if (param->order == status::g_Party.getSortIndex(param->index)) {
        return true;
    }
    return false;
}

bool cmdIsPartyOrder2(void* scriptParam)
{
    PARAM_IS_PARTY_ORDER2* param = (PARAM_IS_PARTY_ORDER2*)scriptParam;
    status::g_Party.setDisplayMode();
    if (param->order == status::g_Party.getSortIndex(param->index)) {
        return true;
    }
    return false;
}

bool cmdIsPlayerStatusDead(void* scriptParam)
{
    PARAM_IS_PLAYER_STATUS_DEAD* param = (PARAM_IS_PLAYER_STATUS_DEAD*)scriptParam;
    status::g_Party.setPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    if (param->type == 0) {
        if (active == -1) {
            if (getPlayerDataHp(status::PlayerDataAll::getPlayerData(param->index)) > 0) {
                return true;
            }
            return false;
        }
        if (!status::g_Party.getPlayerStatusForPlayerIndex(param->index).getHaveStatusInfo().isDeath() == true) {
            return true;
        }
        return false;
    }
    if (active == -1) {
        if (getPlayerDataHp(status::PlayerDataAll::getPlayerData(param->index)) == 0) {
            return true;
        }
        return false;
    }
    if (status::g_Party.getPlayerStatusForPlayerIndex(param->index).getHaveStatusInfo().isDeath() == true) {
        return true;
    }
    return false;
}

bool cmdSetPartyJoinCarriage()
{
    status::g_Party.setCarriage(true);
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

bool cmd_set_party_call_carriage()
{
    cmn::g_cmnPartyInfo.callCarriage();
    return true;
}

bool cmd_set_player_recovery(void* scriptParam)
{
    PARAM_SET_PLAYER_RECOVERY* param = (PARAM_SET_PLAYER_RECOVERY*)scriptParam;
    status::g_Party.setBattleMode();
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatusForPlayerIndex(param->player).getHaveStatusInfo();
    if (param->flag == 0) {
        if (statusInfo.isDeath()) {
            return true;
        }
        statusInfo.recovery();
    } else {
        statusInfo.rebirth();
        status::g_Party.getPlayerStatusForPlayerIndex(param->player).setBestCondition();
        if (utl::PartUtility::isBattlePart() == false) {
            statusInfo.getStatusChange().clear();
            cmn::GameManager::getSingleton().resetParty();
        }
    }
    return true;
}

bool cmd_set_player_in_carriage(void* scriptParam)
{
    PARAM_SET_PLAYER_IN_CARRIAGE* param = (PARAM_SET_PLAYER_IN_CARRIAGE*)scriptParam;
    if (!status::g_Party.isCarriage()) {
        return true;
    }
    status::g_Party.setBattleMode();
    int member[4] = {-1};
    for (int i = 0; i < 4; i++) {
        member[i] = -1;
    }
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    int addIndex = param->index;
    for (int i = 0; i < carriageOutCount; i++) {
        member[i] = i;
    }
    status::g_Party.add(addIndex);
    status::PlayerDataAll::setRuidaFlag(addIndex, false);
    status::g_Party.reorder(member[0], member[1], member[2], member[3]);
    cmn::GameManager::getSingleton().resetParty();
    setAddPlayer(cmn::PartyTalk::getSingleton(), param->index);
    return true;
}

bool cmd_set_player_magic(void* scriptParam)
{
    PARAM_SET_PLAYER_MAGIC* param = (PARAM_SET_PLAYER_MAGIC*)scriptParam;
    status::g_Party.setPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    if (active == -1) {
        return true;
    }
    int townMagic = 0, battleMagic = 0;
    if (status::UseAction::isUsuallyUse(param->magic) == true) {
        townMagic = param->magic;
    } else {
        battleMagic = param->magic;
    }
    status::g_Party.getPlayerStatus(active).getHaveStatusInfo().getHaveAction().add(battleMagic, townMagic, true);
    return true;
}

void setPlayerEquip(int active, ItemType type, int itemID);

bool cmd_set_player_equip(void* scriptParam)
{
    PARAM_SET_PLAYER_EQUIP* param = (PARAM_SET_PLAYER_EQUIP*)scriptParam;
    status::g_Party.setPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    if (active == -1) {
        return true;
    }
    if (param->weaponID != 0) {
        setPlayerEquip(active, ITEM_WEAPON, param->weaponID);
    }
    if (param->armorID != 0) {
        setPlayerEquip(active, ITEM_ARMOR, param->armorID);
    }
    if (param->shieldID != 0) {
        setPlayerEquip(active, ITEM_SHIELD, param->shieldID);
    }
    if (param->helmetID != 0) {
        setPlayerEquip(active, ITEM_HELMET, param->helmetID);
    }
    if (param->accessoryID != 0) {
        setPlayerEquip(active, ITEM_ACCESSORY, param->accessoryID);
    }
    return true;
}

void setPlayerEquip(int active, ItemType type, int itemID)
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(active).getHaveStatusInfo();
    if (type != status::UseItem::getEquipItemType(itemID)) {
        return;
    }
    if (!statusInfo.isEquipEnable(itemID)) {
        return;
    }
    int itemCount = statusInfo.getHaveItem().getCount();
    int nowEquipID = statusInfo.getHaveItem().getEquipmentItem(type, 0);
    if (nowEquipID != 0) {
        status::g_Party.haveItemSack_.add(nowEquipID);
        for (int i = 0; i < itemCount; i++) {
            int item = statusInfo.getHaveItem().getItem(i);
            if (item == nowEquipID) {
                status::g_MenuStatusWork.itemIndex_ = item;
                statusInfo.execThrow(i);
                break;
            }
        }
    }
    if (statusInfo.getHaveItem().getCount() == 12) {
        int item = statusInfo.getHaveItem().getItem(11);
        status::g_Party.haveItemSack_.add(item);
        status::g_MenuStatusWork.itemIndex_ = item;
        statusInfo.execThrow(11);
    }
    statusInfo.getHaveItem().add(itemID);
    statusInfo.setEquipment(statusInfo.getHaveItem().getCount() - 1);
}

bool cmdChangePlayerDraw(void* scriptParam)
{
    PARAM_CHANGE_PLAYER_DRAW* param = (PARAM_CHANGE_PLAYER_DRAW*)scriptParam;
    cmn::GameManager::getSingleton().playerManager_->changePlayerPose(param->id, param->charaId);
    return true;
}

bool cmdPlayerItemIntoFukuro(void* scriptParam)
{
    PARAM_PLAYER_ITEM_INTO_FUKURO* param = (PARAM_PLAYER_ITEM_INTO_FUKURO*)scriptParam;
    status::g_Party.setAllPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    status::HaveItem* item;
    if (active == -1) {
        item = &status::PlayerDataAll::getPlayerData(param->index).getHaveItem();
    } else {
        item = &status::g_Party.getPlayerStatus(active).getHaveStatusInfo().getHaveItem();
    }
    while (item->getCount() > 0) {
        status::g_Party.haveItemSack_.add(item->getItem(0));
        item->del(0);
    }
    return true;
}

bool cmdSetPlayerAzuke(void* scriptParam)
{
    PARAM_SET_PLAYER_AZUKE* param = (PARAM_SET_PLAYER_AZUKE*)scriptParam;
    status::PlayerDataAll::setRuidaFlag(param->index, true);
    setAddPlayer(cmn::PartyTalk::getSingleton(), param->index);
    return true;
}

bool cmdIsPlayerName(void* scriptParam)
{
    PARAM_IS_PLAYER_NAME* param = (PARAM_IS_PLAYER_NAME*)scriptParam;
    char* heroName = status::PlayerDataAll::getPlayerData(1).getNameString();
    if (param->select == TextAPI::isGirlieName(heroName)) {
        return true;
    }
    return false;
}

bool cmd_party_display2(void* scriptParam);

bool cmd_party_display(void* scriptParam)
{
    PARAM_PARTY_DISPLAY_DQ6* param = (PARAM_PARTY_DISPLAY_DQ6*)scriptParam;
    switch (param->type) {
    case 0:
        if (utl::PartUtility::isTownPart()) {
            twn::TownPlayerManager& manager = twn::TownPlayerManager::getSingleton();
            if (param->flag == 1) {
                manager.resetDrawPartyCount();
                manager.resetAlpha();
            } else {
                manager.setDrawPartyNone();
            }
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
            if (param->flag == 1) {
                manager.resetDrawPartyCount();
            } else {
                manager.setDrawPartyNone();
            }
        }
        break;
    case 1:
        cmd_party_display2(scriptParam);
        break;
    case 2:
        if (utl::PartUtility::isTownPart()) {
            cmd_set_Van_and_Basha(scriptParam);
        }
        break;
    }
    return true;
}

bool cmd_party_display2(void* scriptParam)
{
    PARAM_PARTY_DISPLAY_DQ6* param = (PARAM_PARTY_DISPLAY_DQ6*)scriptParam;
    if (utl::PartUtility::isTownPart()) {
        twn::TownPlayerManager& manager = twn::TownPlayerManager::getSingleton();
        if (param->flag == 0) {
            manager.setPartyDrawOne();
        } else {
            dss::Fix32Vector3 pos(manager.getPosition());
            manager.setPartyToFirst(pos);
            manager.resetDrawPartyCount();
            manager.resetAlpha();
        }
    } else if (utl::PartUtility::isFieldPart()) {
        fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
        if (param->flag == 0) {
            manager.setPartyDrawOne();
        } else {
            dss::Fix32Vector3 pos(manager.getPosition());
            ((fld::FieldParty*)((char*)&manager + 0x230))->setAllPlayerAtFirst();
            manager.resetDrawPartyCount();
        }
    }
    return true;
}

bool cmd_party_redisplay()
{
    cmn::GameManager::getSingleton().playerManager_->resetDrawPartyCount();
    cmn::GameManager::getSingleton().playerManager_->resetAlpha();
    return true;
}

bool cmdSetPartyDirectionByPlayerNo(void* scriptParam)
{
    PARAM_SET_PARTY_DIRECTION_DQ6* param = (PARAM_SET_PARTY_DIRECTION_DQ6*)scriptParam;
    int dir = script::ScriptTypesUtility::typeToDirection(param->direction);
    status::g_Party.setDisplayMode();
    int index = status::g_Party.getSortIndex(param->playerNO);
    if (index != -1) {
        if (utl::PartUtility::isTownPart()) {
            twn::TownPlayerManager& manager = twn::TownPlayerManager::getSingleton();
            if (param->flag == 0) {
                cmn::PartyMoveAction::partyData_[index].state &= ~1;
                return true;
            }
            int direction = cmn::CommonCalculate::getIdxByParam(dir);
            cmn::PartyMoveAction::partyData_[index].state |= 1;
            getTownPartyMove(manager).setMemberDir(index, direction);
        } else if (utl::PartUtility::isFieldPart()) {
            fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
            if (param->flag == 0) {
                cmn::PartyMoveAction::partyData_[index].state &= ~1;
                return true;
            }
            int direction = (short)fld::FieldActionCalculate::getIdxByParam4(dir);
            cmn::PartyMoveAction::partyData_[index].state |= 1;
            getFieldPartyMove(manager).setMemberDir(index, direction);
        }
    }
    return true;
}

// DQ VI (iOS cmdChangeDirectionToSecondpc): the hero turns to the second party member
bool cmdChangeDirectionToSecondpc()
{
    status::g_Party.setDisplayMode();
    dss::Fix32Vector3 vec;
    short dir = 0;
    int index = 1;
    if (status::g_StageAttribute.isCarriageEnter() && status::g_Party.isCarriage()) {
        index += 2;
    }
    if (utl::PartUtility::isTownPart()) {
        twn::TownPlayerManager& manager = twn::TownPlayerManager::getSingleton();
        vec = getTownPartyMove(manager).getMemberPos(index) - getTownPartyMove(manager).getMemberPos(0);
        cmn::CommonCalculate::getIdxByVec(dir, vec);
        twn::TownPlayerManager::getSingleton().setDirection(dir);
    } else if (utl::PartUtility::isFieldPart()) {
        fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
        cmn::PartyMoveAction* party = &getFieldPartyMove(manager);
        vec = party->getMemberPos(index) - party->getMemberPos(0);
        dir = fld::FieldActionCalculate::getDir8ByVector3(vec);
        party->setMemberDir(0, dir);
        fld::FieldPlayerManager::getSingleton().setDirection(dir);
    }
    return true;
}

// DQ VI (iOS cmdChangeTranslucencePc)
bool cmdChangeTranslucencePc(void* scriptParam)
{
    PARAM_CHANGE_TRANSLUCENCE_PC* param = (PARAM_CHANGE_TRANSLUCENCE_PC*)scriptParam;
    if (param->index == 4 || param->index >= 6) {
        return true;
    }
    status::g_Party.setPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    if (active == -1) {
        return true;
    }
    int charaIndex = status::g_Party.getPlayerStatus(active).getHaveStatusInfo().getCharaIndex();
    int alpha = param->alpha;
    if (utl::PartUtility::isTownPart()) {
        ((cmn::PlayerManager&)twn::TownPlayerManager::getSingleton()).changePlayerPose(param->index, alpha + charaIndex);
    } else if (utl::PartUtility::isFieldPart()) {
        ((cmn::PlayerManager&)fld::FieldPlayerManager::getSingleton()).changePlayerPose(param->index, alpha + charaIndex);
    }
    return true;
}

// DQ VI (iOS cmdSetGetOn)
bool cmdSetGetOn(void* scriptParam)
{
    PARAM_SET_GET_ON* param = (PARAM_SET_GET_ON*)scriptParam;
    if (param->flag == 1) {
        fld::g_FieldPlayerInfo.setGetOnShip(true);
    } else {
        fld::g_FieldPlayerInfo.setGetOnShip(false);
    }
    return true;
}

// DQ VI (iOS cmdIsNewChampPc)
bool cmdIsNewChampPc(void* scriptParam)
{
    PARAM_IS_NEW_CHAMP_PC* param = (PARAM_IS_NEW_CHAMP_PC*)scriptParam;
    if (param->rank == status::g_SlimeArenaData.championIndex_) {
        return true;
    }
    return false;
}
