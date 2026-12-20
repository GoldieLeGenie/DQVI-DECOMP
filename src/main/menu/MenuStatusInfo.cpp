#include "main/menu/MenuStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/util/PartUtility.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionMessage.hpp"
#include "main/status/ActionCheckEnable.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/action/NormalActionFlowManager.hpp"

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

#pragma thumb on

int menu::MenuStatusInfo::execMessageEnable_ = 1;
int menu::MenuStatusInfo::resultMessageEnable_ = 1;

inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline bool status::HaveStatus::isBattleNpc() const
{
    int flag = (playerType_ == TYPE_BATTLENPC || playerType_ == TYPE_CALLBACKMONSTER);
    if (flag) {
        return true;
    }
    return false;
}

static inline int getPlayerHp(status::PlayerData& playerData)
{
    if (status::HaveStatusInfo::apathy_) {
        if (playerData.baseStatus_.hp_ == 0) {
            return 0;
        }
        return 1;
    }
    return playerData.baseStatus_.hp_;
}

static inline int getPlayerHpMax(status::PlayerData& playerData)
{
    if (status::HaveStatusInfo::apathy_) {
        return 1;
    }
    return playerData.baseStatus_.hpMax_;
}

void menu::MenuStatusInfo::setMode(ACCESS_MODE mode)
{
    if (mode == NORMAL_MODE) {
        status::g_Party.setNormalMode();
    }
    if (mode == PLAYER_MODE) {
        status::g_Party.setPlayerMode();
    }
    if (mode == BATTLE_MODE) {
        status::g_Party.setBattleMode();
    }
    if (mode == BATTLE_CARRIAGE_MODE) {
        status::g_Party.setBattleModeWithCarriage();
    }
    if (mode == BATTLE_AND_CARRIAGE_MODE) {
        status::g_Party.setBattleModeAndCarriage();
    }
    if (mode == DISPLAY_MODE) {
        status::g_Party.setDisplayMode();
    }
    if (mode == SHIFT_MEMBER_MODE) {
        status::g_Party.setMemberShiftMode();
    }
    if (mode == ALL_PLAYER_MODE) {
        status::g_Party.setAllPlayerMode();
    }
}

menu::MenuStatusInfo::ACCESS_MODE menu::MenuStatusInfo::getMode()
{
    if (status::g_Party.isPlayerMode() == true) {
        return PLAYER_MODE;
    }
    if (status::g_Party.isBattleMode() == true) {
        return BATTLE_MODE;
    }
    if (status::g_Party.isBattleModeWithCarriage() == true) {
        return BATTLE_CARRIAGE_MODE;
    }
    if (status::g_Party.isBattleModeAndCarriage() == true) {
        return BATTLE_AND_CARRIAGE_MODE;
    }
    if (status::g_Party.isDisplayMode() == true) {
        return DISPLAY_MODE;
    }
    if (status::g_Party.isMemberShiftMode() == true) {
        return SHIFT_MEMBER_MODE;
    }
    if (status::g_Party.isAllPlayerMode() == true) {
        return ALL_PLAYER_MODE;
    }
    return NORMAL_MODE;
}

unsigned int menu::MenuStatusInfo::getGold()
{
    return status::g_Party.gold_;
}

void menu::MenuStatusInfo::setGold(unsigned int gold)
{
    status::g_Party.setGold(gold);
}

unsigned int menu::MenuStatusInfo::getCoin()
{
    return status::g_Party.casinoCoin_;
}

void menu::MenuStatusInfo::setCoin(unsigned int coin)
{
    status::g_Party.setCasinoCoin(coin);
}

unsigned int menu::MenuStatusInfo::getBank()
{
    return status::g_Party.bankMoney_;
}

void menu::MenuStatusInfo::setBank(unsigned int bank)
{
    status::g_Party.setBankMoney(bank);
}

unsigned int menu::MenuStatusInfo::getMedal()
{
    return status::g_Party.medalCoin_;
}

void menu::MenuStatusInfo::setMedal(unsigned int medal)
{
    status::g_Party.setMedalCoin(medal);
}

unsigned int menu::MenuStatusInfo::getPlayerMedal()
{
    return status::g_Party.playerMedalCoin_;
}

