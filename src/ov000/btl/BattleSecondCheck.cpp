#include "ov000/btl/BattleSecondCheck.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/Encount.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

#pragma thumb on

#define ACTION(type) ((dq6::level::ActionParam::ACTIONTYPE)(type))

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }
inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }
inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

static inline bool checkNotZeroPercent(int enable)
{
    if (enable > 0) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::secondCheckFirst(BattleSelectTargetParam* targetParam)
{
    switch (getSecondCheckParam(targetParam)) {
    case 0x2c:
        return checkManusaFirst(targetParam->actorCharacterStatus_);
    case 0x25:
    case 0x4b:
        return checkMegazaru(targetParam->actorCharacterStatus_);
    case 0x11:
        return checkMahotonAny(targetParam);
    case 0x40:
        return personalCheckNakamayobi(targetParam);
    case 0x36:
        return checkMyFizzleZone(targetParam);
    case 0x3f:
        return checkBashaShime(targetParam);
    case 0x28:
        return checkMyHalfHp(targetParam);
    case 0x2d:
        return checkMyTamekei(targetParam);
    case 0x7:
        return checkMyHalfHp(targetParam);
    case 0x6:
        return checkMyBehomara(targetParam);
    case 0x41:
        return checkMyMpZero(targetParam);
    case 0x3e:
        return checkEscape();
    case 0x19:
        return checkRukananForGod(targetParam->actorCharacterStatus_);
    case 0x21:
        return checkMyHoimi(targetParam);
    case 0x3d:
        return checkGroupSleep(targetParam);
    case 0x33:
        return checkDanceAttack(targetParam->actorCharacterStatus_);
    case 0x3c:
        return checkShokan();
    case 0x29:
    case 0x2a:
        return checkMahotonAll(targetParam);
    case 0x30:
        return checkMikawashi(targetParam->actorCharacterStatus_);
    case 0x1c:
        return checkFubahaFlag(targetParam->actorCharacterStatus_);
    case 0x31:
        return checkFollowWind(targetParam->actorCharacterStatus_);
    case 0x2b:
    case 0x39:
        return checkOneOver(targetParam);
    case 0x2f:
        return checkBehomaraAll(targetParam->actorCharacterStatus_);
    case 0x49:
        return checkActiveAny(targetParam->actorCharacterStatus_);
    case 0x4a:
        return checkHearAny(targetParam->actorCharacterStatus_);
    case 0x2e:
    case 0x46:
        return checkStrawOneSelectTarget(targetParam->actorCharacterStatus_);
    }
    return true;
}

int btl::BattleSecondCheck::secondCheckLast(unsigned char checkParam, status::CharacterStatus* targetStatus, status::CharacterStatus* actorStatus)
{
    CharacterType type = actorStatus->characterType_;
    int ret;

    switch (checkParam) {
    case 0x2:
    case 0x5:
    case 0x9:
    case 0xe:
    case 0x10:
    case 0x11:
    case 0x13:
    case 0x15:
    case 0x16:
    case 0x18:
    case 0x1b:
    case 0x1e:
    case 0x20:
    case 0x22:
    case 0x26:
    case 0x27:
    case 0x2b:
        ret = personalCheckMahokanta(targetStatus);
        break;
    default:
        ret = true;
        break;
    }
    if (!ret) {
        return false;
    }

    switch (checkParam) {
    case 0x8:
    case 0x9:
        return checkRarihoma(targetStatus);
    case 0xc:
        return checkManusa(targetStatus);
    case 0xa:
        return checkMahoton(targetStatus);
    case 0xb:
        return checkMahotonForGod(targetStatus);
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        return checkMahokite(targetStatus);
    case 0x34:
        return checkPoison(targetStatus);
    case 0x4d:
        return checkDeepPoison(targetStatus);
    case 0x35:
        return checkParalyse(targetStatus);
    case 0x1d:
    case 0x1e:
        return checkBaikirutoEnable(targetStatus);
    case 0x20:
    case 0x23:
    case 0x32:
    case 0x43:
    case 0x44:
        return checkBaikiruto(targetStatus);
    case 0x22:
        return checkHoimi(targetStatus);
    case 0x24:
    case 0x4b:
        return checkZaoriku(targetStatus, type);
    case 0xd:
    case 0xe:
        return checkKonran(targetStatus);
    case 0xf:
        return checkMedapani(targetStatus);
    case 0x14:
        return checkMahotora(targetStatus);
    case 0x15:
        return checkRukani(targetStatus);
    case 0x16:
        return checkRukaniForGod(targetStatus);
    case 0x17:
    case 0x18:
    case 0x1a:
    case 0x1b:
        return checkRukananForGod(targetStatus);
    case 0x1c:
        return checkSukara(targetStatus);
    case 0x3a:
        return checkFubaha(targetStatus);
    case 0x37:
        return checkHadou(targetStatus);
    case 0x1f:
    case 0x47:
    case 0x48:
        return checkBukimi(targetStatus);
    case 0x4:
    case 0x5:
        return checkNotCallBack(targetStatus);
    case 0x26:
        return checkMosyasu(targetStatus);
    case 0x27:
        return checkOtakebi(targetStatus);
    case 0x29:
        return checkDefenceUp(targetStatus);
    case 0x2a:
        return checkMagicAttack(targetStatus);
    case 0x46:
        return checkStrawOneSelect(targetStatus);
    case 0x2e:
        ret = checkStrawOneSelect(targetStatus);
        if (ret) {
            return checkBehomara(targetStatus);
        }
        break;
    case 0x31:
        return checkOikazeFirst(targetStatus);
    case 0x2b:
    case 0x39:
        return checkMahiCallBack(targetStatus);
    case 0x3b:
        return checkOikaze(targetStatus);
    case 0x45:
        return checkOthers(targetStatus, actorStatus);
    case 0x38:
        return checkPath1(targetStatus);
    case 0x33:
        return checkOdoriFuji(targetStatus);
    case 0x4c:
        return checkSleepBreath(targetStatus);
    case 0x49:
        return checkActive(targetStatus);
    case 0x4a:
        return checkHear(targetStatus);
    default:
        ret = checkFree();
        break;
    }
    return ret;
}

bool btl::BattleSecondCheck::secondCheckPercent(BattleSelectTargetParam* targetParam, int member, int enable, int mahokanta)
{
    unsigned char checkParam = getSecondCheckParam(targetParam);
    status::DeadMonsterCollection::getSingleton();
    bool ret;
    if (member == 0) {
        return false;
    }
    switch (checkParam) {
    case 0x2:
        return checkMahokantakeiPercent(member, mahokanta);
    case 0x23:
    case 0x44:
        ret = checkMahokantakeiPercent(member, mahokanta);
        if (ret) {
            return checkBehomaraPercent(member, enable);
        }
        break;
    case 0x9:
    case 0xe:
    case 0x16:
    case 0x18:
    case 0x27:
        ret = checkMahokantakeiPercent(member, mahokanta);
        if (ret) {
            return checkNotZeroPercent(enable);
        }
        break;
    case 0x32:
        return checkBehomaraPercent(member, enable);
    case 0x3b:
        return checkBreathPercent(member, enable);
    default:
        ret = checkNotZeroPercent(enable);
        break;
    }
    return ret;
}

int btl::BattleSecondCheck::secondCheckTarget(BattleSelectTargetParam* targetParam, int max, int actor)
{
    switch (getSecondCheckParam(targetParam)) {
    case 0x1:
    case 0x1a:
    case 0x1b:
    case 0x22:
        return checkOtherFirst(max, actor);
    case 0x2e:
    case 0x46:
        if (targetParam->actorCharacterStatus_->characterType_ == PLAYER) {
            return checkOtherFirst(max, actor);
        }
        return checkOtherOnly(max, actor);
    }
    return DssRand::rand(max);
}

bool btl::BattleSecondCheck::personalCheckFirst(BattleSelectTargetParam* targetParam)
{
    return secondCheckFirst(targetParam);
}

int btl::BattleSecondCheck::personalCheckLast(BattleSelectTargetParam* targetParam, int group, int index)
{
    unsigned char checkParam = getSecondCheckParam(targetParam);
    status::CharacterStatus* target = targetParam->getSourceCharacterStatusForGroupDead(group, index);
    return secondCheckLast(checkParam, target, targetParam->actorCharacterStatus_);
}

int btl::BattleSecondCheck::myselfCheck(BattleSelectTargetParam* targetParam)
{
    if (!secondCheckFirst(targetParam)) {
        return false;
    }
    unsigned char checkParam = getSecondCheckParam(targetParam);
    return secondCheckLast(checkParam, targetParam->actorCharacterStatus_, targetParam->actorCharacterStatus_);
}

unsigned char btl::BattleSecondCheck::getSecondCheckParam(BattleSelectTargetParam* targetParam)
{
    dq6::level::ActionParam* action = dq6::level::ActionParam::getRecord(targetParam->actionIndex_);
    unsigned char checkParam = action->fool;

    if (targetParam->actorCharacterStatus_ == NULL) {
        return checkParam;
    }

    switch (targetParam->actorCharacterStatus_->haveBattleStatus_.brains_) {
    case 2:
        checkParam = action->god;
        break;
    case 1:
        checkParam = action->human;
        break;
    }
    return checkParam;
}

bool btl::BattleSecondCheck::checkFree()
{
    return true;
}

int btl::BattleSecondCheck::personalCheckMahokanta(status::CharacterStatus* characterStatus)
{
    status::StatusChange* statusChange = &characterStatus->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(ACTION(0x1e))) {
        return false;
    }
    if (statusChange->isEnable(ACTION(0x1f))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkRarihoma(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x16))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkSleepBreath(status::CharacterStatus* characterStatus)
{
    if (!checkRarihoma(characterStatus)) {
        return false;
    }
    if (checkOikaze(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkSukara(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x1c))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkManusa(status::CharacterStatus* characterStatus)
{
    status::StatusChange* statusChange = &characterStatus->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(ACTION(0x17))) {
        return false;
    }
    if (statusChange->isEnable(ACTION(0x18))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMahoton(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x22))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMahokite(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x29))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkKonran(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x24))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkDeepPoison(status::CharacterStatus* characterStatus)
{
    status::StatusChange* statusChange = &characterStatus->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(ACTION(0x26))) {
        return false;
    }
    if (statusChange->isEnable(ACTION(0x27))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkPoison(status::CharacterStatus* characterStatus)
{
    if (!checkDeepPoison(characterStatus)) {
        return false;
    }
    if (checkOikaze(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMahi(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x15))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkParalyse(status::CharacterStatus* characterStatus)
{
    if (!checkMahi(characterStatus)) {
        return false;
    }
    if (checkOikaze(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMedapani(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.haveStatus_.getMp() != 0) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMahotora(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.getDefence(0) != 0) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkRukananForGod(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    unsigned int defence = statusInfo.getDefence(0);
    if (defence < statusInfo.getBaseDefence() + 200) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkBaikirutoEnable(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x19))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkBaikiruto(status::CharacterStatus* characterStatus)
{
    status::HaveStatus& status = characterStatus->haveStatusInfo_.haveStatus_;
    int hp = status.getHp();
    if (hp * 2 <= status.getHpMax()) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMyHoimi(BattleSelectTargetParam* targetParam)
{
    status::HaveStatusInfo& statusInfo = targetParam->actorCharacterStatus_->haveStatusInfo_;
    int hp = statusInfo.haveStatus_.getHp();
    if (hp * 2 < statusInfo.haveStatus_.getHpMax()) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkHoimi(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    int hp = statusInfo.haveStatus_.getHp();
    if (hp * 2 <= statusInfo.haveStatus_.getHpMax()) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkZaoriku(status::CharacterStatus* characterStatus, CharacterType type)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (!statusInfo.isDeath()) {
        return false;
    }
    if (statusInfo.isEscapeFlag()) {
        return false;
    }
    if (statusInfo.isDisappearFlag()) {
        return false;
    }
    if (statusInfo.haveStatus_.playerType_ == status::HaveStatus::TYPE_CALLBACKMONSTER) {
        return false;
    }
    if (type == MONSTER && !BattleMonsterDraw2::getSingleton().isCallFriend(characterStatus->characterIndex_)) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkOthers(status::CharacterStatus* targetStatus, status::CharacterStatus* actorStatus)
{
    if (targetStatus != actorStatus) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkPath1(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x25))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkFubaha(status::CharacterStatus* characterStatus)
{
    status::StatusChange* statusChange = &characterStatus->haveStatusInfo_.statusChange_;
    if (statusChange->isEnable(ACTION(0x29))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x1e))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x1f))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x37))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x1c))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x19))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x20))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x13))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x14))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x23))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x2c))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x1d))) {
        return true;
    }
    if (statusChange->isEnable(ACTION(0x1b))) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkHadou(status::CharacterStatus* characterStatus)
{
    status::ActionDefence& actionDefence = characterStatus->haveStatusInfo_.actionDefence_;
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x1b)) && actionDefence.changeDown_ != 0) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMahotonForGod(status::CharacterStatus* characterStatus)
{
    status::HaveStatus& status = characterStatus->haveStatusInfo_.haveStatus_;
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x22))) {
        return false;
    }
    if (status.getMp() == 0) {
        return false;
    }
    if (personalCheckMahokanta(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMahotonAll(BattleSelectTargetParam* targetParam)
{
    int mp = false;
    int enable = false;
    if (targetParam->actorCharacterStatus_->characterType_ == PLAYER) {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo& statusInfo = status::g_Monster.getMonsterStatus(i).haveStatusInfo_;
            if (!statusInfo.isDeath()) {
                if (statusInfo.getMp() != 0) {
                    mp = true;
                }
                if (!statusInfo.statusChange_.isEnable(ACTION(0x22))) {
                    enable = true;
                }
            }
        }
    }
    else {
        status::g_Party.setBattleModeCarriageOutside();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).haveStatusInfo_;
            if (!statusInfo.isDeath()) {
                if (statusInfo.getMp() != 0) {
                    mp = true;
                }
                if (!statusInfo.statusChange_.isEnable(ACTION(0x22))) {
                    enable = true;
                }
            }
        }
    }
    if (!mp) {
        return false;
    }
    if (enable) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkRukani(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.getDefence(0) == 0) {
        return false;
    }
    if (statusInfo.actionDefence_.getEffectValue(0x21) == 0) {
        return false;
    }
    if (personalCheckMahokanta(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkRukaniForGod(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.getDefence(0) == 0) {
        return false;
    }
    if (statusInfo.actionDefence_.getEffectValue(0x22) != 0) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkBukimi(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.haveStatus_.playerType_ == status::HaveStatus::TYPE_CALLBACKMONSTER) {
        return false;
    }
    if (!statusInfo.isMosyasTarget()) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMyTamekei(BattleSelectTargetParam* targetParam)
{
    if (targetParam->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(ACTION(0x21))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMyBehomara(BattleSelectTargetParam* targetParam)
{
    if (checkBehomara(targetParam->actorCharacterStatus_)) {
        return true;
    }
    return false;
}

int btl::BattleSecondCheck::checkBehomara(status::CharacterStatus* characterStatus)
{
    status::HaveStatus& status = characterStatus->haveStatusInfo_.haveStatus_;
    int hpMax = status.getHpMax();
    int hp = status.getHp();
    if (hpMax * 10 / 3 >= hp * 10) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMyHalfHp(BattleSelectTargetParam* targetParam)
{
    status::HaveStatus& status = targetParam->actorCharacterStatus_->haveStatusInfo_.haveStatus_;
    int hpMax = status.getHpMax();
    if (hpMax >= status.getHp() * 2) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMyMpZero(BattleSelectTargetParam* targetParam)
{
    if (targetParam->actorCharacterStatus_->haveStatusInfo_.haveStatus_.getMp() > 0) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMyFizzleZone(BattleSelectTargetParam* targetParam)
{
    if (targetParam->actorCharacterStatus_->haveStatusInfo_.statusChange_.isEnable(ACTION(0x2b))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkEscape()
{
    int tileLevel = Encount::getSingleton()->encountData_.tileLevel_;
    int level = 0;
    status::g_Party.setPlayerMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()
            && level < status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_) {
            level = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.level_;
        }
    }
    if (level - tileLevel >= 3) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkBashaShime(BattleSelectTargetParam* targetParam)
{
    if (targetParam->actorCharacterStatus_->characterType_ != MONSTER) {
        return false;
    }
    if (!status::g_Party.isCarriageEnableOnGame()) {
        return false;
    }
    if (status::g_Party.getPlayerStatus(0).haveStatusInfo_.statusChange_.isEnable(ACTION(0x28))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::personalCheckNakamayobi(BattleSelectTargetParam* targetParam)
{
    int count;
    status::CharacterStatus* actor = targetParam->actorCharacterStatus_;
    int actionIndex = targetParam->actionIndex_;
    int monsterIndex = actor->characterIndex_;
    int callIndex = 0;
    int enable = true;

    if (status::g_Monster.getCount() == 12) {
        return callIndex;
    }
    switch (actionIndex) {
    case 0xe7:
    case 0xe9:
    case 0xf3:
        callIndex = monsterIndex;
        enable = false;
        break;
    case 0xea:
        callIndex = 0x1c;
        break;
    case 0xeb:
        callIndex = 0x2f;
        break;
    case 0xec:
        callIndex = 0x38;
        break;
    case 0xee:
        callIndex = 0x69;
        break;
    case 0xef:
        callIndex = 0x6f;
        break;
    case 0xf0:
        callIndex = 0x70;
        break;
    case 0xf1:
        callIndex = 0x2e;
        break;
    case 0xf2:
        callIndex = 0x9d;
        break;
    case 0xf6:
        callIndex = 0x47;
        break;
    case 0xf4:
        callIndex = 0x3c;
        enable = false;
        break;
    }

    bool callFriend = BattleMonsterDraw2::getSingleton().isCallFriend(callIndex);
    if (callFriend && enable) {
        int groupCount[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < 4; i++) {
            groupCount[i] = 0;
        }
        int sameCount[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < 4; i++) {
            sameCount[i] = 0;
        }
        count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
                int group = status::g_Monster.getMonsterGroup(i);
                if (group != -1) {
                    groupCount[group]++;
                    if (callIndex == status::g_Monster.getMonsterIndexInGroup(group)) {
                        sameCount[group]++;
                    }
                }
            }
        }
        int groups = 0;
        int full = true;
        for (int i = 0; i < 4; i++) {
            if (groupCount[i] != 0) {
                groups++;
            }
            if (sameCount[i] != 0 && sameCount[i] < 8) {
                full = false;
            }
        }
        if (!full || groups < 4) {
            return true;
        }
        return false;
    }
    if (callFriend && status::g_Monster.getMonsterCountInGroup(actor->characterGroup_) < 8) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkGroupSleep(BattleSelectTargetParam* targetParam)
{
    int group = targetParam->actorCharacterStatus_->characterGroup_;
    if (status::g_Monster.getMonsterCountInGroup(group) != 8) {
        return false;
    }
    int i = 0;
    int count = 0;
    while (i < 8) {
        status::MonsterStatus& monster = status::g_Monster.getMonsterInGroup(group, i++);
        if (monster.haveStatusInfo_.statusChange_.isEnable(ACTION(0x16))
            || monster.haveStatusInfo_.statusChange_.isEnable(ACTION(0x15))
            || monster.haveStatusInfo_.statusChange_.isEnable(ACTION(0x24))) {
            break;
        }
        count++;
    }
    if (count >= 8) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMahotonAny(BattleSelectTargetParam* targetParam)
{
    int mp = false;
    int enable = false;
    if (targetParam->actorCharacterStatus_->characterType_ == PLAYER) {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo& statusInfo = status::g_Monster.getMonsterStatus(i).haveStatusInfo_;
            if (!statusInfo.isDeath()) {
                if (statusInfo.getMp() != 0) {
                    mp = true;
                }
                if (!statusInfo.statusChange_.isEnable(ACTION(0x22))) {
                    enable = true;
                }
            }
        }
    }
    else {
        status::g_Party.setBattleModeCarriageOutside();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo& statusInfo = status::g_Party.getPlayerStatus(i).haveStatusInfo_;
            if (!statusInfo.isDeath()) {
                if (statusInfo.getMp() != 0) {
                    mp = true;
                }
                if (!statusInfo.statusChange_.isEnable(ACTION(0x22))) {
                    enable = true;
                }
            }
        }
    }
    if (mp && enable) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkNotCallBack(status::CharacterStatus* characterStatus)
{
    switch (characterStatus->haveStatusInfo_.haveStatus_.playerType_) {
    case status::HaveStatus::TYPE_CALLBACKMONSTER:
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMosyasu(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x26))) {
        return true;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x27))) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkOtakebi(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x15))) {
        return true;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x16))) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkMikawashi(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x2c))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkOikazeFirst(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x1d))) {
        return false;
    }
    return true;
}

