#pragma ipa file
#pragma thumb on
#include "main/script/ScriptStatusCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/global/Global.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/text/TextHook.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma always_inline off

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus()
{
    return haveStatus_;
}

inline status::StatusChange& status::HaveStatusInfo::getStatusChange()
{
    return statusChange_;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline bool status::HaveStatus::isBattleNpc() const
{
    return playerType_ == TYPE_BATTLENPC || playerType_ == 6;
}

inline bool status::HaveStatus::isNoBattleNpc() const
{
    return playerType_ == TYPE_NOBATTLENPC;
}

inline bool status::HaveStatus::isFriendMonster() const
{
    return playerType_ == TYPE_FRIENDMONSTER;
}

inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline int status::PlayerData::getKindIndex()
{
    return kindIndex_;
}

inline status::HaveItemSack& status::BasePartyStatus::getFukuro()
{
    return haveItemSack_;
}

inline short twn::TownPlayerManager::getPartyCharaIndex(int index)
{
    return *(short*)((char*)this + 0x1530 + index * 2);
}

bool isTargetGender(int playerNum, unsigned int param);
bool isTargetType(int playerNum, unsigned int param);
void searchItem(int index, int* findItem, unsigned int* itemID);
bool checkPartyHead(int active, unsigned int type, unsigned int life);
void setPlayerCondition(int active, unsigned int conditionType);

bool cmd_is_procure_item(void* scriptParam)
{
    PARAM_IS_PROCURE_ITEM* param = (PARAM_IS_PROCURE_ITEM*)scriptParam;
    if (status::PartyStatusUtility::isHaveItem(param->item)) {
        return true;
    }
    return false;
}

bool cmd_is_party_top(void* scriptParam)
{
    PARAM_IS_PARTY_TOP* param = (PARAM_IS_PARTY_TOP*)scriptParam;
    status::g_Party.setMemberShiftMode();
    status::HaveStatusInfo* statusInfo = &status::g_Party.getPlayerStatus(0).getHaveStatusInfo();
    int num;
    for (num = 0; num < status::g_Party.getCarriageOutCount(); num++) {
        statusInfo = &status::g_Party.getPlayerStatus(num).getHaveStatusInfo();
        if (!statusInfo->isDeath()) {
            break;
        }
    }
    unsigned int idList[5] = { param->player0, param->player1, param->player2, param->player3, param->player4 };
    bool isTarget = false;
    for (int i = 0; i < 5; i++) {
        if (idList[i] == statusInfo->getPlayerIndex()) {
            isTarget = true;
        }
    }
    if (!isTarget && param->player0 != 0) {
        return false;
    }
    if (param->type != 0 && !isTargetType(num, param->type)) {
        return false;
    }
    if (param->sex != 0 && !isTargetGender(num, param->sex)) {
        return false;
    }
    return true;
}

bool cmd_is_not_party_top(void* scriptParam)
{
    if (!cmd_is_party_top(scriptParam)) {
        return true;
    }
    return false;
}

bool cmd_set_party_reserve_order()
{
    status::g_Party.setBattleModeAndCarriage();
    int memberCount = status::g_Party.getCarriageOutCount();
    if (memberCount < 4) {
        return true;
    }
    int alive[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        alive[i] = -1;
    }
    int death[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        death[i] = -1;
    }
    int aliveCount = 0, deathCount = 0;
    for (int i = 0; i < memberCount; i++) {
        if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isDeath() == true) {
            death[deathCount] = i;
            deathCount++;
        } else {
            alive[aliveCount] = i;
            aliveCount++;
        }
    }
    for (int i = 0; i < deathCount; i++) {
        alive[aliveCount + i] = death[i];
    }
    alive[3] = -1;
    status::g_Party.reorder(alive[0], alive[1], alive[2], alive[3]);
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

bool cmd_party_copy_character(void* scriptParam)
{
    PARAM_PARTY_COPY_CHARACTER* param = (PARAM_PARTY_COPY_CHARACTER*)scriptParam;
    int ctrl = getPlacementCtrlId(param->objNo);
    status::g_Party.setDisplayMode();
    int index = param->order;
    if (status::g_Party.isCarriageEnter() && param->order >= 1) {
        index += 2;
    }
    twn::TownPlayerManager& player = twn::TownPlayerManager::getSingleton();
    TownCharacterManager::getSingleton()->setPosing(ctrl, player.getPartyCharaIndex(index));
    return true;
}

bool isTargetGender(int playerNum, unsigned int param)
{
    status::g_Party.setMemberShiftMode();
    int sex = UserExtractWordHook::getPlayerSex(status::g_Party.getPlayerStatus(playerNum).getHaveStatusInfo().getPlayerIndex());
    if (sex == 0) {
        if (param != 1) {
            return false;
        }
    } else if (sex == 1) {
        if (param != 2) {
            return false;
        }
    } else {
        return false;
    }
    return true;
}

bool isTargetType(int playerNum, unsigned int param)
{
    status::g_Party.setMemberShiftMode();
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(playerNum).getHaveStatusInfo();
    if (statusInfo.getHaveStatus().isBattleNpc()) {
        if (param != 2) {
            return false;
        }
    } else if (statusInfo.getHaveStatus().isPlayer()) {
        if (param == 2) {
            return false;
        }
        if (statusInfo.getPlayerIndex() == 1 && param == 1) {
            return false;
        }
    } else {
        return false;
    }
    return true;
}

bool cmd_check_player_item(void* scriptParam)
{
    PARAM_CHECK_PLAYER_ITEM* param = (PARAM_CHECK_PLAYER_ITEM*)scriptParam;
    status::g_Party.setPlayerMode();
    int countEnd, countStart = 0;
    if (param->flag == 0) {
        countEnd = status::g_Party.getCount();
    } else if (param->flag == 1) {
        countEnd = status::g_Party.getCarriageOutCount();
    } else if (param->flag == 2) {
        countStart = status::g_Party.getCarriageOutCount();
        countEnd = status::g_Party.getCount();
    } else {
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().haveItem_.getCount() < 12) {
                return false;
            }
        }
        return true;
    }
    for (int i = countStart; i < countEnd; i++) {
        if (param->index == 0) {
            if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().haveItem_.getCount() < 12) {
                return true;
            }
        } else if (param->index == status::g_Party.getPlayerIndex(i)) {
            if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().haveItem_.getCount() < 12) {
                return true;
            }
            if (param->flag != 3) {
                return false;
            }
        }
    }
    return false;
}

