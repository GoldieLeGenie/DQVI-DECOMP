#pragma ipa file
#include "ov018/menu/BattleMenu.hpp"
#include "ov018/menu/BattleMenuDraw.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"

using menu::MenuStatusInfo;
using menu::MenuDataCommon;

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }
inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }
inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline int status::HaveStatus::getPlayerIndex() const { return playerIndex_; }
inline int status::HaveStatusInfo::getPlayerIndex() const { return haveStatus_.getPlayerIndex(); }
inline int status::HaveStatus::getCommand() const { return command_; }
inline int status::HaveStatusInfo::getCommandType() const { return haveStatus_.getCommand(); }
inline int status::HaveStatus::getLevel() const { return level_; }
inline bool status::HaveStatus::isFriendMonster() const { return playerType_ == TYPE_FRIENDMONSTER; }
inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}
inline int status::MonsterStatus::getMonsterGroup() { return characterGroup_; }
inline int status::MonsterStatus::getMonsterIndex() { return characterIndex_; }
inline int status::MonsterStatus::getMosyasIndex() { return mosyasIndex_; }

BattleMenuPlayerControl BattleMenuPlayerControl::m_singleton;

THUMB BattleMenuPlayerControl* BattleMenuPlayerControl::getSingleton()
{
    return &m_singleton;
}

THUMB int BattleMenuPlayerControl::getPlayerItemId()
{
    return MenuStatusInfo::getPlayerItemID(activeChara_, activeItem_);
}

THUMB void BattleMenuPlayerControl::clear()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    activeChara_ = -1;
    activeItem_ = -1;
    activeMagic_ = -1;
    targetChara_ = -1;
    for (int i = 0; i < 4; i++) {
        historyData_[i].secondHistory = -1;
        historyData_[i].firstHistory = -1;
        statusData_[i].hp = 0;
        statusData_[i].mp = 0;
        statusData_[i].Lv = 1;
        statusData_[i].color = 0;
        statusData_[i].condition = 0;
        historyData_[i].item = 0;
        statusData_[i].conditionFlag = 0;
        historyData_[i].special = 0;
        historyData_[i].index = 0;
    }
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < partyCount; i++) {
        setTacticsHistory(i);
        flashStatus(i);
        checkSpecialFlag(i);
        historyData_[i].index = MenuStatusInfo::getPlayerIndex(i);
    }
}

THUMB void BattleMenuPlayerControl::allClear()
{
    clear();
}

THUMB bool BattleMenuPlayerControl::makePlayerHistory()
{
    int playerNum = activeChara_;
    if (playerNum < 0 || playerNum >= MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT)) {
        return false;
    }
    int oldFirstHistory = historyData_[playerNum].firstHistory;
    int oldSecondHistory = historyData_[playerNum].secondHistory;
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(playerNum);
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(playerNum);
    historyData_[playerNum].index = statusInfo.getPlayerIndex();
    if (statusInfo.getCommandType() == COMMAND_DEBUG) {
        historyData_[playerNum].secondHistory = -1;
        historyData_[playerNum].firstHistory = -1;
        return false;
    }
    switch (player.getSelectCommand()) {
    case NoSelect:
        MenuStatusInfo::getPlayerIndex(playerNum);
        setTacticsHistory(playerNum);
        break;
    case SelectAttack:
        setAttackHistory();
        break;
    case SelectDefence:
        setDefenceHistory();
        break;
    case SelectUseAction:
        setMagicHistory();
        break;
    case SelectUseItem:
        setItemHistory();
        break;
    }
    if (oldFirstHistory == historyData_[playerNum].firstHistory && oldSecondHistory == historyData_[playerNum].secondHistory) {
        return false;
    }
    return true;
}

