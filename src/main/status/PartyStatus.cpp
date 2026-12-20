#pragma ipa file
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#pragma always_inline off

THUMB status::PartyStatus::PartyStatus()
{
    initialize();
}

THUMB status::PartyStatus::~PartyStatus()
{
}

THUMB void status::PartyStatus::initialize()
{
    partyStatusData_.clear();
    accessFlag_.clear();
}

THUMB void status::PartyStatus::add(int index)
{
    if (index == 0) {
        return;
    }
    if (partyStatusData_.add(index) != -1) {
        return;
    }
}

THUMB void status::PartyStatus::del(int ctrlIndex)
{
    partyStatusData_.del(ctrlIndex);
}

THUMB void status::PartyStatus::clear()
{
    while (true) {
        int count = partyStatusData_.getCount();
        if (count == 0) {
            break;
        }
        del(0);
    }
    accessFlag_.clear();
}

THUMB void status::PartyStatus::store()
{
    int count = partyStatusData_.getCount();
    for (int i = 0; i < count; i++) {
        partyStatusData_.store(i);
    }
}

THUMB void status::PartyStatus::reorder(int a, int b, int c, int d)
{
    partyStatusData_.reorder(a, b, c, d);
}

THUMB int status::PartyStatus::getPlayerIndex(int index)
{
    return getPlayerStatus(index).haveStatusInfo_.haveStatus_.playerIndex_;
}

THUMB status::PlayerStatus& status::PartyStatus::getPlayerStatus(int index)
{
    return partyStatusData_.getPlayerStatusForCtrl(party_[index]);
}

THUMB status::PlayerStatus& status::PartyStatus::getPlayerStatusForPlayerIndex(int playerIndex)
{
    for (int i = 0; i < partyCount_; i++) {
        if (playerIndex == partyStatusData_.getPlayerStatusForCtrl(party_[i]).haveStatusInfo_.haveStatus_.playerIndex_) {
            return partyStatusData_.getPlayerStatusForCtrl(party_[i]);
        }
    }
    return partyStatusData_.getPlayerStatusForCtrl(0);
}

THUMB bool status::PartyStatus::isInsideCarriage(int index)
{
    if (partyStatusData_.isCarriageIn(party_[index]) != false) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatus::isOutsideCarriage(int index)
{
    if (partyStatusData_.isCarriageOut(party_[index]) != false) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatus::isInsideCarriageForPlayerIndex(int playerIndex)
{
    g_Party.setBattleMode();
    int i = 0;
    int count = g_Party.getCount();
    for (; i < count; i++) {
        if (!g_Party.isOutsideCarriage(i) && playerIndex == g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            return true;
        }
    }
    return false;
}

THUMB int status::PartyStatus::getSortIndex(int playerIndex)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (playerIndex == getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            return i;
        }
    }
    return -1;
}

THUMB void status::PartyStatus::setNormalMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_NORMAL_NPC);
    setParty();
}

THUMB bool status::PartyStatus::isNormalMode()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_NORMAL_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setPlayerMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER);
    setParty();
}

THUMB bool status::PartyStatus::isPlayerMode()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (accessFlag_.check(FLAG_NORMAL_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC);
    setParty();
}

THUMB bool status::PartyStatus::isBattleMode()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleModeCarriageInOut()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_CARRIAGE_IN_OUT);
    setParty();
}

THUMB bool status::PartyStatus::isBattleModeCarriageInOut()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_CARRIAGE_IN_OUT)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleModeCarriageInOutWithNpc()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_CARRIAGE_IN_OUT_WITH_NPC);
    setParty();
}

THUMB bool status::PartyStatus::isBattleModeCarriageInOutWithNpc()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_CARRIAGE_IN_OUT_WITH_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleModeCarriageOutside()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_CARRIAGE_OUTSIDE);
    setParty();
}

THUMB bool status::PartyStatus::isBattleModeCarriageOutside()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_CARRIAGE_OUTSIDE)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleModeWithCarriage()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_BATTLE_NPC_CARRIAGE);
    setParty();
}