void menu::MenuStatusInfo::setPlayerMedal(unsigned int medal)
{
    status::g_Party.setPlayerMedalCoin(medal);
}

int menu::MenuStatusInfo::getPartyCount(PARTY_COUNT mode)
{
    int count = 0;
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        if (mode == COUNT_ALL) {
            count = status::g_Party.getCount();
        }
        if (mode == COUNT_CARRIAGE_IN) {
            count = status::g_Party.getCarriageCount();
        }
        if (mode == COUNT_CARRIAGE_OUT) {
            count = status::g_Party.getCarriageOutCount();
        }
    } else {
        count = status::PlayerDataAll::getPlayerCountInRuida();
    }
    return count;
}

bool menu::MenuStatusInfo::isCarriageEnable()
{
    return status::g_Party.isCarriageEnableOnGame();
}

bool menu::MenuStatusInfo::isCarriagePosition(int playerIndex, PLAYER_POSITION position)
{
    bool inside = status::g_Party.isInsideCarriage(playerIndex);
    if (position == POSITION_CARRIAGE_IN) {
        return inside;
    }
    if (position == POSITION_CARRIAGE_OUT) {
        if (inside) {
            return false;
        }
        return true;
    }
    return false;
}

bool menu::MenuStatusInfo::ableToShow()
{
    status::HaveAction::ActionMode mode = status::HaveAction::getActionMode();
    status::HaveAction::setTownMode();
    int charMax = getPartyCount(COUNT_ALL);
    bool found = false;
    for (int i = 0; i < charMax; i++) {
        if (getHaveAction(i).isAction(0xb5) == true) {
            found = true;
            break;
        }
    }
    status::HaveAction::setActionMode(mode);
    return found;
}

void menu::MenuStatusInfo::reorder(int index0, int index1, int index2, int index3)
{
    status::g_Party.reorder(index0, index1, index2, index3);
    if (!utl::PartUtility::isBattlePart()) {
        ACCESS_MODE mode = getMode();
        cmn::GameManager::getSingleton().resetParty();
        setMode(mode);
    }
}

void menu::MenuStatusInfo::addPlayer(int activeChara)
{
    status::g_Party.add(activeChara);
}

void menu::MenuStatusInfo::delPlayer(int activeChara)
{
    status::g_Party.del(activeChara);
}

int menu::MenuStatusInfo::getLeadPc()
{
    int index = 0;
    int count = getPartyCount(COUNT_ALL);
    while (isPlayerCondition(index, CONDITION_DEATH) == true) {
        index++;
        if (index >= count) {
            index = 0;
            break;
        }
    }
    return index;
}

int menu::MenuStatusInfo::getPlayerIndex(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        return getPlayerStatus(activeChara).haveStatusInfo_.haveStatus_.playerIndex_;
    }
    return status::PlayerDataAll::getPlayerCtrlInRuida(activeChara);
}

int menu::MenuStatusInfo::getPlayerIconIndex(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        return getHaveStatusInfo(activeChara).getIconIndex();
    }
    return getPlayerData(activeChara).getIconIndex();
}

int menu::MenuStatusInfo::getPlayerCharaIndex(int activeChara)
{
    return getHaveStatusInfo(activeChara).getCharaIndex();
}

int menu::MenuStatusInfo::getPlayerCareer(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        int playerIndex = getPlayerIndex(activeChara);
        if (isPlayerType(activeChara, (PLAYER_TYPE)5) == true) {
            return dq6::level::CharacterInitData::getRecord(playerIndex)->monsterID;
        }
        if (status::g_Story.isGetVehicle(playerIndex) == true) {
            return getHaveStatusInfo(activeChara).haveStatus_.getCareer2();
        }
        return getHaveStatusInfo(activeChara).haveStatus_.getCareer1();
    }
    int playerIndex = status::PlayerDataAll::getPlayerCtrlInRuida(activeChara);
    dq6::level::CharacterInitData* data = dq6::level::CharacterInitData::getRecord(playerIndex);
    if (data->getType() == 5) {
        return data->monsterID;
    }
    if (status::g_Story.isGetVehicle(playerIndex) == true) {
        return data->career2;
    }
    return data->career1;
}