THUMB bool BattleMenuPlayerControl::resetPlayerHistory(int playerNum)
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(playerNum);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(playerNum);
    int oldFirstHistory = historyData_[playerNum].firstHistory;
    int oldSecondHistory = historyData_[playerNum].secondHistory;
    bool redrawFlag = false;
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (historyData_[playerNum].index != MenuStatusInfo::getPlayerIndex(playerNum) && changeHistory()) {
        redrawFlag = true;
    }
    if (!MenuStatusInfo::isPlayerClever(playerNum)) {
        return false;
    }
    MenuStatusInfo::getPlayerIndex(playerNum);
    if (!statusInfo.getHaveStatus().isPlayer() || statusInfo.getCommandType() == COMMAND_DEBUG) {
        historyData_[playerNum].secondHistory = -1;
        historyData_[playerNum].firstHistory = -1;
        if (oldFirstHistory == historyData_[playerNum].firstHistory && oldSecondHistory == historyData_[playerNum].secondHistory) {
            return redrawFlag;
        }
        return true;
    }
    if (statusInfo.getCommandType() != COMMAND_MEIREISASERO) {
        setTacticsHistory(playerNum);
        if (oldFirstHistory == historyData_[playerNum].firstHistory && oldSecondHistory == historyData_[playerNum].secondHistory) {
            return redrawFlag;
        }
        return true;
    }
    switch (player.getSelectCommand()) {
    case NoSelect:
        setTacticsHistory(playerNum);
        break;
    case SelectAttack: {
        unsigned char* tmp;
        int monsterGroup = player.selectedGroup_;
        int monsterIndex = status::g_Monster.getMonsterIndexInGroup(monsterGroup);
        tmp = mosyasA;
        if (monsterGroup > 1) {
            tmp = mosyasB;
        }
        if (monsterIndex != -1) {
            historyData_[playerNum].secondHistory = monsterIndex + 0x60000000;
            historyData_[playerNum].firstHistory = 0xf51e5;
            status::MonsterStatus& enemy = status::g_Monster.getMonsterInGroup(monsterGroup, 0);
            if (enemy.getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
                TextAPI::getPlayerNamePlateTextImitation((char*)tmp, enemy.getMosyasIndex(), 1);
                historyData_[playerNum].secondHistory = (int)tmp;
            }
        }
        break;
    }
    case SelectDefence:
        historyData_[playerNum].secondHistory = -1;
        historyData_[playerNum].firstHistory = 0xf51e8;
        break;
    case SelectUseAction: {
        int magic = MenuStatusInfo::getPlayerActionID(playerNum, player.selectIndex_, MenuStatusInfo::USE_BATTLE);
        historyData_[playerNum].secondHistory = magic + 0x70000000;
        historyData_[playerNum].firstHistory = 0xf51e6;
        if (historyData_[playerNum].special) {
            historyData_[playerNum].firstHistory = 0xf51e6;
        }
        if (magic == 0) {
            setTacticsHistory(playerNum);
        }
        break;
    }
    case SelectUseItem:
        if (player.selectItemIndex_ != 0) {
            historyData_[playerNum].secondHistory = player.selectItemIndex_ + 0x40000000;
            historyData_[playerNum].firstHistory = 0xf51e7;
        }
        else {
            setTacticsHistory(playerNum);
        }
        break;
    }
    if (oldFirstHistory == historyData_[playerNum].firstHistory && oldSecondHistory == historyData_[playerNum].secondHistory) {
        return redrawFlag;
    }
    return true;
}

THUMB void BattleMenuPlayerControl::setTacticsHistory(int playerNum)
{
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(playerNum);
    int playerID = statusInfo.getHaveStatus().getPlayerIndex();
    historyData_[playerNum].secondHistory = -1;
    historyData_[playerNum].firstHistory = -1;
    historyData_[playerNum].firstHistory = MenuDataCommon::getTacticsName(statusInfo.getCommandType());
    if (playerID == 1 || !statusInfo.getHaveStatus().isPlayer()) {
        historyData_[playerNum].firstHistory = -1;
    }
}

THUMB void BattleMenuPlayerControl::setAttackHistory()
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(activeChara_);
    unsigned char* tmp;
    MenuStatusInfo::getHaveStatusInfo(activeChara_);
    int monsterGroup = player.selectedGroup_;
    if (monsterGroup < 0) {
        status::MonsterStatus& enemy = status::g_Monster.getMonsterInGroup(targetChara_, 0);
        historyData_[activeChara_].secondHistory = enemy.getMonsterIndex() + 0x60000000;
        historyData_[activeChara_].firstHistory = 0xf51e5;
        if (enemy.getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::getPlayerNamePlateTextImitation((char*)mosyas, enemy.getMosyasIndex(), 1);
            historyData_[activeChara_].secondHistory = (int)mosyas;
        }
        return;
    }
    int monsterIndex = status::g_Monster.getMonsterIndexInGroup(monsterGroup);
    tmp = mosyasA;
    if (monsterGroup > 1) {
        tmp = mosyasB;
    }
    if (monsterIndex != -1) {
        historyData_[activeChara_].secondHistory = monsterIndex + 0x60000000;
        historyData_[activeChara_].firstHistory = 0xf51e5;
        status::MonsterStatus& enemy = status::g_Monster.getMonsterInGroup(monsterGroup, 0);
        if (enemy.getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOSYASU)) {
            TextAPI::getPlayerNamePlateTextImitation((char*)tmp, enemy.getMosyasIndex(), 1);
            historyData_[activeChara_].secondHistory = (int)tmp;
        }
    }
}