int btl::BattleSecondCheck::checkDefenceUp(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    status::ActionDefence& actionDefence = statusInfo.actionDefence_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x1b)) && actionDefence.changeUp_ != 0) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMagicAttack(status::CharacterStatus* characterStatus)
{
    if (!characterStatus->haveStatusInfo_.isMagicAttackFlag()) {
        return false;
    }
    if (checkDefenceUp(characterStatus)) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkDanceAttack(status::CharacterStatus* characterStatus)
{
    bool flag = false;
    if (characterStatus->characterType_ == PLAYER) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDanceAttackFlag()) {
                flag = true;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDanceAttackFlag()) {
                flag = true;
            }
        }
    }
    return flag;
}

bool btl::BattleSecondCheck::checkBehomaraAll(status::CharacterStatus* characterStatus)
{
    int enable = 0;
    int count;
    if (characterStatus->characterType_ == PLAYER) {
        status::g_Party.setBattleMode();
        count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (checkBehomara(&status::g_Party.getPlayerStatus(i))) {
                enable++;
            }
        }
    }
    else {
        count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (checkBehomara(&status::g_Monster.getMonsterStatus(i))) {
                enable++;
            }
        }
    }
    return checkBehomaraPercent(count, enable);
}

bool btl::BattleSecondCheck::checkFubahaFlag(status::CharacterStatus* characterStatus)
{
    bool flag = false;
    if (characterStatus->characterType_ == PLAYER) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isFubahaFlag()) {
                flag = true;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isFubahaFlag()) {
                flag = true;
            }
        }
    }
    return flag;
}