int menu::MenuStatusInfo::getPlayerSex(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        return getHaveStatusInfo(activeChara).haveStatus_.sexId_;
    }
    return getPlayerData(activeChara).getSexId();
}

int menu::MenuStatusInfo::getPlayerSortIndex(int activeChara)
{
    return status::g_Party.getSortIndex(activeChara);
}

bool menu::MenuStatusInfo::isPlayerType(int activeChara, PLAYER_TYPE type)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        status::HaveStatus& haveStatus = getHaveStatusInfo(activeChara).haveStatus_;
        switch (type) {
        case 1:
        case 2:
            if (haveStatus.isPlayer() != false) {
                return true;
            }
            return false;
        case 5:
            if (haveStatus.playerType_ == status::HaveStatus::TYPE_FRIENDMONSTER) {
                return true;
            }
            return false;
        case 3:
            if (haveStatus.isBattleNpc()) {
                return true;
            }
            return false;
        case 4:
            if (haveStatus.playerType_ == status::HaveStatus::TYPE_NOBATTLENPC) {
                return true;
            }
            return false;
        }
    } else {
        dq6::level::CharacterInitData* data =
            dq6::level::CharacterInitData::getRecord(status::PlayerDataAll::getPlayerCtrlInRuida(activeChara));
        if (getPlayerIndex(activeChara) == 1 && (type == 1 || type == 2)) {
            return true;
        }
        if (type == data->getType()) {
            return true;
        }
        return false;
    }
    return false;
}

int menu::MenuStatusInfo::isPlayerCondition(int activeChara, PLAYER_CONDITION condition)
{
    int flag = status::g_MenuStatusWork.ruidaMode_;
    switch (condition) {
    case CONDITION_ALIVE:
        if (flag == 0) {
            if (!getHaveStatusInfo(activeChara).isDeath()) {
                return true;
            }
            return false;
        }
        if (getPlayerHp(getPlayerData(activeChara)) != 0) {
            return true;
        }
        break;
    case CONDITION_DEATH:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).isDeath();
        }
        if (getPlayerHp(getPlayerData(activeChara)) == 0) {
            return true;
        }
        break;
    case CONDITION_NEARDEATH: {
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).isNearDeath();
        }
        int hp = getPlayerHp(getPlayerData(activeChara));
        int hpMax = getPlayerHpMax(getPlayerData(activeChara));
        if (hp == 1 && hpMax != 1) {
            return true;
        }
        if (hp > 0 && hp <= hpMax / 4 - 1) {
            return true;
        }
        break;
    }
    case CONDITION_POISON:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU);
        }
        return getPlayerData(activeChara).isPoison();
    case CONDITION_VENOM:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU);
        }
        return getPlayerData(activeChara).isVenom();
    case CONDITION_ITEM_SPELL: {
        int count = getPlayerItemCount(activeChara);
        for (int i = 0; i < count; i++) {
            if (isPlayerEquipItemIndex(activeChara, i) == true && status::UseItem::isCurse(getPlayerItemID(activeChara, i)) == true) {
                return true;
            }
        }
        break;
    }
    case CONDITION_SLEEP:
        if (flag == 0) {
            if (!utl::PartUtility::isBattlePart() &&
                getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_WALK_SLEEP)) {
                return true;
            }
            if (getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                return true;
            }
            return false;
        }
        return false;
    case CONDITION_MANUSA:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MANUSA);
        }
        return false;
    case CONDITION_MAHOTON:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOTON);
        }
        return false;
    case CONDITION_KONRAN:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN);
        }
        return false;
    case CONDITION_MAHI:
        if (flag == 0) {
            return getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI);
        }
        return false;
    }
    return false;
}

bool menu::MenuStatusInfo::isPlayerItemSort(int activeChara)
{
    int count = 0;
    int itemCount = getPlayerItemCount(activeChara);
    for (int i = 0; i < itemCount; i++) {
        if (!status::UseItem::isOrder(getPlayerItemID(activeChara, i)) || isPlayerEquipItemIndex(activeChara, i) == true) {
            count++;
        }
    }
    if (count == 12) {
        return false;
    }
    return true;
}