bool cmdIsPartyMember(void* scriptParam)
{
    PARAM_IS_PARTY_MEMBER* param = (PARAM_IS_PARTY_MEMBER*)scriptParam;
    status::g_Party.setAllPlayerMode();
    int count = status::g_Party.getCount();
    int carriageOut = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (param->index == status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex()) {
            switch (param->type) {
            case 0:
                return true;
            case 1:
                if (i < carriageOut) {
                    return true;
                }
            case 2:
                if (i >= carriageOut) {
                    return true;
                }
                break;
            }
            break;
        }
    }
    return false;
}

bool cmdCheckPlayerHpMp(void* scriptParam)
{
    PARAM_CHECK_PLAYER_HP_MP2* param = (PARAM_CHECK_PLAYER_HP_MP2*)scriptParam;
    bool ret = false;
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param->index);
    if (index == -1) {
        return ret;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(index).getHaveStatusInfo();
    if (param->hpFlag != 0) {
        int nowHp = statusInfo.getHp();
        int maxHp = statusInfo.getHpMax();
        switch (param->hpFlag) {
        case 1:
            if (nowHp == maxHp) {
                ret = true;
            }
            break;
        case 2:
            if (nowHp == 0) {
                ret = true;
            }
            break;
        case 3:
            if (nowHp != maxHp && nowHp > 0) {
                ret = true;
            }
            break;
        case 4: {
            int percent = nowHp * 100 / maxHp;
            if (param->hpCheckFlag == 0) {
                if (percent >= param->checkHp) {
                    ret = true;
                }
            } else if (percent < param->checkHp) {
                ret = true;
            }
            break;
        }
        case 5:
            if (param->hpCheckFlag == 0) {
                if (nowHp >= param->checkHp) {
                    ret = true;
                }
            } else if (nowHp < param->checkHp) {
                ret = true;
            }
            break;
        }
    }
    if (param->mpFlag != 0) {
        int nowMp = statusInfo.getMp();
        int maxMp = statusInfo.getMpMax();
        switch (param->mpFlag) {
        case 1:
            if (nowMp == maxMp) {
                ret = true;
            } else {
                ret = false;
            }
            break;
        case 2:
            if (nowMp == 0) {
                ret = true;
            } else {
                ret = false;
            }
            break;
        case 3:
            if (nowMp != maxMp && nowMp > 0) {
                ret = true;
            }
            break;
        case 4: {
            int percent = nowMp * 100 / maxMp;
            if (param->mpCheckFlag == 0) {
                if (percent >= param->checkMp) {
                    ret = true;
                }
            } else if (percent < param->checkMp) {
                ret = true;
            }
            break;
        }
        case 5:
            if (param->mpCheckFlag == 0) {
                if (nowMp >= param->checkMp) {
                    ret = true;
                }
            } else if (nowMp < param->checkMp) {
                ret = true;
            }
            break;
        }
    }
    return ret;
}