bool btl::BattleSecondCheck::checkStrawOneSelectTarget(status::CharacterStatus* characterStatus)
{
    if (characterStatus->characterType_ == MONSTER && characterStatus->haveStatusInfo_.isStrawOneSelectTarget()) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkStrawOneSelect(status::CharacterStatus* characterStatus)
{
    if (characterStatus->characterType_ == MONSTER && characterStatus->haveStatusInfo_.isStrawOneSelect()) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkActiveAny(status::CharacterStatus* characterStatus)
{
    bool flag = false;
    if (characterStatus->characterType_ != PLAYER) {
        status::g_Party.setBattleModeCarriageOutside();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (checkActive(&status::g_Party.getPlayerStatus(i))) {
                flag = true;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (checkActive(&status::g_Monster.getMonsterStatus(i))) {
                flag = true;
            }
        }
    }
    return flag;
}

bool btl::BattleSecondCheck::checkHearAny(status::CharacterStatus* characterStatus)
{
    bool flag = false;
    if (characterStatus->characterType_ != PLAYER) {
        status::g_Party.setBattleModeCarriageOutside();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (checkHear(&status::g_Party.getPlayerStatus(i))) {
                flag = true;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (checkHear(&status::g_Monster.getMonsterStatus(i))) {
                flag = true;
            }
        }
    }
    return flag;
}

bool btl::BattleSecondCheck::checkFollowWind(status::CharacterStatus* characterStatus)
{
    bool flag = false;
    if (characterStatus->characterType_ == PLAYER) {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isFollowWindFlag()) {
                flag = true;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isFollowWindFlag()) {
                flag = true;
            }
        }
    }
    return flag;
}