bool menu::MenuStatusInfo::isPlayerClever(int activeChara)
{
    if (getHaveStatusInfo(activeChara).statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN)) {
        return false;
    }
    return true;
}

int menu::MenuStatusInfo::getPlayerTactics(int activeChara)
{
    return getPlayerStatus(activeChara).haveStatusInfo_.haveStatus_.command_;
}

void menu::MenuStatusInfo::setPlayerTactics(int activeChara, CommandType command)
{
    getPlayerStatus(activeChara).haveStatusInfo_.haveStatus_.command_ = command;
}

int menu::MenuStatusInfo::getPlayerJob(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        return getHaveStatusInfo(activeChara).haveJob_.job_;
    }
    return getPlayerData(activeChara).haveJob_.job_;
}

void menu::MenuStatusInfo::setPlayerJob(int activeChara, DQ6_PLAYER_JOB job)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        getHaveStatusInfo(activeChara).changeJob(job, false);
    }
}

int menu::MenuStatusInfo::getPlayerJobLevel(int activeChara)
{
    return getPlayerJobLevel(activeChara, 0);
}

int menu::MenuStatusInfo::getPlayerJobLevel(int activeChara, int job)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        return getHaveStatusInfo(activeChara).haveJob_.getJobLevel((DQ6_PLAYER_JOB)job);
    }
    return getPlayerData(activeChara).haveJob_.getJobLevel((DQ6_PLAYER_JOB)job);
}

int menu::MenuStatusInfo::getPlayerJobLevelNextCount(int activeChara)
{
    return getHaveStatusInfo(activeChara).haveJob_.getBattleCountJobLevelup();
}

bool menu::MenuStatusInfo::isEnableSelectJob(int activeChara, DQ6_PLAYER_JOB job)
{
    int level[10];
    status::HaveJob* haveJob;
    if (job < 10) {
        return true;
    }
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        haveJob = &getHaveStatusInfo(activeChara).haveJob_;
    } else {
        haveJob = &getPlayerData(activeChara).haveJob_;
    }
    if (haveJob->getJobLevel(job) != 0) {
        return true;
    }
    for (int i = 0; i < 10; i++) {
        level[i] = haveJob->getJobLevel((DQ6_PLAYER_JOB)i);
    }
    switch (job) {
    case 10:
        if (level[1] == 8 && level[2] == 8) {
            return true;
        }
        break;
    case 11:
        if (level[1] == 8 && level[3] == 8) {
            return true;
        }
        break;
    case 12:
        if (level[2] == 8 && level[4] == 8) {
            return true;
        }
        break;
    case 13:
        if (level[3] == 8 && level[4] == 8) {
            return true;
        }
        break;
    case 14:
        if (level[7] == 8 && level[6] == 8 && level[8] == 8) {
            return true;
        }
        break;
    case 15:
        if (level[5] == 8 && level[9] == 8) {
            return true;
        }
        break;
    case 16: {
        bool job10 = haveJob->getJobLevel((DQ6_PLAYER_JOB)10) == 8 ? true : false;
        bool job13 = haveJob->getJobLevel((DQ6_PLAYER_JOB)13) == 8 ? true : false;
        bool job14 = haveJob->getJobLevel((DQ6_PLAYER_JOB)14) == 8 ? true : false;
        bool job15 = haveJob->getJobLevel((DQ6_PLAYER_JOB)15) == 8 ? true : false;
        if (getPlayerIndex(activeChara) == 1) {
            if (job10 == true || job13 == true || job14 == true || job15 == true) {
                return true;
            }
        } else if (job10 == true && job13 == true && job14 == true && job15 == true) {
            return true;
        }
        break;
    }
    case 17:
        return isPlayerHaveItem(activeChara, 0xfe);
    case 18:
        return isPlayerHaveItem(activeChara, 0xff);
    }
    return false;
}

bool menu::MenuStatusInfo::isExperienceDoragon()
{
    ACCESS_MODE mode = getMode();
    setMode(BATTLE_MODE);
    bool found = false;
    int count = getPartyCount(COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (getPlayerJobLevel(i, 0x11) != 0) {
            found = true;
            break;
        }
    }
    setMode(mode);
    return found;
}