bool cmd_set_player_hp_mp(void* scriptParam)
{
    PARAM_SET_PLAYER_HP_MP* param = (PARAM_SET_PLAYER_HP_MP*)scriptParam;
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param->index);
    if (index == -1) {
        return true;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(index).getHaveStatusInfo();
    short hp = 0, mp = 0;
    switch (param->hpFlag) {
    case 0:
        hp = statusInfo.getHp();
        break;
    case 1:
        hp = statusInfo.getHpMax();
        break;
    case 2:
        hp = 0;
        break;
    case 3:
        hp = 1;
        break;
    case 4:
        hp = statusInfo.getHpMax() * param->percentHP / 100;
        break;
    }
    switch (param->mpFlag) {
    case 0:
        mp = statusInfo.getMp();
        break;
    case 1:
        mp = statusInfo.getMpMax();
        break;
    case 2:
        mp = 0;
        break;
    case 3:
        mp = statusInfo.getMpMax() * param->percentMP / 100;
        break;
    }
    statusInfo.setHp(hp);
    statusInfo.setMp(mp);
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

bool cmd_is_party_item(void* scriptParam)
{
    PARAM_IS_PARTY_ITEM* param = (PARAM_IS_PARTY_ITEM*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int findItem[4] = { 0 };
    for (int i = 0; i < 4; i++) {
        findItem[i] = false;
    }
    unsigned int itemID[4] = { param->item0, param->item1, param->item2, param->item3 };
    int partyCount = status::g_Party.getCount();
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    switch (param->carriage) {
    case 0:
        for (int i = 0; i < partyCount; i++) {
            searchItem(i, findItem, itemID);
        }
        break;
    case 1:
        for (int i = 0; i < carriageOutCount; i++) {
            searchItem(i, findItem, itemID);
        }
        break;
    case 2:
        for (int i = carriageOutCount; i < partyCount; i++) {
            searchItem(i, findItem, itemID);
        }
        break;
    }
    if (param->bag == 0) {
        status::HaveItemSack& sackInfo = status::g_Party.getFukuro();
        int sackCount = sackInfo.getCount();
        for (int i = 0; i < sackCount; i++) {
            for (int j = 0; j < 4; j++) {
                if (itemID[j] == sackInfo.getItem(i)) {
                    findItem[j] = true;
                }
            }
        }
    }
    if (param->rule == 0) {
        if (findItem[0] == true || findItem[1] == true || findItem[2] == true || findItem[3] == true) {
            return true;
        }
    } else if (findItem[0] == true && findItem[1] == true && findItem[2] == true && findItem[3] == true) {
        return true;
    }
    return false;
}

bool cmd_is_not_party_item(void* scriptParam)
{
    if (!cmd_is_party_item(scriptParam)) {
        return true;
    }
    return false;
}

bool cmdIsPlayerItem(void* scriptParam)
{
    PARAM_IS_PLAYER_ITEM* param = (PARAM_IS_PLAYER_ITEM*)scriptParam;
    status::g_Party.setPlayerMode();
    int findItem[4] = { 0 };
    for (int i = 0; i < 4; i++) {
        findItem[i] = false;
    }
    unsigned int itemID[4] = { param->item0, param->item1, param->item2, param->item3 };
    int active;
    if (param->flag == 0) {
        active = status::g_Party.getSortIndex(param->index);
        if (active == -1) {
            return false;
        }
    } else {
        active = param->index;
        if ((unsigned int)active >= status::g_Party.getCount()) {
            return false;
        }
    }
    searchItem(active, findItem, itemID);
    if (param->rule == 0) {
        for (int i = 0; i < 4; i++) {
            if (findItem[i] == true) {
                return true;
            }
        }
    } else if ((findItem[0] == true || itemID[0] == 0) && (findItem[1] == true || itemID[1] == 0) &&
               (findItem[2] == true || itemID[2] == 0) && (findItem[3] == true || itemID[3] == 0)) {
        return true;
    }
    return false;
}

bool cmdIsNotPlayerItem(void* scriptParam)
{
    if (!cmdIsPlayerItem(scriptParam)) {
        return true;
    }
    return false;
}

void searchItem(int index, int* findItem, unsigned int* itemID)
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(index).getHaveStatusInfo();
    if (statusInfo.getHaveStatus().isPlayer() != false ? 1 : 0) {
        int itemCount = statusInfo.haveItem_.getCount();
        for (int i = 0; i < itemCount; i++) {
            for (int j = 0; j < 4; j++) {
                if (itemID[j] == statusInfo.haveItem_.getItem(i)) {
                    findItem[j] = true;
                }
            }
        }
    }
}

bool cmd_is_party_head_count(void* scriptParam)
{
    PARAM_IS_PARTY_HEAD_COUNT* param = (PARAM_IS_PARTY_HEAD_COUNT*)scriptParam;
    status::g_Party.setBattleMode();
    int carriageOutIndex[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        carriageOutIndex[i] = -1;
    }
    int carriageInIndex[8] = { -1 };
    for (int i = 0; i < 8; i++) {
        carriageInIndex[i] = -1;
    }
    int allCount = status::g_Party.getCount();
    int checkCountOut = status::g_Party.getCarriageOutCount();
    int checkCountIn = allCount - checkCountOut;
    int checkCount = 0;
    for (int i = 0; i < checkCountOut; i++) {
        carriageOutIndex[i] = status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex();
    }
    for (int i = 0; i < allCount; i++) {
        status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
        int checkIndex = statusInfo.getPlayerIndex();
        bool carriageOut = false;
        for (int j = 0; j < checkCountOut; j++) {
            if (checkIndex == carriageOutIndex[j]) {
                carriageOut = true;
                break;
            }
        }
        if (!carriageOut && !statusInfo.getHaveStatus().isNoBattleNpc()) {
            carriageInIndex[checkCount] = checkIndex;
            checkCount++;
        }
    }
    checkCount = 0;
    switch (param->carriage) {
    case 0:
        for (int i = 0; i < allCount; i++) {
            if (checkPartyHead(i, param->select, param->life) == true) {
                checkCount++;
            }
        }
        break;
    case 1:
        for (int i = 0; i < checkCountOut; i++) {
            for (int j = 0; j < allCount; j++) {
                if (carriageOutIndex[i] == status::g_Party.getPlayerStatus(j).getHaveStatusInfo().getPlayerIndex()) {
                    if (checkPartyHead(j, param->select, param->life) == true) {
                        checkCount++;
                    }
                    break;
                }
            }
        }
        break;
    case 2:
        if (status::g_Party.carriage_) {
            for (int i = 0; i < checkCountIn; i++) {
                for (int j = 0; j < allCount; j++) {
                    if (carriageInIndex[i] == status::g_Party.getPlayerStatus(j).getHaveStatusInfo().getPlayerIndex()) {
                        if (checkPartyHead(i, param->select, param->life) == true) {
                            checkCount++;
                        }
                        break;
                    }
                }
            }
        }
        break;
    }
    switch (param->operation) {
    case 0:
        if (checkCount == param->value) {
            return true;
        }
        break;
    case 1:
        if (checkCount >= param->value) {
            return true;
        }
        break;
    case 2:
        if (checkCount < param->value) {
            return true;
        }
        break;
    }
    return false;
}

bool cmd_is_not_party_head_count(void* scriptParam)
{
    if (!cmd_is_party_head_count(scriptParam)) {
        return true;
    }
    return false;
}

bool checkPartyHead(int active, unsigned int type, unsigned int life)
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(active).getHaveStatusInfo();
    if (type == 1 && statusInfo.getHaveStatus().isFriendMonster()) {
        return false;
    }
    if (type == 2 && !statusInfo.getHaveStatus().isFriendMonster()) {
        return false;
    }
    if (life == 1) {
        if (!statusInfo.isDeath()) {
            return true;
        }
        return false;
    }
    if (life == 2) {
        return statusInfo.isDeath();
    }
    return true;
}