THUMB void BattleMenuPlayerControl::setDefenceHistory()
{
    historyData_[activeChara_].secondHistory = -1;
    historyData_[activeChara_].firstHistory = 0xf51e8;
}

THUMB void BattleMenuPlayerControl::setItemHistory()
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(activeChara_);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(activeChara_);
    int item = player.selectItemIndex_;
    if (item < 0) {
        historyData_[activeChara_].secondHistory = statusInfo.haveItem_.getItem(activeItem_) + 0x40000000;
        historyData_[activeChara_].firstHistory = 0xf51e7;
    }
    else {
        historyData_[activeChara_].secondHistory = item + 0x40000000;
        historyData_[activeChara_].firstHistory = 0xf51e7;
    }
    historyData_[activeChara_].item = historyData_[activeChara_].secondHistory;
}

THUMB void BattleMenuPlayerControl::setMagicHistory()
{
    status::PlayerStatus& player = MenuStatusInfo::getPlayerStatus(activeChara_);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(activeChara_);
    int magic = player.selectIndex_;
    int magicNum = activeMagic_;
    if (magic <= 0) {
        historyData_[activeChara_].secondHistory = statusInfo.haveAction_.getAction(magicNum) + 0x70000000;
        historyData_[activeChara_].firstHistory = 0xf51e6;
        if (statusInfo.haveAction_.getAction(magicNum) == 0) {
            setTacticsHistory(activeChara_);
        }
        return;
    }
    historyData_[activeChara_].secondHistory = statusInfo.haveAction_.getAction(magic) + 0x70000000;
    historyData_[activeChara_].firstHistory = 0xf51e6;
}

THUMB bool BattleMenuPlayerControl::flashStatus(int memberNum)
{
    bool reDraw = false;
    MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    if (flashHP(memberNum)) {
        reDraw = true;
    }
    if (flashMP(memberNum)) {
        reDraw = true;
    }
    if (flashCondition(memberNum)) {
        reDraw = true;
    }
    if (flashHPColor(memberNum)) {
        reDraw = true;
    }
    statusData_[memberNum].Lv = statusInfo.getHaveStatus().getLevel();
    return reDraw;
}

THUMB bool BattleMenuPlayerControl::flashHP(int memberNum)
{
    MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    short oldHP = statusData_[memberNum].hp;
    statusData_[memberNum].hp = statusInfo.getHp();
    if (oldHP != statusData_[memberNum].hp) {
        return true;
    }
    return false;
}

THUMB bool BattleMenuPlayerControl::flashMP(int memberNum)
{
    MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    short oldMP = statusData_[memberNum].mp;
    statusData_[memberNum].mp = statusInfo.getMp();
    if (oldMP != statusData_[memberNum].mp) {
        return true;
    }
    return false;
}

THUMB bool BattleMenuPlayerControl::flashHPColor(int memberNum)
{
    MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    short oldColor = statusData_[memberNum].color;
    statusData_[memberNum].color = BattleDrawParts_getStatusColor(statusInfo);
    if (oldColor != statusData_[memberNum].color) {
        return true;
    }
    return false;
}

THUMB bool BattleMenuPlayerControl::flashCondition(int memberNum)
{
    MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    int oldCondition_ = statusData_[memberNum].condition;
    const int statusList[7] = {
        dq6::level::ActionParam::ACTIONTYPE_DOKU,
        dq6::level::ActionParam::ACTIONTYPE_MAHOTON,
        dq6::level::ActionParam::ACTIONTYPE_MANUSA,
        dq6::level::ActionParam::ACTIONTYPE_MOUDOKU,
        dq6::level::ActionParam::ACTIONTYPE_KONRAN,
        dq6::level::ActionParam::ACTIONTYPE_NEMURI,
        dq6::level::ActionParam::ACTIONTYPE_MAHI,
    };
    const int conditionName[8] = {
        0xf5207, 0xf5209, 0xf5208, 0xf520a, 0xf5206, 0xf5205, 0xf5204, 0,
    };
    const int conditionNameFemale[8] = {
        0xf5211, 0xf5213, 0xf5212, 0xf5214, 0xf5210, 0xf520f, 0xf520e, 0,
    };
    const int* condition = conditionName;
    int sex = UserExtractWordHook::getPlayerSex(statusInfo.getHaveStatus().playerIndex_);
    if (sex == 1) {
        condition = conditionNameFemale;
    }
    statusData_[memberNum].condition = 0xf51f6;
    statusData_[memberNum].conditionFlag = 0;
    for (int i = 0; conditionName[i] != 0; i++) {
        if (isFlashCondition(memberNum, statusList[i])) {
            if (statusList[i] == dq6::level::ActionParam::ACTIONTYPE_MAHOTON) {
                if (statusInfo.getMpMax() > 0) {
                    statusData_[memberNum].conditionFlag = 1;
                    statusData_[memberNum].condition = condition[i];
                }
            }
            else {
                statusData_[memberNum].conditionFlag = 1;
                statusData_[memberNum].condition = condition[i];
            }
        }
    }
    if (statusData_[memberNum].conditionFlag == 0 && MenuStatusInfo::isPlayerCondition(memberNum, MenuStatusInfo::CONDITION_ITEM_SPELL)) {
        statusData_[memberNum].conditionFlag = 1;
        statusData_[memberNum].condition = 0xf520b;
        if (sex == 1) {
            statusData_[memberNum].condition = 0xf5215;
        }
    }
    if (statusData_[memberNum].hp == 0) {
        statusData_[memberNum].conditionFlag = 1;
        statusData_[memberNum].condition = 0xf5203;
        if (sex == 1) {
            statusData_[memberNum].condition = 0xf520d;
        }
    }
    if (oldCondition_ != statusData_[memberNum].condition) {
        return true;
    }
    return false;
}