bool menu::MenuStatusInfo::isExperienceHagure()
{
    ACCESS_MODE mode = getMode();
    setMode(BATTLE_MODE);
    bool found = false;
    int count = getPartyCount(COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (getPlayerJobLevel(i, 0x12) != 0) {
            found = true;
            break;
        }
    }
    setMode(mode);
    return found;
}

int menu::MenuStatusInfo::getPlayerItemID(int activeChara, int activeItem)
{
    return getHaveItem(activeChara).getItem(activeItem);
}

int menu::MenuStatusInfo::getPlayerItemCount(int activeChara)
{
    return getHaveItem(activeChara).getCount();
}

bool menu::MenuStatusInfo::isPlayerHaveItem(int activeChara, int itemID)
{
    return getHaveItem(activeChara).isItem(itemID);
}

void menu::MenuStatusInfo::throwPlayerItem(int activeChara, int activeItem)
{
    if (status::g_MenuStatusWork.ruidaMode_ == 0) {
        getHaveStatusInfo(activeChara).execThrow(activeItem);
    } else {
        getHaveItem(activeChara).del(activeItem);
    }
}

void menu::MenuStatusInfo::throwPlayerItemForID(int activeChara, int itemID)
{
    int count = getPlayerItemCount(activeChara);
    for (int i = 0; i < count; i++) {
        if (itemID == getPlayerItemID(activeChara, i)) {
            throwPlayerItem(activeChara, i);
            return;
        }
    }
}

void menu::MenuStatusInfo::addPlayerItem(int activeChara, int itemID)
{
    getHaveItem(activeChara).add(itemID);
}

int menu::MenuStatusInfo::getPlayerItemCommandFlag(int activeChara, int activeItem)
{
    int flag = 0;
    if (isAbleToEqip(activeChara, activeItem) == true) {
        flag |= 1;
    }
    if (ableToShow() == true) {
        flag |= 2;
    }
    return flag;
}

int menu::MenuStatusInfo::isPlayerEquipItem(int activeChara, int itemID)
{
    return getHaveStatusInfo(activeChara).haveEquipment_.isEquipment(itemID);
}

bool menu::MenuStatusInfo::isPlayerEquipItemIndex(int activeChara, int activeItem)
{
    return getHaveItem(activeChara).isEquipment(activeItem);
}

bool menu::MenuStatusInfo::isPlayerEquipEnable(int activeChara, int itemID)
{
    return getHaveStatusInfo(activeChara).isEquipEnable(itemID);
}

int menu::MenuStatusInfo::getPlayerEquipItemID(int activeChara, ItemType type)
{
    return getHaveItem(activeChara).getEquipmentItem(type, 0);
}

bool menu::MenuStatusInfo::isAbleToEqip(int activeChara, int activeItem)
{
    return isPlayerEquipEnable(activeChara, getPlayerItemID(activeChara, activeItem));
}

menu::MenuStatusInfo::EQUIP_RESULT menu::MenuStatusInfo::setEquipItem(int activeChara, int activeItem, ItemType type)
{
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    int itemID = getPlayerItemID(activeChara, activeItem);
    ItemType itemType = status::UseItem::getEquipItemType(itemID);
    if (info.isEquipEnable(itemID) == true && itemType == type) {
        if (isPlayerEquipItem(activeChara, itemID) == 0) {
            info.setEquipment(activeItem);
            return EQUIP_SUCCESS;
        }
        return EQUIP_ALREADY;
    }
    return EQUIP_FAILED;
}

void menu::MenuStatusInfo::resetEquipItem(int activeChara, ItemType type)
{
    getHaveStatusInfo(activeChara).resetEquipment(type);
}

int menu::MenuStatusInfo::getChangeEquipStatus(int activeChara, int itemID, bool cool)
{
    if (isPlayerEquipEnable(activeChara, itemID) == false) {
        return 0;
    }
    int value = 0;
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    if (cool == true) {
        return info.getChangeCool(itemID);
    }
    switch (status::UseItem::getEquipType(itemID)) {
    case 2:
        value = info.getChangeStrength(itemID);
        break;
    case 0:
        value = info.getChangeAttack(itemID);
        break;
    case 1:
        value = info.getChangeDefence(itemID);
        break;
    case 3:
        value = info.getChangeAgility(itemID);
        break;
    case 4:
        value = info.getChangeWisdom(itemID);
        break;
    }
    return value;
}