bool cmdSetPlayerParam(void* scriptParam)
{
    PARAM_SET_PLAYER_PARAM* param = (PARAM_SET_PLAYER_PARAM*)scriptParam;
    status::g_Party.setPlayerMode();
    int active = status::g_Party.getSortIndex(param->index);
    if (active == -1) {
        return true;
    }
    char value = param->value;
    if (param->flag == 1) {
        value *= -1;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(active).getHaveStatusInfo();
    switch (param->change) {
    case 0:
        statusInfo.addStrength(value);
        break;
    case 1:
        statusInfo.getHaveStatus().addAgility(value);
        break;
    case 2:
        statusInfo.addProtection(value);
        break;
    case 3:
        statusInfo.addWisdom(value);
        break;
    case 4:
        statusInfo.addCool(value);
        break;
    case 5:
        statusInfo.addHpMax(value);
        statusInfo.getHaveStatus().addHpMaxOrg(value);
        statusInfo.setHpMaxEffect();
        break;
    case 6:
        statusInfo.addMpMax(value);
        statusInfo.getHaveStatus().addMpMaxOrg(value);
        statusInfo.setMpMaxEffect();
        break;
    }
    return true;
}

bool cmdSetPlayerCondition(void* scriptParam)
{
    PARAM_SET_PLAYER_CONDITION* param = (PARAM_SET_PLAYER_CONDITION*)scriptParam;
    status::g_Party.setBattleModeAndCarriage();
    int carriageOut[4] = { 0 };
    for (int i = 0; i < 4; i++) {
        carriageOut[i] = 0;
    }
    int carriageIn[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        carriageIn[i] = 0;
    }
    int allCount = status::g_Party.getCount();
    int carriageOutCount = status::g_Party.getCarriageOutCount();
    int count = 0;
    for (int i = 0; i < carriageOutCount; i++) {
        carriageOut[i] = status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex();
    }
    for (int i = carriageOutCount; i < allCount; i++) {
        carriageIn[count] = status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getPlayerIndex();
        count++;
    }
    switch (param->select) {
    case 3: {
        int active = status::g_Party.getSortIndex(param->index);
        if (active != -1) {
            setPlayerCondition(active, param->condition);
        }
        break;
    }
    case 4: {
        int active = param->index - 1;
        if (active < allCount) {
            setPlayerCondition(active, param->condition);
        }
        break;
    }
    case 1:
        for (int i = 0; i < carriageOutCount; i++) {
            int active = status::g_Party.getSortIndex(carriageOut[i]);
            setPlayerCondition(active, param->condition);
        }
        break;
    case 2: {
        int count = allCount - carriageOutCount;
        for (int i = 0; i < count; i++) {
            int active = status::g_Party.getSortIndex(carriageIn[i]);
            setPlayerCondition(active, param->condition);
        }
        break;
    }
    case 0:
        for (int i = 0; i < allCount; i++) {
            setPlayerCondition(i, param->condition);
        }
        break;
    }
    cmn::GameManager::getSingleton().resetParty();
    return true;
}

void setPlayerCondition(int active, unsigned int conditionType)
{
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(active).getHaveStatusInfo();
    switch (conditionType) {
    case 0:
        statusInfo.setHp(0);
        break;
    case 1:
        statusInfo.setHp(1);
        break;
    case 2:
        if (statusInfo.isDeath() == true) {
            break;
        }
        statusInfo.getStatusChange().setup(dq6::level::ActionParam::ACTIONTYPE_DOKU, false);
        break;
    case 3:
        break;
    case 4:
        statusInfo.getStatusChange().clear();
        break;
    }
}

bool cmdIsPutinMonsterJisan(void* scriptParam)
{
    PARAM_IS_PUTIN_MONSTER_JISAN* param = (PARAM_IS_PUTIN_MONSTER_JISAN*)scriptParam;
    return status::PlayerDataAll::isRuidaFlag(param->index);
}

bool cmdSetReturnChurch(void* scriptParam)
{
    PARAM_SET_RETURN_CHURCH* param = (PARAM_SET_RETURN_CHURCH*)scriptParam;
    status::g_StageInfo.returnChurchData_ = (unsigned short)param->index;
    return true;
}

bool cmd_map_effect_sepia()
{
    DSSAObject::setHueChange(true);
    g_StageTemporary.sepiaFlag_ = true;
    return true;
}

bool cmdCheckEquipment(void* scriptParam)
{
    PARAM_CHECK_EQUIPMENT* param = (PARAM_CHECK_EQUIPMENT*)scriptParam;
    unsigned int index = param->index;
    int equip0 = param->equip0;
    int equip1 = param->equip1;
    int equip2 = param->equip2;
    int equip3 = param->equip3;
    int equip4 = param->equip4;
    status::g_Party.setPlayerMode();
    int carriageOut = status::g_Party.getCarriageOutCount();
    if (status::g_Party.getSortIndex(index) >= carriageOut) {
        return false;
    }
    if (status::g_Party.getSortIndex(index) == -1) {
        return false;
    }
    status::HaveEquipment& equipment = status::g_Party.getPlayerStatusForPlayerIndex(index).getHaveStatusInfo().haveEquipment_;
    if (equip0 > 0 && !equipment.isEquipment(equip0)) {
        return false;
    }
    if (equip1 > 0 && !equipment.isEquipment(equip1)) {
        return false;
    }
    if (equip2 > 0 && !equipment.isEquipment(equip2)) {
        return false;
    }
    if (equip3 > 0 && !equipment.isEquipment(equip3)) {
        return false;
    }
    if (equip4 > 0 && !equipment.isEquipment(equip4)) {
        return false;
    }
    return true;
}

bool cmdPlayerDemolition(void* scriptParam)
{
    PARAM_PLAYER_DEMOLITION* param = (PARAM_PLAYER_DEMOLITION*)scriptParam;
    status::g_Party.setBattleMode();
    cmn::PlayerManager::setLock(true);
    int count = status::g_Party.getCount();
    if (param->flag == 0) {
        count = status::g_Party.getCarriageOutCount();
    }
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i).getHaveStatusInfo().setDeath();
    }
    status::PartyStatusUtility::recoveryDemolition();
    g_Global.endBattle(true);
    return true;
}