bool btl::BattleSecondCheck::checkMahiCallBack(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x15))) {
        return false;
    }
    switch (statusInfo.haveStatus_.playerType_) {
    case status::HaveStatus::TYPE_CALLBACKMONSTER:
        return false;
    }
    return true;
}

int btl::BattleSecondCheck::checkOikaze(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x1d))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkActive(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x15))) {
        return false;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x16))) {
        return false;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x25))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkHear(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x15))) {
        return false;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x16))) {
        return false;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x24))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkShokan()
{
    if (status::PartyStatusUtility::isExistCallBackMonster()) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkOdoriFuji(status::CharacterStatus* characterStatus)
{
    if (characterStatus->haveStatusInfo_.statusChange_.isEnable(ACTION(0x2d))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkManusaFirst(status::CharacterStatus* characterStatus)
{
    status::HaveStatusInfo& statusInfo = characterStatus->haveStatusInfo_;
    if (statusInfo.statusChange_.isEnable(ACTION(0x17))) {
        return false;
    }
    if (statusInfo.statusChange_.isEnable(ACTION(0x18))) {
        return false;
    }
    return true;
}

bool btl::BattleSecondCheck::checkMegazaru(status::CharacterStatus* characterStatus)
{
    int dead = 0;
    int total;
    if (characterStatus->characterType_ == PLAYER) {
        status::g_Party.setBattleMode();
        total = status::g_Party.getCount();
        for (int i = 0; i < total; i++) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
                dead++;
            }
        }
    }
    else {
        int count = status::g_Monster.getCount();
        dead = status::DeadMonsterCollection::getSingleton()->coffinCount_;
        total = count + dead;
    }
    if (dead * 2 >= total) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkOneOver(BattleSelectTargetParam* targetParam)
{
    if (targetParam->getSourceCharacterStatus(0) == NULL) {
        return false;
    }
    int count;
    if (targetParam->getSourceCharacterStatus(0)->characterType_ == PLAYER) {
        status::g_Party.setBattleModeCarriageOutside();
        count = status::g_Party.getCount() - status::g_Party.getBattleNpcCount();
        int dead = 0;
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
                dead++;
            }
        }
        count -= dead;
    }
    else {
        count = status::g_Monster.getCount();
    }
    if (count >= 2) {
        return true;
    }
    return false;
}

