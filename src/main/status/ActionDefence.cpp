#include "main/status/ActionDefence.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/dss/RandomGenerator.hpp"

#pragma always_inline off

using namespace dq6::level;

inline MonsterData* MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char MonsterData::getIo() { return (byte_4 & 0xc) >> 2; }
inline char MonsterData::getGira() { return byte_4 & 0x3; }
inline char MonsterData::getMera() { return (byte_3 & 0xc0) >> 6; }
inline char MonsterData::getDein() { return byte_5 & 0x3; }
inline char MonsterData::getBagi() { return (byte_4 & 0xc0) >> 6; }
inline char MonsterData::getHyado() { return (byte_4 & 0x30) >> 4; }
inline char MonsterData::getManusa() { return (byte_5 & 0xc) >> 2; }
inline char MonsterData::getRariho() { return (byte_10 & 0xc) >> 2; }
inline char MonsterData::getRarihoma() { return (byte_5 & 0x30) >> 4; }
inline char MonsterData::getZaki() { return (byte_5 & 0xc0) >> 6; }
inline char MonsterData::getNifram() { return byte_6 & 0x3; }
inline char MonsterData::getMahotora() { return (byte_6 & 0xc) >> 2; }
inline char MonsterData::getMahoton() { return (byte_6 & 0x30) >> 4; }
inline char MonsterData::getMedapani() { return (byte_6 & 0xc0) >> 6; }
inline char MonsterData::getRukani() { return byte_7 & 0x3; }
inline char MonsterData::getRukanan() { return (byte_7 & 0xc) >> 2; }
inline char MonsterData::getMegante() { return (byte_7 & 0x30) >> 4; }
inline char MonsterData::getPoison() { return byte_8 & 0x3; }
inline char MonsterData::getVenom() { return (byte_8 & 0xc) >> 2; }
inline char MonsterData::getRest() { return (byte_8 & 0xc0) >> 6; }
inline char MonsterData::getDefence33() { return (byte_10 & 0x30) >> 4; }
inline char MonsterData::getDefence34() { return (byte_10 & 0xc0) >> 6; }
inline char MonsterData::getDefence35() { return byte_11 & 0x3; }
inline char MonsterData::getRegistFire() { return (byte_9 & 0xc0) >> 6; }
inline char MonsterData::getRegistBlizzard() { return (byte_9 & 0x30) >> 4; }
inline char MonsterData::getParalysis() { return (byte_8 & 0x30) >> 4; }
inline char MonsterData::getDefenceUnknown33() { return (byte_7 & 0xc0) >> 6; }

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

int status::ActionDefence::actionIndex_;

THUMB status::ActionDefence::ActionDefence()
{
}

THUMB status::ActionDefence::~ActionDefence()
{
}

THUMB void status::ActionDefence::setup(unsigned short index, CharacterType type)
{
    changeUp_ = 0;
    changeDown_ = 0;
    hagureMetal_ = 0;
    if (type == PLAYER) {
        setupPlayer(index);
    } else {
        setupMonster(index);
    }
}

THUMB void status::ActionDefence::setupPlayer(unsigned short index)
{
    characterType_ = PLAYER;
    io_ = 0;
    gira_ = 0;
    mera_ = 0;
    dein_ = 0;
    bagi_ = 0;
    hyado_ = 0;
    manusa_ = 0;
    rariho_ = 0;
    rarihoma_ = 0;
    zaki_ = 0;
    nifram_ = 3;
    mahotora_ = 0;
    mahotone_ = 0;
    medapani_ = 0;
    rukani_ = 3;
    rukanan_ = 0;
    megante_ = 0;
    fire_ = 0;
    blizzard_ = 0;
    poison_ = 0;
    venom_ = 0;
    rest_ = 0;
    defence33_ = 0;
    defence34_ = 0;
    defence35_ = 0;
    spazz_ = 0;
    allHalfSuccess_[0] = 0;
    allHalfSuccess_[1] = 0;
    allHalfSuccess_[2] = 0;
    allHalfSuccess_[3] = 0;
    successRatio_[0] = 0;
    successRatio_[1] = 0;
    successRatio_[2] = 0;
}