THUMB bool status::PartyStatus::isBattleModeWithCarriage()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC_CARRIAGE)) {
        return false;
    }
    if (accessFlag_.check(FLAG_NORMAL_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setBattleModeAndCarriage()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_PLAYER | FLAG_BATTLE_NPC | FLAG_BATTLE_NPC_IN_CARRIAGE);
    setParty();
}

THUMB bool status::PartyStatus::isBattleModeAndCarriage()
{
    if (!accessFlag_.check(FLAG_PLAYER)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC)) {
        return false;
    }
    if (!accessFlag_.check(FLAG_BATTLE_NPC_IN_CARRIAGE)) {
        return false;
    }
    if (accessFlag_.check(FLAG_NORMAL_NPC)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setDisplayMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_DISPLAY);
    setParty();
}

THUMB bool status::PartyStatus::isDisplayMode()
{
    if (accessFlag_.check(FLAG_DISPLAY)) {
        return true;
    }
    return false;
}

THUMB void status::PartyStatus::setMemberShiftMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_MEMBER_SHIFT);
    setParty();
}

THUMB bool status::PartyStatus::isMemberShiftMode()
{
    if (!accessFlag_.check(FLAG_MEMBER_SHIFT)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setAllPlayerMode()
{
    accessFlag_.clear();
    accessFlag_.set(FLAG_ALL_PLAYER);
    setParty();
}

THUMB bool status::PartyStatus::isAllPlayerMode()
{
    if (!accessFlag_.check(FLAG_ALL_PLAYER)) {
        return false;
    }
    return true;
}

THUMB void status::PartyStatus::setAccessMode(unsigned int mode)
{
    accessFlag_.clear();
    accessFlag_.set(mode);
    setParty();
}

THUMB unsigned int status::PartyStatus::getAccessMode()
{
    return accessFlag_.flag_;
}

THUMB void status::PartyStatus::setParty()
{
    for (int i = 0; i < 10; i++) {
        party_[i] = -1;
    }
    bool ret = setPartyMemberShiftMode();
    if (!ret) {
        ret = setPartyDisplayMode();
    }
    if (!ret) {
        ret = setPartyNormalMode();
    }
    if (!ret) {
        ret = setPartyBattleModeWithCarriage();
    }
    if (!ret) {
        ret = setPartyBattleModeAndCarriage();
    }
    if (!ret) {
        ret = setPartyBattleModeCarriageOutside();
    }
    if (!ret) {
        ret = setPartyBattleModeCarriageInOut();
    }
    if (!ret) {
        ret = setPartyBattleModeCarriageInOutWithNpc();
    }
    if (!ret) {
        ret = setPartyBattleMode();
    }
    if (!ret) {
        ret = setPartyPlayerMode();
    }
    if (!ret) {
        setPartyAllPlayerMode();
    }
    partyCount_ = 0;
    for (int i = 0; i < 10; i++) {
        if (party_[i] != -1) {
            partyCount_++;
        }
    }
    g_PartyChanged = true;
}

THUMB bool status::PartyStatus::setPartyPlayerMode()
{
    if (!isPlayerMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && partyStatusData_.isPlayer(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && partyStatusData_.isPlayer(ctrl)) {
                party_[index++] = ctrl;
            }
        }
    }
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleMode()
{
    if (!isBattleMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleModeCarriageInOut()
{
    if (!isBattleModeCarriageInOut()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    count = partyStatusData_.getCallbackCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getCallbackOrder(i);
        if (ctrl != -1 && partyStatusData_.isCallbackMonster(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleModeCarriageInOutWithNpc()
{
    if (!isBattleModeCarriageInOutWithNpc()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    count = partyStatusData_.getBackCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getBacksideOrder(i);
        if (ctrl != -1 && partyStatusData_.isNormalNpc(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    count = partyStatusData_.getCallbackCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getCallbackOrder(i);
        if (ctrl != -1 && partyStatusData_.isCallbackMonster(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleModeCarriageOutside()
{
    if (!isBattleModeCarriageOutside()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    count = partyStatusData_.getCallbackCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getCallbackOrder(i);
        if (ctrl != -1 && partyStatusData_.isCallbackMonster(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleModeWithCarriage()
{
    if (!isBattleModeWithCarriage()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable() && g_StageAttribute.isCarriageEnter()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyBattleModeAndCarriage()
{
    if (!isBattleModeAndCarriage()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyMemberShiftMode()
{
    if (!isMemberShiftMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable() && g_StageAttribute.isCarriageEnter()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyNormalMode()
{
    if (!isNormalMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
            party_[index++] = ctrl;
        }
    }
    if (carriage_ && g_StageAttribute.isCarriageEnable()) {
        count = partyStatusData_.getInsideCount();
        for (int i = 0; i < count; i++) {
            int ctrl = partyStatusData_.getInsideOrder(i);
            if (ctrl != -1 && (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl))) {
                party_[index++] = ctrl;
            }
        }
    }
    partyCount_ = index;
    return true;
}

THUMB bool status::PartyStatus::setPartyDisplayMode()
{
    if (!isDisplayMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getOutsideCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && !partyStatusData_.getPlayerStatusForCtrl(ctrl).haveStatusInfo_.isDeath()) {
            if (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl) || partyStatusData_.isNormalNpc(ctrl)) {
                party_[index++] = ctrl;
            }
        }
    }
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getOutsideOrder(i);
        if (ctrl != -1 && partyStatusData_.getPlayerStatusForCtrl(ctrl).haveStatusInfo_.isDeath()) {
            if (partyStatusData_.isPlayer(ctrl) || partyStatusData_.isBattleNpc(ctrl)) {
                party_[index++] = ctrl;
            }
        }
    }
    count = partyStatusData_.getBackCount();
    for (int i = 0; i < count; i++) {
        int ctrl = partyStatusData_.getBacksideOrder(i);
        if (ctrl != -1 && partyStatusData_.isNormalNpc(ctrl)) {
            party_[index++] = ctrl;
        }
    }
    return true;
}

THUMB bool status::PartyStatus::setPartyAllPlayerMode()
{
    if (!isAllPlayerMode()) {
        return false;
    }
    int index = 0;
    int count = partyStatusData_.getCount();
    for (int i = 0; i < count; i++) {
        party_[index++] = partyStatusData_.getOrder(i);
    }
    partyCount_ = index;
    return true;
}

THUMB int status::PartyStatus::getCount()
{
    return partyCount_;
}

THUMB int status::PartyStatus::getPlayerCount()
{
    int count = partyStatusData_.getCount();
    int playerCount = 0;
    for (int i = 0; i < count; i++) {
        if (partyStatusData_.isPlayer(partyStatusData_.getOrder(i))) {
            playerCount++;
        }
    }
    return playerCount;
}

THUMB int status::PartyStatus::getBattleNpcCount()
{
    int count = partyStatusData_.getCount();
    int npcCount = 0;
    for (int i = 0; i < count; i++) {
        if (partyStatusData_.isBattleNpc(partyStatusData_.getOrder(i))) {
            npcCount++;
        }
    }
    return npcCount;
}

THUMB int status::PartyStatus::getNormalNpcCount()
{
    int count = partyStatusData_.getCount();
    int npcCount = 0;
    for (int i = 0; i < count; i++) {
        partyStatusData_.getOrder(i);
        if (partyStatusData_.isNormalNpc(i)) {
            npcCount++;
        }
    }
    return npcCount;
}

THUMB int status::PartyStatus::getCarriageCount()
{
    return partyStatusData_.getInsideCount();
}

THUMB int status::PartyStatus::getCarriageOutCount()
{
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (party_[i] != -1) {
            if (partyStatusData_.isCarriageOut(party_[i])) {
                count++;
            }
            if (partyStatusData_.isCarriageBack(party_[i])) {
                count++;
            }
        }
    }
    return count;
}

THUMB int status::PartyStatus::getCarriageOutAliveCount()
{
    setBattleMode();
    int count = getCount();
    int aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (!partyStatusData_.getPlayerStatusForCtrl(party_[i]).haveStatusInfo_.isDeath() && isOutsideCarriage(i)) {
            aliveCount++;
        }
    }
    return aliveCount;
}