bool cmdSetPlayerParamLineNumber(void* scriptParam)
{
    PARAM_SET_PLAYER_PARAM_LINE_NUMBER* param = (PARAM_SET_PLAYER_PARAM_LINE_NUMBER*)scriptParam;
    if (param->mode == 0) {
        status::g_Party.setDisplayMode();
    } else {
        status::g_Party.setNormalMode();
    }
    int count = status::g_Party.getPlayerCount();
    if (param->line >= count) {
        return true;
    }
    short value = param->value;
    if (param->flag == 1) {
        value *= -1;
    }
    status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(param->line).getHaveStatusInfo();
    switch (param->change) {
    case 0:
        statusInfo.addStrength(value);
        break;
    case 1:
        statusInfo.getHaveStatus().addAgility(value);
        break;
    case 2:
        statusInfo.addProtection(value);
        break;
    case 3:
        statusInfo.addWisdom(value);
        break;
    case 4:
        statusInfo.addCool(value);
        break;
    case 5:
        statusInfo.addHpMax(value);
        statusInfo.getHaveStatus().addHpMaxOrg(value);
        statusInfo.setHpMaxEffect();
        break;
    case 6:
        statusInfo.addMpMax(value);
        statusInfo.getHaveStatus().addMpMaxOrg(value);
        statusInfo.setMpMaxEffect();
        break;
    }
    return true;
}