THUMB void status::ActionDefence::setupMonster(unsigned short index)
{
    characterType_ = MONSTER;
    MonsterData* monsterData = MonsterData::getRecord(index);
    io_ = monsterData->getIo();
    gira_ = monsterData->getGira();
    mera_ = monsterData->getMera();
    dein_ = monsterData->getDein();
    bagi_ = monsterData->getBagi();
    hyado_ = monsterData->getHyado();
    manusa_ = monsterData->getManusa();
    rariho_ = monsterData->getRariho();
    rarihoma_ = monsterData->getRarihoma();
    zaki_ = monsterData->getZaki();
    nifram_ = monsterData->getNifram();
    mahotora_ = monsterData->getMahotora();
    mahotone_ = monsterData->getMahoton();
    medapani_ = monsterData->getMedapani();
    rukani_ = monsterData->getRukani();
    rukanan_ = monsterData->getRukanan();
    megante_ = monsterData->getMegante();
    poison_ = monsterData->getPoison();
    venom_ = monsterData->getVenom();
    rest_ = monsterData->getRest();
    defence33_ = monsterData->getDefence33();
    defence34_ = monsterData->getDefence34();
    defence35_ = monsterData->getDefence35();
    fire_ = monsterData->getRegistFire();
    blizzard_ = monsterData->getRegistBlizzard();
    spazz_ = monsterData->getParalysis();
    embrace_ = monsterData->getDefenceUnknown33();
}

THUMB void status::ActionDefence::execEndOfBattle()
{
    changeUp_ = 0;
    changeDown_ = 0;
}

THUMB int status::ActionDefence::getChangeDownValue(unsigned char value)
{
    if (((ActionParam::getRecord(actionIndex_)->byte_4E & 0x38) >> 3) != 3) {
        return value;
    }
    if (!(char)((ActionParam::getRecord(actionIndex_)->byte_49 & 0x8) >> 3)) {
        return value;
    }
    if (characterType_ == PLAYER && changeDown_) {
        switch (value) {
        case 0:
            value = 0;
            break;
        case 1:
            value = 0;
            break;
        case 2:
            value = 1;
            break;
        case 3:
            value = 2;
            break;
        case 4:
            value = 3;
            break;
        case 5:
            value = 4;
            break;
        case 6:
            value = 5;
            break;
        case 7:
            value = 0;
            break;
        }
    }
    return value;
}

THUMB ActionParam::DEFENCETYPE status::ActionDefence::getChangeDownType(ActionParam::DEFENCETYPE type)
{
    if (((ActionParam::getRecord(actionIndex_)->byte_4E & 0x38) >> 3) != 3) {
        return type;
    }
    if (!(char)((ActionParam::getRecord(actionIndex_)->byte_49 & 0x8) >> 3)) {
        return type;
    }
    if (characterType_ == MONSTER && changeDown_) {
        switch (type) {
        case ActionParam::DEFENCETYPE_TYPE_A:
            type = ActionParam::DEFENCETYPE_TYPE_B;
            break;
        case ActionParam::DEFENCETYPE_TYPE_B:
            type = ActionParam::DEFENCETYPE_TYPE_B;
            break;
        case ActionParam::DEFENCETYPE_TYPE_C:
            type = ActionParam::DEFENCETYPE_TYPE_B;
            break;
        case ActionParam::DEFENCETYPE_TYPE_D:
            type = ActionParam::DEFENCETYPE_TYPE_E;
            break;
        case ActionParam::DEFENCETYPE_TYPE_E:
            type = ActionParam::DEFENCETYPE_TYPE_E;
            break;
        case ActionParam::DEFENCETYPE_TYPE_F:
            type = ActionParam::DEFENCETYPE_TYPE_F;
            break;
        }
    }
    return type;
}