int menu::MenuStatusInfo::getResetChangeEquipStatus(int activeChara, int itemID, bool cool)
{
    int value = 0;
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    switch (status::UseItem::getEquipType(itemID)) {
    case 2:
        value = info.getStrength(value);
        break;
    case 0:
        value = info.getAttack(value);
        break;
    case 1:
        value = info.getDefence(value);
        break;
    case 3:
        value = info.getAgility(value);
        break;
    case 4:
        value = info.getWisdom(value);
        break;
    }
    if (cool == true) {
        value = info.getCool(0);
    }
    if (isPlayerEquipEnable(activeChara, itemID) == true) {
        if (cool == true) {
            value -= status::UseItem::getEquipValueCool(itemID);
        } else if (itemID == 0xbd) {
            value /= 2;
        } else {
            value -= status::UseItem::getEquipValue(itemID);
        }
        value = dss::max<int>(value, 0);
    }
    return value;
}

bool menu::MenuStatusInfo::isPlayerActionEnable(int activeChara)
{
    if (getHaveAction(activeChara).getCountAll() != 0) {
        return true;
    }
    return false;
}

int menu::MenuStatusInfo::getPlayerActionCount(int activeChara, USE_MAGIC_TYPE type)
{
    status::HaveAction& action = getHaveAction(activeChara);
    int count = 0;
    switch (type) {
    case USE_ALL:
        count = action.getCountAll();
        break;
    case USE_TOWN:
        count = action.getNormalCount();
        break;
    case USE_BATTLE:
        count = action.getBattleCount();
        break;
    }
    return count;
}

int menu::MenuStatusInfo::getPlayerActionMaxPage(int activeChara, USE_MAGIC_TYPE type)
{
    return (getPlayerActionCount(activeChara, type) - 1) / 24 + 1;
}

int menu::MenuStatusInfo::getPlayerActionID(int activeChara, int activeAction, USE_MAGIC_TYPE type)
{
    status::HaveAction& action = getHaveAction(activeChara);
    switch (type) {
    case USE_ALL:
        return action.getActionAll(activeAction);
    case USE_TOWN:
        return action.getTownAction(activeAction);
    case USE_BATTLE:
        return action.getBattleAction(activeAction);
    }
    return 0;
}

int menu::MenuStatusInfo::getPlayerActionIndex(int activeChara, int actionID, USE_MAGIC_TYPE type)
{
    int count = getPlayerActionCount(activeChara, type);
    for (int i = 0; i < count; i++) {
        if (actionID == getPlayerActionID(activeChara, i, type)) {
            return i;
        }
    }
    return -1;
}

int menu::MenuStatusInfo::getFukuroItemCount()
{
    return getHaveItemSack().getCount();
}

int menu::MenuStatusInfo::getFukuroItemCount(int activeItem)
{
    return getHaveItemSack().getItemCount(activeItem);
}

int menu::MenuStatusInfo::getFukuroMaxPage()
{
    return (getFukuroItemCount() - 1) / 6 + 1;
}

int menu::MenuStatusInfo::getFukuroItemID(int activeItem, int page)
{
    int index = activeItem;
    if (page != 0) {
        index = getFukuroItemIndexToAll(activeItem, page);
    }
    return getHaveItemSack().getItem(index);
}

int menu::MenuStatusInfo::getFukuroItemIndexToAll(int activeItem, int page)
{
    int count = getFukuroItemCount();
    return activeItem + page * 6;
}

int menu::MenuStatusInfo::getFukuroItemCountInPage(int page)
{
    int maxPage = getFukuroMaxPage();
    return dss::max<int>(dss::min<int>(getFukuroItemCount() - page * 6, 6), 0);
}

int menu::MenuStatusInfo::getFukuroItemCommandFlag()
{
    int flag = 0;
    if (ableToShow() == true) {
        flag |= 2;
    }
    return flag;
}