int btl::BattleSecondCheck::checkOtherFirst(int max, int actor)
{
    if (max == 1) {
        return 0;
    }
    int target = DssRand::rand(max - 1);
    if (target == actor) {
        target++;
    }
    return target;
}

int btl::BattleSecondCheck::checkOtherOnly(int max, int actor)
{
    if (max == 1) {
        int target = 0;
        if (actor == 0) {
            target--;
        }
        return target;
    }
    int target = DssRand::rand(max - 1);
    if (target == actor) {
        target++;
    }
    return target;
}

int btl::BattleSecondCheck::everyCheckLast(BattleSelectTargetParam* targetParam, int index)
{
    unsigned char checkParam = getSecondCheckParam(targetParam);
    return secondCheckLast(checkParam, targetParam->getSourceCharacterStatus(index), targetParam->actorCharacterStatus_);
}

bool btl::BattleSecondCheck::everyCheckPercent(BattleSelectTargetParam* targetParam, int enable, int mahokanta)
{
    return secondCheckPercent(targetParam, targetParam->sourceCount_, enable, mahokanta);
}

bool btl::BattleSecondCheck::checkBehomaraPercent(int member, int enable)
{
    if (member * 10 / 3 * 2 <= enable * 10) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::checkBreathPercent(int member, int enable)
{
    int percent = member * 10 / 3;
    if ((member - enable) * 10 < percent) {
        return true;
    }
    return false;
}

bool btl::BattleSecondCheck::multipleCheckFirst(BattleSelectTargetParam* targetParam)
{
    return secondCheckFirst(targetParam);
}

bool btl::BattleSecondCheck::multipleCheckPercent(BattleSelectTargetParam* targetParam, int member, int enable, int mahokanta)
{
    return secondCheckPercent(targetParam, member, enable, mahokanta);
}

bool btl::BattleSecondCheck::checkMahokantakeiPercent(int member, int mahokanta)
{
    int percent = member * 10 / 3;
    if (percent > (member - mahokanta) * 10) {
        return true;
    }
    return false;
}