THUMB int status::ActionDefence::getChangeUpValue(unsigned char value)
{
    if (((ActionParam::getRecord(actionIndex_)->byte_4E & 0x38) >> 3) != 3) {
        return value;
    }
    if (!(char)((ActionParam::getRecord(actionIndex_)->byte_49 & 0x8) >> 3)) {
        return value;
    }
    if (characterType_ == PLAYER && changeUp_) {
        switch (value) {
        case 0:
            value = 1;
            break;
        case 1:
            value = 2;
            break;
        case 2:
            value = 3;
            break;
        case 3:
            value = 4;
            break;
        case 4:
            value = 5;
            break;
        case 5:
            value = 6;
            break;
        case 6:
            value = 7;
            break;
        case 7:
            value = 7;
            break;
        }
    }
    return value;
}

THUMB ActionParam::DEFENCETYPE status::ActionDefence::getChangeUpType(ActionParam::DEFENCETYPE type)
{
    if (((ActionParam::getRecord(actionIndex_)->byte_4E & 0x38) >> 3) != 3) {
        return type;
    }
    if (!(char)((ActionParam::getRecord(actionIndex_)->byte_49 & 0x8) >> 3)) {
        return type;
    }
    if (characterType_ == MONSTER && changeUp_) {
        switch (type) {
        case ActionParam::DEFENCETYPE_TYPE_A:
            type = ActionParam::DEFENCETYPE_TYPE_C;
            break;
        case ActionParam::DEFENCETYPE_TYPE_B:
            type = ActionParam::DEFENCETYPE_TYPE_A;
            break;
        case ActionParam::DEFENCETYPE_TYPE_C:
            type = ActionParam::DEFENCETYPE_TYPE_C;
            break;
        case ActionParam::DEFENCETYPE_TYPE_D:
            type = ActionParam::DEFENCETYPE_TYPE_Z;
            break;
        case ActionParam::DEFENCETYPE_TYPE_E:
            type = ActionParam::DEFENCETYPE_TYPE_D;
            break;
        case ActionParam::DEFENCETYPE_TYPE_F:
            type = ActionParam::DEFENCETYPE_TYPE_F;
            break;
        }
    }
    return type;
}

THUMB int status::ActionDefence::getChangeHagureMetal(unsigned char value, ActionParam::DEFENCE kind)
{
    if (characterType_ == PLAYER) {
        if (actionIndex_ == 0x102) {
            return value;
        }
        if (actionIndex_ == 0x103) {
            return value;
        }
        if (hagureMetal_ && isHagureEnable(kind)) {
            value = 7;
        }
    }
    if (characterType_ == MONSTER) {
        if (actionIndex_ == 0x102) {
            return value;
        }
        if (actionIndex_ == 0x103) {
            return value;
        }
        if (hagureMetal_ && isHagureEnable(kind)) {
            value = 3;
        }
    }
    return value;
}

