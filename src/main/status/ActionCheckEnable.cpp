#include "main/status/ActionCheckEnable.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/BattleResult.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/util/PartUtility.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

// DQ VI: field (overlay 4) check of the magic carpet, on an object inside the field player

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline status::StatusChange& status::HaveStatusInfo::getStatusChange()
{
    return statusChange_;
}

inline status::CharacterStatus* status::UseActionParam::getActorCharacterStatus()
{
    return actorCharacterStatus_;
}

static inline status::CharacterStatus* getTarget(status::UseActionParam* useActionParam)
{
    return useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
}

// not inlined (the status code is optimized for size, which inlines it otherwise)
THUMB __declspec(noinline) bool status::ActionCheckEnable::isMoving(CharacterStatus* target)
{
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN)) {
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkExecEnable(UseActionParam* useActionParam)
{
    bool enable;
    int actionIndex = useActionParam->actionIndex_;
    enable = true;
    if (actionIndex == 0x75) {
        enable = checkSENTOUTOKUGI_TSUNAMI_117(useActionParam);
    }
    if (actionIndex == 0x76) {
        enable = checkSENTOUTOKUGI_HIBASHIRA_118(useActionParam);
    }
    if (actionIndex == 0x77) {
        enable = checkSENTOUTOKUGI_MAGUMA_119(useActionParam);
    }
    if (actionIndex == 0x78) {
        enable = checkSENTOUTOKUGI_JIWARE_120(useActionParam);
    }
    if (actionIndex == 0x79) {
        enable = checkSENTOUTOKUGI_JIHIBIKI_121(useActionParam);
    }
    if (actionIndex == 0x7d) {
        enable = checkSENTOUTOKUGI_GURANDOKUROSU_125(useActionParam);
    }
    if (actionIndex == 0x7e) {
        enable = checkSENTOUTOKUGI_MADANTE_126(useActionParam);
    }
    if (actionIndex == 0x83) {
        enable = true;
    }
    if (actionIndex == 0x98) {
        enable = checkSENTOUTOKUGI_GUNTAIYOBI_152(useActionParam);
    }
    if (actionIndex == 0xab) {
        enable = checkTUJOJUMON_HOIMI_171(useActionParam);
    }
    if (actionIndex == 0xac) {
        enable = checkTUJOJUMON_BEHOIMI_172(useActionParam);
    }
    if (actionIndex == 0xad) {
        enable = checkTUJOJUMON_BEHOMA_173(useActionParam);
    }
    if (actionIndex == 0xae) {
        enable = checkTUJOJUMON_BEHOMARAA_174(useActionParam);
    }
    if (actionIndex == 0xaf) {
        enable = checkTUJOJUMON_BEHOMAZUN_175(useActionParam);
    }
    if (actionIndex == 0xb0) {
        enable = checkTUJOJUMON_KIARII_176(useActionParam);
    }
    if (actionIndex == 0xb1) {
        enable = checkTUJOJUMON_ZAORARU_177(useActionParam);
    }
    if (actionIndex == 0xb2) {
        enable = checkTUJOJUMON_ZAORIKU_178(useActionParam);
    }
    if (actionIndex == 0xb3) {
        enable = true;
    }
    if (actionIndex == 0xb4) {
        enable = true;
    }
    if (actionIndex == 0xb5) {
        enable = true;
    }
    if (actionIndex == 0xb6) {
        enable = true;
    }
    if (actionIndex == 0xb7) {
        enable = true;
    }
    if (actionIndex == 0xb8) {
        enable = true;
    }
    if (actionIndex == 0xb9) {
        enable = true;
    }
    if (actionIndex == 0xbd) {
        enable = true;
    }
    if (actionIndex == 0x119) {
        enable = checkSENTOUTOKUGI_MAGUMA_119(useActionParam);
    }
    if (actionIndex == 0x11c) {
        enable = checkSENTOUTOKUGI_TSUNAMI_117(useActionParam);
    }
    if (actionIndex == 0x156) {
        enable = checkTSUUJOUSHIYOU_YAKUSOU_342(useActionParam);
    }
    if (actionIndex == 0x157) {
        enable = checkTSUUJOUSHIYOU_DOKUKESHISOU_343(useActionParam);
    }
    if (actionIndex == 0x15a) {
        enable = checkTSUUJOUSHIYOU_SEKAIJUNOHA_346(useActionParam);
    }
    if (actionIndex == 0x15b) {
        enable = checkTSUUJOUSHIYOU_SEKAIJUNOSHIZUKU_347(useActionParam);
    }
    if (actionIndex == 0x128) {
        enable = checkSENTOUITEM_SEKAIJUNOSHIZUKU_296(useActionParam);
    }
    if (actionIndex == 0x15c) {
        enable = checkTSUUJOUSHIYOU_MAHOUNOSEISUI_348(useActionParam);
    }
    if (actionIndex == 0x15d) {
        enable = checkTSUUJOUSHIYOU_CHIKARANOTANE_349(useActionParam);
    }
    if (actionIndex == 0x15e) {
        enable = checkTSUUJOUSHIYOU_SUBAYASANOTANE_350(useActionParam);
    }
    if (actionIndex == 0x15f) {
        enable = checkTSUUJOUSHIYOU_KASHIKOSANOTANE_351(useActionParam);
    }
    if (actionIndex == 0x160) {
        enable = checkTSUUJOUSHIYOU_MAMORINOTANE_352(useActionParam);
    }
    if (actionIndex == 0x161) {
        enable = checkTSUUJOUSHIYOU_INOCHINOKINOMI_353(useActionParam);
    }
    if (actionIndex == 0x162) {
        enable = checkTSUUJOUSHIYOU_FUSHIGINAKINOMI_354(useActionParam);
    }
    if (actionIndex == 0x163) {
        enable = checkTSUUJOUSHIYOU_UTSUKUSHISOU_355(useActionParam);
    }
    if (actionIndex == 0x164) {
        enable = checkTSUUJOUSHIYOU_AMOORUNOMIZU_356(useActionParam);
    }
    if (actionIndex == 0x167) {
        enable = checkTSUUJOUSHIYOU_MONSUTAAZUKAN_359(useActionParam);
    }
    if (actionIndex == 0x16f) {
        enable = checkTSUUJOUSHIYOU_MAHOUNOJUUTAN_367(useActionParam);
    }
    if (actionIndex == 0x1b5) {
        enable = checkASOBI_NIGAOGAO_437(useActionParam);
    }
    if (actionIndex == 0x1b7) {
        enable = checkASOBI_WARUIASOBI_439(useActionParam);
    }
    if (actionIndex == 0x1c8) {
        enable = checkASOBI_URANAI_456(useActionParam);
    }
    if (actionIndex == 0x1cb) {
        enable = checkASOBI_ARINOSUSAGASHI_459(useActionParam);
    }
    if (actionIndex == 0x1cf) {
        enable = checkASOBI_ATARASHIIJUMON2_463(useActionParam);
    }
    if (actionIndex == 0x1d0) {
        enable = checkASOBI_OMAMAGOTO_464(useActionParam);
    }
    if (actionIndex == 0x1d1) {
        enable = checkASOBI_SUKAATOMEKURI_465(useActionParam);
    }
    if (actionIndex == 0x1e3) {
        enable = checkSENTOUTOKUGI_HIBASHIRA_118(useActionParam);
    }
    if (actionIndex == 0x1e4) {
        enable = checkSENTOUTOKUGI_JIHIBIKI_121(useActionParam);
    }
    if (actionIndex == 0x1f7) {
        enable = checkTUIKAKOUDOU_MANEMANEHATSUDOU_503(useActionParam);
    }
    if (actionIndex == 0x1f6) {
        enable = checkTUIKAKOUDOU_SEIREINOUTAKOUKA_502(useActionParam);
    }
    if (actionIndex == 0x58) {
        enable = checkSENTOUTOKUGI_MEGAZARUDANSU_088(useActionParam);
    }
    return enable;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_TSUNAMI_117(UseActionParam* useActionParam)
{
    int enable;
    int type = g_StageAttribute.btlMapIndex_;
    enable = 0;
    if (type >= 1 && type <= 8) {
        enable = 1;
    }
    if (type == 0xb) {
        enable = 1;
    }
    if (type >= 0xe && type <= 0x11) {
        enable = 1;
    }
    if (type == 0x2d) {
        enable = 1;
    }
    if (type == 0x4d) {
        enable = 1;
    }
    if (!enable) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(3) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_HIBASHIRA_118(UseActionParam* useActionParam)
{
    int type = g_StageAttribute.btlMapIndex_;
    if (type == 7 || type == 0xd) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(3) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_MAGUMA_119(UseActionParam* useActionParam)
{
    int enable;
    int type = g_StageAttribute.btlMapIndex_;
    enable = 1;
    if (type == 7) {
        enable = 0;
    }
    if (type == 0xd) {
        enable = 0;
    }
    if (type == 0x2c) {
        enable = 0;
    }
    if (type == 0x2d) {
        enable = 0;
    }
    if (type == 0x2e) {
        enable = 0;
    }
    if (type == 0x4d) {
        enable = 0;
    }
    if (type >= 0x3a && type <= 0x40) {
        enable = 0;
    }
    if (!enable) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(3) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_JIWARE_120(UseActionParam* useActionParam)
{
    int enable;
    int type = g_StageAttribute.btlMapIndex_;
    enable = 1;
    if (type == 7) {
        enable = 0;
    }
    if (type == 0xd) {
        enable = 0;
    }
    if (type == 0x14) {
        enable = 0;
    }
    if (type == 0x15) {
        enable = 0;
    }
    if (type == 0x2d) {
        enable = 0;
    }
    if (type == 0x2e) {
        enable = 0;
    }
    if (type == 0x31) {
        enable = 0;
    }
    if (type == 0x4d) {
        enable = 0;
    }
    if (type >= 0x3a && type <= 0x40) {
        enable = 0;
    }
    if (!enable) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(3) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_JIHIBIKI_121(UseActionParam* useActionParam)
{
    int enable;
    int type = g_StageAttribute.btlMapIndex_;
    enable = 1;
    if (type == 7) {
        enable = 0;
    }
    if (type == 0x2e) {
        enable = 0;
    }
    if (type == 0x4d) {
        enable = 0;
    }
    if (!enable) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(3) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_GURANDOKUROSU_125(UseActionParam* useActionParam)
{
    if (!useActionParam->getActorCharacterStatus()->getHaveStatusInfo().isNotEnoughMp()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_MADANTE_126(UseActionParam* useActionParam)
{
    if (!useActionParam->getActorCharacterStatus()->getHaveStatusInfo().isNotEnoughMp()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_GUNTAIYOBI_152(UseActionParam* useActionParam)
{
    if (useActionParam->flag105_ || useActionParam->flag106_ || useActionParam->flag104_) {
        return true;
    }
    if (useActionParam->getActorCharacterStatus()->getHaveStatusInfo().haveStatus_.level_ * 50 <= g_Party.gold_) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_HOIMI_171(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_BEHOIMI_172(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_BEHOMA_173(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_BEHOMARAA_174(UseActionParam* useActionParam)
{
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        CharacterStatus* target = useActionParam->targetCharacterStatus_[i];
        if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_BEHOMAZUN_175(UseActionParam* useActionParam)
{
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        CharacterStatus* target = useActionParam->targetCharacterStatus_[i];
        if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_KIARII_176(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU)) {
        return true;
    }
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_ZAORARU_177(UseActionParam* useActionParam)
{
    if (getTarget(useActionParam)->getHaveStatusInfo().isDeath() != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTUJOJUMON_ZAORIKU_178(UseActionParam* useActionParam)
{
    if (getTarget(useActionParam)->getHaveStatusInfo().isDeath() != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_YAKUSOU_342(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_DOKUKESHISOU_343(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU)) {
        return true;
    }
    if (target->getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_SEKAIJUNOHA_346(UseActionParam* useActionParam)
{
    if (getTarget(useActionParam)->getHaveStatusInfo().isDeath() != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_SEKAIJUNOSHIZUKU_347(UseActionParam* useActionParam)
{
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        CharacterStatus* target = useActionParam->targetCharacterStatus_[i];
        if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkSENTOUITEM_SEKAIJUNOSHIZUKU_296(UseActionParam* useActionParam)
{
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        CharacterStatus* target = useActionParam->targetCharacterStatus_[i];
        if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_MAHOUNOSEISUI_348(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getMp() < target->getHaveStatusInfo().getMpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_CHIKARANOTANE_349(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getStrengthOrg() < 500) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_SUBAYASANOTANE_350(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getAgilityOrg() < 500) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_KASHIKOSANOTANE_351(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getWisdomOrg() < 500) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_MAMORINOTANE_352(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getProtectionOrg() < 500) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_INOCHINOKINOMI_353(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHpMaxOrg() < 999) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_FUSHIGINAKINOMI_354(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getMpMaxOrg() < 999) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_UTSUKUSHISOU_355(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getCoolOrg() < 500) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_AMOORUNOMIZU_356(UseActionParam* useActionParam)
{
    CharacterStatus* target = getTarget(useActionParam);
    if (target->getHaveStatusInfo().isDeath()) {
        return false;
    }
    if (target->getHaveStatusInfo().getHp() < target->getHaveStatusInfo().getHpMax()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_MONSUTAAZUKAN_359(UseActionParam* useActionParam)
{
    if (utl::PartUtility::isFieldPart() && g_BattleResult.getMonsterEncountCount() > 0) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkTSUUJOUSHIYOU_MAHOUNOJUUTAN_367(UseActionParam* useActionParam)
{
    if (cmn::g_cmnPartyInfo.rideOnType_) {
        return false;
    }
    if (utl::PartUtility::isFieldPart()) {
        if (g_Global.getFieldType() == 0 || g_Global.getFieldType() == 1) {
            return ((fld::FieldActionCarpet*)((char*)&fld::FieldPlayerManager::getSingleton() + 0x1A4))->isGetOn();
        }
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkASOBI_NIGAOGAO_437(UseActionParam* useActionParam)
{
    if (isMoving(getTarget(useActionParam)) && DssRand::rand(4)) {
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkASOBI_WARUIASOBI_439(UseActionParam* useActionParam)
{
    if (getTarget(useActionParam)->getHaveStatusInfo().actionDefence_.getEffectValueAI(0x18) != 0) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkASOBI_URANAI_456(UseActionParam* useActionParam)
{
    if (getTarget(useActionParam)->getHaveStatusInfo().actionDefence_.getEffectValueAI(0x66) != 0) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkASOBI_ARINOSUSAGASHI_459(UseActionParam* useActionParam)
{
    int type = g_StageAttribute.btlMapIndex_;
    if (type == 7 || type == 0xd) {
        g_StageAttribute.setDisableGround(1);
        return false;
    }
    if (DssRand::rand(2) == 0) {
        g_StageAttribute.setEnableGroundFailed(1);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkASOBI_ATARASHIIJUMON2_463(UseActionParam* useActionParam)
{
    if (PartyStatusUtility::getDeadCountOutsideCarriage()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkASOBI_OMAMAGOTO_464(UseActionParam* useActionParam)
{
    if (DssRand::rand(2)) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkASOBI_SUKAATOMEKURI_465(UseActionParam* useActionParam)
{
    if (isMoving(getTarget(useActionParam)) && DssRand::rand(4) == 0) {
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckEnable::checkTUIKAKOUDOU_MANEMANEHATSUDOU_503(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->getActorCharacterStatus();
    bool result = false;
    int actionIndex = actor->getHaveStatusInfo().getManeManeActionIndex();
    switch ((char)(dq6::level::ActionParam::getRecord(actionIndex)->byte_4D & 7)) {
        case 0:
            result = false;
            actor->getHaveStatusInfo().maneManeActionIndex_ = result;
            actor->getHaveStatusInfo().setManeMane(result);
            actor->getHaveStatusInfo().setManemaneExec(result);
            actor->maneManePartner_ = result;
            break;
        case 1:
            result = false;
            actor->getHaveStatusInfo().maneManeActionIndex_ = result;
            actor->getHaveStatusInfo().setManeMane(result);
            actor->getHaveStatusInfo().setManemaneExec(result);
            actor->maneManePartner_ = result;
            break;
        case 2:
            result = true;
            actor->getHaveStatusInfo().maneManeActionIndex_ = 0x46;
            break;
        case 3:
            result = true;
            actor->getHaveStatusInfo().maneManeActionIndex_ = actionIndex;
            break;
    }
    return result;
}

THUMB bool status::ActionCheckEnable::checkTUIKAKOUDOU_SEIREINOUTAKOUKA_502(UseActionParam* useActionParam)
{
    bool dead = false;
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        if (useActionParam->targetCharacterStatus_[i]->getHaveStatusInfo().isDeath()) {
            dead = true;
        }
    }
    if (dead != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckEnable::checkSENTOUTOKUGI_MEGAZARUDANSU_088(UseActionParam* useActionParam)
{
    if (useActionParam->targetCount_ == 1 && useActionParam->actorCharacterStatus_ == useActionParam->targetCharacterStatus_[0]) {
        return false;
    }
    useActionParam->getActorCharacterStatus()->getHaveStatusInfo().setMegazaruDanceExecute(true);
    if (DssRand::rand(2) == 0) {
        useActionParam->getActorCharacterStatus()->getHaveStatusInfo().setMegazaruDanceSuccess(true);
        return true;
    }
    return false;
}