bool cmdCheckJobLevel(void* scriptParam)
{
    PARAM_CHECK_JOB_LEVEL* param = (PARAM_CHECK_JOB_LEVEL*)scriptParam;
    status::g_Party.setPlayerMode();
    if (param->job == 0) {
        for (int job = 1; job < 0x13; job++) {
            switch (param->select) {
            case 0:
                if (!status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)job, 1)) {
                    if (job >= 0x12) {
                        return true;
                    }
                    break;
                }
                return false;
            case 1:
                if (status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)job, 1) &&
                    !status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)job, 5)) {
                    if (job >= 0x12) {
                        return true;
                    }
                    break;
                }
                return false;
            case 2:
                if (status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)job, 5)) {
                    if (job >= 0x12) {
                        return true;
                    }
                    break;
                }
                return false;
            }
        }
    } else {
        switch (param->select) {
        case 0:
            if (!status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)param->job, 1)) {
                return true;
            }
            break;
        case 1:
            if (status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)param->job, 1) &&
                !status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)param->job, 5)) {
                return true;
            }
            break;
        case 2:
            if (status::PartyStatusUtility::isExistJobLevel((DQ6_PLAYER_JOB)param->job, 5)) {
                return true;
            }
            break;
        }
    }
    return false;
}

bool cmdIsPlayerLevel(void* scriptParam)
{
    PARAM_IS_PLAYER_LEVEL* param = (PARAM_IS_PLAYER_LEVEL*)scriptParam;
    status::g_Party.setPlayerMode();
    unsigned char level = status::g_Party.getPlayerStatusForPlayerIndex(param->index).getHaveStatusInfo().getHaveStatus().level_;
    switch (param->operation) {
    case 0:
        if (level == param->level) {
            return true;
        }
        return false;
    case 1:
        if (level >= param->level) {
            return true;
        }
        return false;
    case 2:
        if (level < param->level) {
            return true;
        }
        return false;
    }
    return false;
}