THUMB int status::ActionDefence::getEffect(ActionParam::DEFENCETYPE type, unsigned char value, ActionParam::DEFENCE kind)
{
    int ret = 0;
    value = getChangeDownValue(value);
    type = getChangeDownType(type);
    value = getChangeUpValue(value);
    type = getChangeUpType(type);
    value = getChangeHagureMetal(value, kind);
    switch (type) {
    case ActionParam::DEFENCETYPE_TYPE_A: {
        unsigned int rd = DssRand::rand(100);
        if (value == 0 && rd < 100) {
            ret = 1000;
        }
        if (value == 1 && rd < 85) {
            ret = 1000;
        }
        if (value == 2 && rd < 50) {
            ret = 1000;
        }
        break;
    }
    case ActionParam::DEFENCETYPE_TYPE_B: {
        unsigned int rd = DssRand::rand(100);
        if (value == 0 && rd < 100) {
            ret = 1000;
        }
        if (value == 1 && rd < 100) {
            ret = 1000;
        }
        if (value == 2 && rd < 75) {
            ret = 1000;
        }
        break;
    }
    case ActionParam::DEFENCETYPE_TYPE_C: {
        unsigned int rd = DssRand::rand(100);
        if (value == 0 && rd < 50) {
            ret = 1000;
        }
        if (value == 1 && rd < 20) {
            ret = 1000;
        }
        if (value == 2 && rd < 10) {
            ret = 1000;
        }
        break;
    }
    case ActionParam::DEFENCETYPE_TYPE_D:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 75;
        }
        if (value == 2) {
            ret = 40;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_E:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 80;
        }
        if (value == 2) {
            ret = 50;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_F:
        if (value == 0) {
            ret = 130;
        }
        if (value == 1) {
            ret = 115;
        }
        if (value == 2) {
            ret = 75;
        }
        if (value == 3) {
            ret = 30;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_Z:
        if (value == 0) {
            ret = 75;
        }
        if (value == 1) {
            ret = 50;
        }
        if (value == 2) {
            ret = 25;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case 7:
        break;
    case 9: {
        unsigned int rd = DssRand::rand(100);
        if (value == 0 && rd < 100) {
            ret = 1000;
        }
        if (value == 1 && rd < 75) {
            ret = 1000;
        }
        if (value == 2 && rd < 66) {
            ret = 1000;
        }
        if (value == 3 && rd < 50) {
            ret = 1000;
        }
        if (value == 4 && rd < 33) {
            ret = 1000;
        }
        if (value == 5 && rd < 25) {
            ret = 1000;
        }
        if (value == 6 && rd < 10) {
            ret = 1000;
        }
        break;
    }
    case 8:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 75;
        }
        if (value == 2) {
            ret = 66;
        }
        if (value == 3) {
            ret = 50;
        }
        if (value == 4) {
            ret = 33;
        }
        if (value == 5) {
            ret = 25;
        }
        if (value == 6) {
            ret = 10;
        }
        if (value == 7) {
            ret = 0;
        }
        ret *= 10;
        break;
    }
    return ret;
}

THUMB int status::ActionDefence::getEffectAI(ActionParam::DEFENCETYPE type, unsigned char value)
{
    int ret = 0;
    switch (type) {
    case ActionParam::DEFENCETYPE_TYPE_A:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 85;
        }
        if (value == 2) {
            ret = 0;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_B:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 100;
        }
        if (value == 2) {
            ret = 75;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_C:
        if (value == 0) {
            ret = 50;
        }
        if (value == 1) {
            ret = 20;
        }
        if (value == 2) {
            ret = 0;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_D:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 75;
        }
        if (value == 2) {
            ret = 40;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_E:
        if (value == 0) {
            ret = 100;
        }
        if (value == 1) {
            ret = 80;
        }
        if (value == 2) {
            ret = 50;
        }
        if (value == 3) {
            ret = 0;
        }
        ret *= 10;
        break;
    case ActionParam::DEFENCETYPE_TYPE_F:
        if (value == 0) {
            ret = 130;
        }
        if (value == 1) {
            ret = 115;
        }
        if (value == 2) {
            ret = 75;
        }
        if (value == 3) {
            ret = 30;
        }
        ret *= 10;
        break;
    }
    return ret;
}

THUMB int status::ActionDefence::calc(ActionParam::DEFENCE kind, ActionParam::DEFENCETYPE type, int actionIndex)
{
    int ret = 0;
    switch (kind) {
    case ActionParam::DEFENCE_IO:
        ret = getEffect(type, io_, kind);
        break;
    case ActionParam::DEFENCE_GIRA:
        ret = getEffect(type, gira_, kind);
        break;
    case ActionParam::DEFENCE_MERA:
        ret = getEffect(type, mera_, kind);
        break;
    case ActionParam::DEFENCE_DEIN:
        ret = getEffect(type, dein_, kind);
        break;
    case ActionParam::DEFENCE_BAGI:
        ret = getEffect(type, bagi_, kind);
        break;
    case ActionParam::DEFENCE_HYADO:
        ret = getEffect(type, hyado_, kind);
        break;
    case ActionParam::DEFENCE_MANUSA:
        ret = getEffect(type, manusa_, kind);
        break;
    case ActionParam::DEFENCE_RARIHO:
        ret = getEffect(type, rariho_, kind);
        break;
    case ActionParam::DEFENCE_RARIHOMA:
        ret = getEffect(type, rarihoma_, kind);
        break;
    case ActionParam::DEFENCE_ZAKI:
        ret = getEffect(type, zaki_, kind);
        break;
    case ActionParam::DEFENCE_NIFRAM:
        ret = getEffect(type, nifram_, kind);
        break;
    case ActionParam::DEFENCE_MAHOTORA:
        ret = getEffect(type, mahotora_, kind);
        break;
    case ActionParam::DEFENCE_MAHOTOON:
        ret = getEffect(type, mahotone_, kind);
        break;
    case ActionParam::DEFENCE_MEDAPANI:
        ret = getEffect(type, medapani_, kind);
        break;
    case ActionParam::DEFENCE_SUKARA:
        ret = getEffect(type, sukara_, kind);
        break;
    case ActionParam::DEFENCE_RUKANI:
        ret = getEffect(type, rukani_, kind);
        break;
    case ActionParam::DEFENCE_RUKANAN:
        ret = getEffect(type, rukanan_, kind);
        break;
    case ActionParam::DEFENCE_MEGANTE:
        ret = getEffect(type, megante_, kind);
        break;
    case ActionParam::DEFENCE_POISON:
        ret = getEffect(type, poison_, kind);
        break;
    case ActionParam::DEFENCE_VENOM:
        ret = getEffect(type, venom_, kind);
        break;
    case ActionParam::DEFENCE_REST:
        ret = getEffect(type, rest_, kind);
        break;
    case ActionParam::DEFENCE_FIRE:
        ret = getEffect(type, fire_, kind);
        break;
    case ActionParam::DEFENCE_BLIZZARD:
        ret = getEffect(type, blizzard_, kind);
        break;
    case ActionParam::DEFENCE_PARALYSIS:
        ret = getEffect(type, spazz_, kind);
        break;
    case ActionParam::DEFENCE_33:
        ret = getEffect(type, defence33_, kind);
        break;
    case ActionParam::DEFENCE_34:
        ret = getEffect(type, defence34_, kind);
        break;
    case ActionParam::DEFENCE_35:
        ret = getEffect(type, defence35_, kind);
        break;
    case ActionParam::DEFENCE_ALL:
        ret = 1000;
        break;
    case ActionParam::DEFENCE_HALF:
        ret = 0;
        if (DssRand::rand(1000) < 500) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_4TH:
        ret = 0;
        if (DssRand::rand(1000) < 250) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_6TH:
        ret = 0;
        if (DssRand::rand(1000) < 166) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_8TH:
        ret = 0;
        if (DssRand::rand(1000) < 125) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_3_4:
        ret = 0;
        if (DssRand::rand(1000) < 750) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_3_8:
        ret = 0;
        if (DssRand::rand(1000) < 375) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_SUCCESS_5_8:
        ret = 0;
        if (DssRand::rand(1000) < 625) {
            ret = 1000;
        }
        break;
    case ActionParam::DEFENCE_ENCOUNT:
        break;
    }
    return ret;
}

THUMB int status::ActionDefence::calcAI(ActionParam::DEFENCE kind, ActionParam::DEFENCETYPE type, int actionIndex)
{
    int ret;
    switch (kind) {
    case ActionParam::DEFENCE_IO:
        ret = getEffectAI(type, io_);
        break;
    case ActionParam::DEFENCE_GIRA:
        ret = getEffectAI(type, gira_);
        break;
    case ActionParam::DEFENCE_MERA:
        ret = getEffectAI(type, mera_);
        break;
    case ActionParam::DEFENCE_DEIN:
        ret = getEffectAI(type, dein_);
        break;
    case ActionParam::DEFENCE_BAGI:
        ret = getEffectAI(type, bagi_);
        break;
    case ActionParam::DEFENCE_HYADO:
        ret = getEffectAI(type, hyado_);
        break;
    case ActionParam::DEFENCE_MANUSA:
        ret = getEffectAI(type, manusa_);
        break;
    case ActionParam::DEFENCE_RARIHO:
        ret = getEffectAI(type, rariho_);
        break;
    case ActionParam::DEFENCE_RARIHOMA:
        ret = getEffectAI(type, rarihoma_);
        break;
    case ActionParam::DEFENCE_ZAKI:
        ret = getEffectAI(type, zaki_);
        break;
    case ActionParam::DEFENCE_NIFRAM:
        ret = getEffectAI(type, nifram_);
        break;
    case ActionParam::DEFENCE_MAHOTORA:
        ret = getEffectAI(type, mahotora_);
        break;
    case ActionParam::DEFENCE_MAHOTOON:
        ret = getEffectAI(type, mahotone_);
        break;
    case ActionParam::DEFENCE_MEDAPANI:
        ret = getEffectAI(type, medapani_);
        break;
    case ActionParam::DEFENCE_SUKARA:
        ret = getEffectAI(type, sukara_);
        break;
    case ActionParam::DEFENCE_RUKANI:
        ret = getEffectAI(type, rukani_);
        break;
    case ActionParam::DEFENCE_RUKANAN:
        ret = getEffectAI(type, rukanan_);
        break;
    case ActionParam::DEFENCE_MEGANTE:
        ret = getEffectAI(type, megante_);
        break;
    case ActionParam::DEFENCE_POISON:
        ret = getEffectAI(type, poison_);
        break;
    case ActionParam::DEFENCE_VENOM:
        ret = getEffectAI(type, venom_);
        break;
    case ActionParam::DEFENCE_REST:
        ret = getEffectAI(type, rest_);
        break;
    case ActionParam::DEFENCE_FIRE:
        ret = getEffectAI(type, fire_);
        break;
    case ActionParam::DEFENCE_BLIZZARD:
        ret = getEffectAI(type, blizzard_);
        break;
    case ActionParam::DEFENCE_PARALYSIS:
        ret = getEffectAI(type, spazz_);
        break;
    case ActionParam::DEFENCE_33:
        ret = getEffectAI(type, defence33_);
        break;
    case ActionParam::DEFENCE_34:
        ret = getEffectAI(type, defence34_);
        break;
    case ActionParam::DEFENCE_35:
        ret = getEffectAI(type, defence35_);
        break;
    case ActionParam::DEFENCE_ALL:
        ret = 1000;
        break;
    case ActionParam::DEFENCE_HALF:
        ret = 500;
        break;
    case ActionParam::DEFENCE_SUCCESS_4TH:
        ret = 250;
        break;
    case ActionParam::DEFENCE_SUCCESS_6TH:
        ret = 166;
        break;
    case ActionParam::DEFENCE_SUCCESS_8TH:
        ret = 125;
        break;
    case ActionParam::DEFENCE_SUCCESS_3_4:
        ret = 750;
        break;
    case ActionParam::DEFENCE_SUCCESS_3_8:
        ret = 375;
        break;
    case ActionParam::DEFENCE_SUCCESS_5_8:
        ret = 625;
        break;
    case ActionParam::DEFENCE_ENCOUNT:
        break;
    }
    return ret;
}

THUMB int status::ActionDefence::getEffectValue(int actionIndex)
{
    actionIndex_ = actionIndex;
    ActionParam::DEFENCE kind = (ActionParam::DEFENCE)ActionParam::getRecord(actionIndex)->magictype2;
    ActionParam::DEFENCETYPE type = (ActionParam::DEFENCETYPE)(ActionParam::getRecord(actionIndex)->byte_4E & 0x7);
    if (characterType_ == PLAYER) {
        ActionParam::DEFENCETYPE playerType;
        switch (type) {
        case ActionParam::DEFENCETYPE_TYPE_D:
        case ActionParam::DEFENCETYPE_TYPE_E:
        case ActionParam::DEFENCETYPE_TYPE_F:
        case ActionParam::DEFENCETYPE_TYPE_Z:
            playerType = (ActionParam::DEFENCETYPE)8;
            break;
        default:
            playerType = (ActionParam::DEFENCETYPE)9;
            break;
        }
        return getEffect(playerType, (char)((ActionParam::getRecord(actionIndex)->byte_4D & 0x38) >> 3), kind);
    }
    return calc(kind, type, actionIndex);
}

THUMB int status::ActionDefence::getEffectValueAI(int actionIndex)
{
    actionIndex_ = actionIndex;
    ActionParam::DEFENCE kind = (ActionParam::DEFENCE)ActionParam::getRecord(actionIndex)->magictype2;
    ActionParam::DEFENCETYPE type = (ActionParam::DEFENCETYPE)(ActionParam::getRecord(actionIndex)->byte_4E & 0x7);
    if (characterType_ == PLAYER) {
        ActionParam::DEFENCETYPE playerType;
        switch (type) {
        case ActionParam::DEFENCETYPE_TYPE_D:
        case ActionParam::DEFENCETYPE_TYPE_E:
        case ActionParam::DEFENCETYPE_TYPE_F:
        case ActionParam::DEFENCETYPE_TYPE_Z:
            playerType = (ActionParam::DEFENCETYPE)8;
            break;
        default:
            playerType = (ActionParam::DEFENCETYPE)9;
            break;
        }
        return getEffect(playerType, (char)((ActionParam::getRecord(actionIndex)->byte_4D & 0x38) >> 3), kind);
    }
    return calcAI(kind, type, actionIndex);
}

THUMB bool status::ActionDefence::isHagureEnable(ActionParam::DEFENCE kind)
{
    switch (kind) {
    case ActionParam::DEFENCE_MERA:
    case ActionParam::DEFENCE_GIRA:
    case ActionParam::DEFENCE_IO:
    case ActionParam::DEFENCE_HYADO:
    case ActionParam::DEFENCE_BAGI:
    case ActionParam::DEFENCE_DEIN:
    case ActionParam::DEFENCE_ZAKI:
    case ActionParam::DEFENCE_MEGANTE:
    case ActionParam::DEFENCE_NIFRAM:
    case ActionParam::DEFENCE_MANUSA:
    case ActionParam::DEFENCE_MEDAPANI:
    case ActionParam::DEFENCE_RARIHO:
    case ActionParam::DEFENCE_MAHOTOON:
    case ActionParam::DEFENCE_MAHOTORA:
    case ActionParam::DEFENCE_RUKANI:
    case ActionParam::DEFENCE_FIRE:
    case ActionParam::DEFENCE_BLIZZARD:
    case ActionParam::DEFENCE_POISON:
    case ActionParam::DEFENCE_VENOM:
    case ActionParam::DEFENCE_PARALYSIS:
    case ActionParam::DEFENCE_REST:
    case ActionParam::DEFENCE_RARIHOMA:
    case ActionParam::DEFENCE_RUKANAN:
    case ActionParam::DEFENCE_33:
    case ActionParam::DEFENCE_34:
    case ActionParam::DEFENCE_35:
        return true;
    case ActionParam::DEFENCE_SUKARA:
    case ActionParam::DEFENCE_ALL:
    case ActionParam::DEFENCE_HALF:
    case ActionParam::DEFENCE_SUCCESS_4TH:
    case ActionParam::DEFENCE_SUCCESS_6TH:
    case ActionParam::DEFENCE_SUCCESS_8TH:
    case ActionParam::DEFENCE_SUCCESS_3_4:
    case ActionParam::DEFENCE_SUCCESS_3_8:
    case ActionParam::DEFENCE_SUCCESS_5_8:
        return false;
    }
    return false;
}