void menu::MenuStatusInfo::throwFukuroItem(int activeItem, int page)
{
    getHaveItemSack().execThrow(getFukuroItemIndexToAll(activeItem, page));
}

void menu::MenuStatusInfo::throwFukuroItemForID(int itemID)
{
    int count = getFukuroItemCount();
    for (int i = 0; i < count; i++) {
        if (itemID == getFukuroItemID(i, 0)) {
            throwFukuroItem(i, 0);
            return;
        }
    }
}

void menu::MenuStatusInfo::addFukuroItem(int itemID, int count)
{
    getHaveItemSack().add(itemID, count);
}

int menu::MenuStatusInfo::isFukuroHaveItem(int itemID)
{
    int itemCount = 0;
    if (getHaveItemSack().isItem(itemID) == true) {
        int count = getFukuroItemCount();
        for (int i = 0; i < count; i++) {
            if (itemID == getFukuroItemID(i, 0)) {
                itemCount = getFukuroItemCount(i);
                break;
            }
        }
    }
    return itemCount;
}

void menu::MenuStatusInfo::setFukuroName(char* name)
{
    getHaveItemSack().setNameString(name);
}

char* menu::MenuStatusInfo::getFukuroName()
{
    return getHaveItemSack().name_;
}

status::HaveItemSack& menu::MenuStatusInfo::getHaveItemSack()
{
    return status::g_Party.haveItemSack_;
}

void menu::MenuStatusInfo::changeItemPlayertoPlayer(int activeChara0, int activeItem0, int activeChara1, int activeItem1)
{
    status::HaveStatusInfo& info0 = getHaveStatusInfo(activeChara0);
    status::HaveStatusInfo& info1 = getHaveStatusInfo(activeChara1);
    status::UseItem::give2(info0, activeItem0, info1, activeItem1);
    info0.haveItem_.sortEquipment();
    info1.haveItem_.sortEquipment();
}

void menu::MenuStatusInfo::changeItemPlayertoSack(int activeChara, int activeItem)
{
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    status::UseItem::give2(info, activeItem, getHaveItemSack(), -1);
}

void menu::MenuStatusInfo::changeItemSacktoPlayer(int activeItem, int activeChara, int activeItem1)
{
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    status::UseItem::give2(getHaveItemSack(), activeItem, info, activeItem1);
    info.haveItem_.sortEquipment();
}

void menu::MenuStatusInfo::useItem(status::UseActionParam& param, int activeChara, int target, int activeItem, int itemID, int sack)
{
    int count = 1;
    SelectCommand command = SelectUseItem;
    param.clear();
    status::UseActionMessage::execMessageEnable_ = execMessageEnable_;
    status::UseActionMessage::resultMessageEnable_ = resultMessageEnable_;
    param.unknown10C_ = activeItem;
    if (sack == true) {
        param.useBaseHaveItem_ = &getHaveItemSack();
        command = (SelectCommand)4;
    }
    param.actorCharacterStatus_ = &getPlayerStatus(activeChara);
    getPlayerStatus(activeChara).setActionCommand(command, activeItem, status::UseItem::getUseAction(itemID), itemID);
    if (target == -1) {
        if (status::UseAction::getUseArea(status::UseItem::getUseAction(itemID)) == 0) {
            param.setTargetCharacterStatus(0, &getPlayerStatus(getLeadPc()));
        } else {
            ACCESS_MODE mode = getMode();
            setMode(BATTLE_MODE);
            count = 0;
            int partyCount = getPartyCount(COUNT_ALL);
            for (int i = 0; i < partyCount; i++) {
                if (isPlayerCondition(i, CONDITION_DEATH) == false) {
                    param.setTargetCharacterStatus(count, &getPlayerStatus(i));
                    count++;
                }
            }
            setMode(mode);
        }
    } else {
        param.setTargetCharacterStatus(0, &getPlayerStatus(target));
    }
    param.targetCount_ = count;
    action::NormalActionFlowManager::getSingleton()->setup(&param);
    execMessageEnable_ = 1;
    resultMessageEnable_ = 1;
    if (param.actionIndex_ == 0x15b && status::ActionCheckEnable::checkTSUUJOUSHIYOU_SEKAIJUNOSHIZUKU_347(&param)) {
        action::NormalMessage::setOpenMenuOnce(true);
    }
}