bool cmdSetInactiveStatus(void* scriptParam)
{
    PARAM_SET_INACTIVE_STATUS* param = (PARAM_SET_INACTIVE_STATUS*)scriptParam;
    status::PartyStatusUtility::setApathy(param->flag);
    return true;
}

bool cmdSetPartyKindCure(void* scriptParam)
{
    PARAM_SET_PARTY_KIND_CURE* param = (PARAM_SET_PARTY_KIND_CURE*)scriptParam;
    status::g_Party.setNormalMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).getHaveStatusInfo();
        switch (param->kind) {
        case 0:
            if (!statusInfo.isDeath()) {
                statusInfo.revival();
            }
            break;
        case 1:
            statusInfo.revival();
            statusInfo.getStatusChange().clear();
            break;
        case 2:
            if (!statusInfo.isDeath()) {
                statusInfo.setHp(statusInfo.getHpMax());
            }
            break;
        case 3:
            if (!statusInfo.isDeath()) {
                statusInfo.setMp(statusInfo.getMpMax());
            }
            break;
        }
    }
    if (param->kind == 1) {
        cmn::GameManager::getSingleton().resetParty();
    }
    return true;
}

bool cmdMapPointEnable(void* scriptParam)
{
    PARAM_MAP_POINT_ENABLE* param = (PARAM_MAP_POINT_ENABLE*)scriptParam;
    fld::FieldStage::getSingleton()->setSymbolFlag(param->symbol);
    return true;
}