THUMB int BattleMenuPlayerControl::isFlashCondition(int memberNum, int actionType)
{
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(memberNum);
    switch (actionType) {
    case dq6::level::ActionParam::ACTIONTYPE_MANUSA:
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MANUSA);
    case dq6::level::ActionParam::ACTIONTYPE_MAHOTON: {
        int result = statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOTON);
        if (result) {
            return statusInfo.getHaveStatus().getMpMax() != 0;
        }
        return result;
    }
    case dq6::level::ActionParam::ACTIONTYPE_NEMURI:
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI);
    case dq6::level::ActionParam::ACTIONTYPE_KONRAN: {
        bool result = statusInfo.getStatusChange().isRelease(dq6::level::ActionParam::ACTIONTYPE_KONRAN);
        if (result) {
            return result;
        }
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN);
    }
    case dq6::level::ActionParam::ACTIONTYPE_MAHI:
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI);
    case dq6::level::ActionParam::ACTIONTYPE_DOKU:
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU);
    case dq6::level::ActionParam::ACTIONTYPE_MOUDOKU:
        return statusInfo.getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU);
    }
    return false;
}

THUMB int BattleMenuPlayerControl::getTargetGroup()
{
    int group = historyData_[activeChara_].monster;
    int monsterCount = status::g_Monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (group == status::g_Monster.getMonsterStatus(i).getMonsterGroup() && status::g_Monster.getMonsterStatus(i).isBattleEnable()) {
            return group;
        }
    }
    return 0;
}

THUMB void BattleMenuPlayerControl::setTargetGroup(int monsterNum)
{
    historyData_[activeChara_].monster = monsterNum;
}

THUMB void BattleMenuPlayerControl::resetTargetGroup()
{
    for (int i = 0; i < 4; i++) {
        historyData_[i].monster = 0;
    }
}

THUMB void BattleMenuPlayerControl::resetPlayerCommand()
{
    MenuStatusInfo::setMode(MenuStatusInfo::NORMAL_MODE);
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        MenuStatusInfo::getPlayerStatus(i).clearSelectCommand();
    }
}

THUMB void BattleMenuPlayerControl::setMagicPosition(int pos)
{
    MenuStatusInfo::getHaveStatusInfo(activeChara_).haveStatus_.actionCursorIndex_ = pos;
}

THUMB int BattleMenuPlayerControl::getMagicPosition()
{
    return MenuStatusInfo::getHaveStatusInfo(activeChara_).haveStatus_.actionCursorIndex_;
}

THUMB void BattleMenuPlayerControl::checkSpecialFlag(int playerNum)
{
    historyData_[playerNum].special = MenuStatusInfo::getHaveStatusInfo(playerNum).getHaveStatus().isFriendMonster();
}

THUMB bool BattleMenuPlayerControl::changeHistory()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    bool redrawFlag = false;
    int memberCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int from = 0; from < memberCount; from++) {
        int fromID = MenuStatusInfo::getPlayerIndex(from);
        if (fromID != historyData_[from].index) {
            for (int to = 0; to < 4; to++) {
                if (fromID == historyData_[to].index) {
                    BATTLEMENU_HISTORY regHistory = historyData_[from];
                    historyData_[from] = historyData_[to];
                    historyData_[to] = regHistory;
                    redrawFlag = true;
                }
            }
        }
    }
    return redrawFlag;
}