void menu::MenuStatusInfo::useMagic(status::UseActionParam& param, int activeChara, int target, int activeAction, int actionID)
{
    int count = 1;
    param.clear();
    status::UseActionMessage::execMessageEnable_ = execMessageEnable_;
    status::UseActionMessage::resultMessageEnable_ = resultMessageEnable_;
    param.unknown10C_ = activeAction;
    param.actorCharacterStatus_ = &getPlayerStatus(activeChara);
    getPlayerStatus(activeChara).setActionCommand(SelectUseAction, activeAction, actionID, 0);
    if (target == -1) {
        if (status::UseAction::getUseArea(actionID) == 0) {
            param.setTargetCharacterStatus(0, &getPlayerStatus(getLeadPc()));
        } else {
            ACCESS_MODE mode = getMode();
            setMode(BATTLE_MODE);
            int partyCount = getPartyCount(COUNT_ALL);
            count = 0;
            for (int i = 0; i < partyCount; i++) {
                if (isPlayerCondition(i, CONDITION_DEATH) == false) {
                    param.setTargetCharacterStatus(count, &getPlayerStatus(i));
                    count++;
                }
            }
            setMode(mode);
        }
    } else {
        param.setTargetCharacterStatus(0, &getPlayerStatus(target));
    }
    param.targetCount_ = count;
    action::NormalActionFlowManager::getSingleton()->setup(&param);
    execMessageEnable_ = 1;
    resultMessageEnable_ = 1;
    if (param.actionIndex_ == 0xae && status::ActionCheckEnable::checkTUJOJUMON_BEHOMARAA_174(&param)) {
        action::NormalMessage::setOpenMenuOnce(true);
    }
    if (param.actionIndex_ == 0xaf && status::ActionCheckEnable::checkTUJOJUMON_BEHOMAZUN_175(&param)) {
        action::NormalMessage::setOpenMenuOnce(true);
    }
}

void menu::MenuStatusInfo::sortPlayerItem(int activeChara)
{
    status::HaveStatusInfo& info = getHaveStatusInfo(activeChara);
    getHaveItemSack().sortOutItem(info.haveItem_);
}

void menu::MenuStatusInfo::sortFukuroItem()
{
    status::HaveItemSack& sack = getHaveItemSack();
    sack.sortOutSack((status::HaveItemSack::SortType)g_Option.getSackSort());
}

status::HaveStatusInfo& menu::MenuStatusInfo::getHaveStatusInfo(int activeChara)
{
    if (status::g_MenuStatusWork.ruidaMode_ != 0) {
        activeChara = 0;
    }
    return getPlayerStatus(activeChara).haveStatusInfo_;
}

status::PlayerData& menu::MenuStatusInfo::getPlayerData(int activeChara)
{
    int ctrl = 1;
    switch (status::g_MenuStatusWork.ruidaMode_) {
    case 0:
        ctrl = getPlayerIndex(activeChara);
        break;
    case 1:
        ctrl = status::PlayerDataAll::getPlayerCtrlInRuida(activeChara);
        break;
    }
    return status::PlayerDataAll::playerData_[ctrl];
}

status::PlayerStatus& menu::MenuStatusInfo::getPlayerStatus(int activeChara)
{
    return status::g_Party.getPlayerStatus(activeChara);
}

status::HaveAction& menu::MenuStatusInfo::getHaveAction(int activeChara)
{
    switch (status::g_MenuStatusWork.ruidaMode_) {
    case 0:
        return getHaveStatusInfo(activeChara).haveAction_;
    case 1:
        return getPlayerData(activeChara).haveAction_;
    }
    return getHaveStatusInfo(0).haveAction_;
}

status::HaveItem& menu::MenuStatusInfo::getHaveItem(int activeChara)
{
    switch (status::g_MenuStatusWork.ruidaMode_) {
    case 0:
        return getHaveStatusInfo(activeChara).haveItem_;
    case 1:
        return getPlayerData(activeChara).haveItem_;
    }
    return getHaveStatusInfo(0).haveItem_;
}

