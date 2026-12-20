#pragma ipa file
#include "main/profile/Profile.hpp"
#include "main/btl/Encount.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/SlimeCurlingData.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }
inline unsigned short status::BattleResult::getMonsterCount(int index) { return result_[index].monsterCount_; }
inline unsigned short status::BattleResult::getMonsterItemCount(int index) { return result_[index].itemCount_; }
inline unsigned char status::BattleResult::getMonsterLevel(int index) { return result_[index].level_; }
inline void status::BattleResult::setMonsterCount(int index, unsigned short count) { result_[index].monsterCount_ = count; }
inline void status::BattleResult::setMonsterItemCount(int index, unsigned short count) { result_[index].itemCount_ = count; }
inline void status::BattleResult::setMonsterLevel(int index, unsigned char level) { result_[index].level_ = level; }

void profile::Profile::collect_PROFILE_SYSTEM(int no, int type)
{
    pSYSTEM->VER = 0x363fcf86;
    pSYSTEM->CHECKSUM = 0;
    pSYSTEM->UNIQUEID = status::g_Game.getUniqueID();
    pSYSTEM->padPosSize = 0;
    if (no != 3) {
        status::g_StageInfo.profileBank_ = no;
        pSYSTEM->BOOKNO = no;
    } else {
        pSYSTEM->BOOKNO = status::g_StageInfo.profileBank_;
    }
    pSYSTEM->SAVETYPE = type;
    if (g_AreaFlag.check(0x320)) {
        pSYSTEM->CLEAR = 1;
    } else {
        pSYSTEM->CLEAR = 0;
    }
    pSYSTEM->PROTECT_ERROR_MARK[0] = 0;
    pSYSTEM->PROTECT_ERROR_MARK[1] = 0;
    pSYSTEM->PROTECT_ERROR_MARK[2] = 0;
    pSYSTEM->PROTECT_ERROR_MARK[3] = 0;
}

void profile::Profile::collect_PROFILE_LOCATION()
{
    dss::Fix32Vector3 pos = cmn::g_cmnPartyInfo.position_;
    short dir = cmn::g_cmnPartyInfo.dirIdx_;
    pLOCATION->PARTY_X = pos.vx.value;
    pLOCATION->PARTY_Y = pos.vy.value;
    pLOCATION->PARTY_Z = pos.vz.value;
    pLOCATION->PARTY_D = dir;
    if (utl::PartUtility::isTownPart() == true) {
        pLOCATION->PART_TYPE = 0;
        pLOCATION->FIELDTYPE = 0;
    }
    if (utl::PartUtility::isFieldPart() == true) {
        pLOCATION->PART_TYPE = 1;
        pLOCATION->FIELDTYPE = g_Global.getFieldType();
    }
    dss::memset(pLOCATION->RESTART, 0, sizeof(pLOCATION->RESTART));
    dss::memset(pLOCATION->CHURCH, 0, sizeof(pLOCATION->CHURCH));
    {
        char* rmap = NULL;
        char* cmap = status::g_StageAttribute.getMapName();
        if (cmap == NULL) {
            cmap = "";
        }
        if (dss::strcmp(cmap, "s40uf1") == 0) {
            cmap = "s40uout";
        }
        if (rmap == NULL) {
            rmap = cmap;
        }
        dss::strcpy_s((char*)pLOCATION->CHURCH, 16, rmap);
        dss::strcpy_s((char*)pLOCATION->RESTART, 16, cmap);
    }
    pLOCATION->RIDEON_TYPE = cmn::g_cmnPartyInfo.rideOnType_;
    dss::memcpy(pLOCATION->VEHICLE, &g_Vehicle, sizeof(pLOCATION->VEHICLE));
    pLOCATION->RETURN_CHURCH = status::g_StageInfo.returnChurchData_;
    pLOCATION->LOAD_CHURCH = status::g_StageInfo.loadChurchData_;
    {
        char* cmap = status::g_StageAttribute.getMapName();
        if (cmap == NULL) {
            cmap = "";
        }
        if (dss::strcmp(cmap, "s40uf1") == 0) {
            pLOCATION->LOAD_CHURCH = 0x27;
        }
    }
    pLOCATION->ENTRANCE_LINK_INDEX = status::g_StageInfo.unknown1E0_[1];
    pLOCATION->ENTRANCE_MAP_ID = status::g_StageInfo.unknown1E0_[2];
    pLOCATION->FIELD_CHANGE = status::g_StageInfo.fieldChangeIndex_;
}

void profile::Profile::collect_PROFILE_ASSETS()
{
    pASSETS->HAVING_GOLD = status::g_Party.gold_;
    pASSETS->BANK_GOLD = status::g_Party.bankMoney_;
    pASSETS->CASINO_TOKEN = status::g_Party.casinoCoin_;
    pASSETS->PLAYER_MEDAL = status::g_Party.playerMedalCoin_;
    pASSETS->KINGS_MEDAL = status::g_Party.medalCoin_;
    pASSETS->BASHA = status::g_Party.carriage_;
    status::HaveItemSack& hisack = status::g_Party.haveItemSack_;
    for (int i = 0; i < 258; i++) {
        int NO = hisack.getItem(i);
        int NUM = hisack.getItemCount(i);
        if (NUM > 99) {
            NUM = 99;
        }
        pASSETS->SACKITEM[i] = NO;
        pASSETS->SACKCOUNT[i] = NUM;
    }
    dss::strcpy_s(pASSETS->SACK_NAME, sizeof(pASSETS->SACK_NAME), hisack.name_);
    pASSETS->CURSED_NAME = hisack.cursedName_;
    {
        status::PartyStatusData& partystatusdata = status::g_Party.partyStatusData_;
        for (int i = 0; i < 10; i++) {
            status::PlayerStatus& playerstatus = partystatusdata.getPlayerStatusForCtrl(i);
            if (partystatusdata.playerStatusFlag_[i].flag_) {
                pASSETS->ALL_MEMBER[i] = playerstatus.getHaveStatusInfo().getHaveStatus().playerIndex_;
                pASSETS->ALL_MEMBER_FLAG[i] = partystatusdata.playerStatusFlag_[i].flag_;
            } else {
                pASSETS->ALL_MEMBER[i] = 0;
                pASSETS->ALL_MEMBER_FLAG[i] = 0;
            }
        }
        for (int i = 0; i < 4; i++) {
            pASSETS->OUTSIDE_MEMBER[i] = partystatusdata.getOutsideOrder(i);
        }
        for (int i = 0; i < 7; i++) {
            pASSETS->INSIDE_MEMBER[i] = partystatusdata.getInsideOrder(i);
        }
        for (int i = 0; i < 2; i++) {
            int backside = (short)partystatusdata.getBacksideOrder(i);
            pASSETS->BACKSIDE_MEMBER[i] = backside;
            pASSETS->BACKSIDE_MEMBER_CHARINDEX[i] = 0;
            if (backside != -1) {
                status::PlayerStatus& player = partystatusdata.getPlayerStatusForCtrl(backside);
                pASSETS->BACKSIDE_MEMBER_CHARINDEX[i] = player.getHaveStatusInfo().getHaveStatus().getCharaIndex();
            }
        }
    }
    dss::memcpy(pASSETS->HERO_NAME, status::g_Story.heroName_, sizeof(pASSETS->HERO_NAME));
}

void profile::Profile::collect_PROFILE_PARTY()
{
    pPARTY->OPTION_SACK_SORT = g_Option.getSackSort();
    pPARTY->OPTION_BGM_VOLUME = g_Option.getBgmVolume();
    pPARTY->OPTION_SEVOLUME = g_Option.getSeVolume();
    pPARTY->OPTION_BATTLE_SPEED = g_Option.getBattleSpeed();
    ProfileUtility::collectGameFlag(pPARTY->GLOBALFLAG, &g_AreaFlag);
    if (pSYSTEM->SAVETYPE == SAVETYPE_INTERVAL) {
        for (int i = 0; i < 128; i++) {
            pPARTY->AREAFLAG[i] = 0;
        }
    } else {
        ProfileUtility::collectGameFlag(pPARTY->AREAFLAG, &g_LocalFlag);
    }
    pPARTY->STORY_FLAG = status::g_Story.flag_.flag_;
    pPARTY->STORY_CHAPTER_NO = status::g_Story.chapter_;
    pPARTY->PLAY_TIME = status::g_Game.getPlayTime();
    status::g_StageInfo.collectMapFlag((SAVETYPE)pSYSTEM->SAVETYPE, pPARTY);
    pPARTY->ARENA_WINNING = status::g_SlimeArenaData.winningFlag_;
    pPARTY->ARENA_CHAMPION = status::g_SlimeArenaData.championIndex_;
    pPARTY->CURLING_PLAY_FLAG = status::g_SlimeCurlingData.playFlag_;
    for (int i = 0; i < 6; i++) {
        pPARTY->CURLING_MAX_SCORE[i] = status::g_SlimeCurlingData.getMaxScore(i);
    }
    pPARTY->CURLING_PLAY_COUNT = status::g_SlimeCurlingData.playCount_;
    pPARTY->INFO_TOHEROS = status::StatusChange::getToherosInfo();
    pPARTY->INFO_SINOBIASI = status::StatusChange::getSinobiasiInfo();
    pPARTY->ATTR_TORAMANA = status::StageAttribute::toramana_;
    pPARTY->NO_ENCOUNT_FLAG = btl::Encount::getSingleton()->enable_;
    for (int i = 0; i < 30; i++) {
        pPARTY->NAME_INDEX[i] = status::PlayerDataAll::nameIndex_[i];
    }
    for (int i = 0; i < 60; i++) {
        pPARTY->DREAM_CHARACTER[i] = status::g_DreamStatus.characterFlag_[i];
    }
    for (int i = 0; i < 64; i++) {
        pPARTY->DREAM_PLACE[i] = status::g_DreamStatus.placeFlag_[i];
    }
    pPARTY->SURECHIGAI_COUNT = status::g_DreamStatus.surechigaiCount_;
    pPARTY->SURECHIGAI_ALL_COUNT = status::g_DreamStatus.surechigaiAllCount_;
    pPARTY->SURECHIGAI_SEND_COUNT = status::g_DreamStatus.surechigaiSendCount_;
    pPARTY->DREAM_13D7 = status::g_DreamStatus.admissionMessage_;
    pPARTY->OLD_DENOMINATOR = status::g_DreamStatus.oldDenominator_;
    pPARTY->DREAM_13D8 = status::g_DreamStatus.oldNumerator_;
    for (int i = 0; i < 8; i++) {
        pPARTY->DAY_COUNTER[i] = cmn::g_CommonCounterInfo.dayCounter_[i];
    }
    pPARTY->APATHY = status::HaveStatusInfo::apathy_;
}

void profile::Profile::collect_PROFILE_PLAYER()
{
    status::g_Party.store();
    PROFILE_PLAYER* pP = pPLAYER;
    int i = 0;
    for (int k = 0; k < 30; k++) {
        pP[k].PDA_INDEX = i;
    }
    for (i = 0; i < 30; i++) {
        status::PlayerData& pd = status::PlayerDataAll::playerData_[i];
        int j;
        status::HaveAction& ha = pd.haveAction_;
        status::HaveJob& hj = pd.haveJob_;
        status::HaveItem& hi = pd.haveItem_;
        unsigned char flag = status::PlayerDataAll::playerFlag_[i].flag_;
        int valid = 0;              // DQ VI: the PlayerDataAll entries kept in the save
        switch (i) {
        case 1: valid = 1; break;
        case 2: valid = 1; break;
        case 3: valid = 1; break;
        case 4: valid = 1; break;
        case 5: valid = 1; break;
        case 6: valid = 1; break;
        case 7: valid = 1; break;
        case 8: valid = 1; break;
        case 9: valid = 1; break;
        case 11: valid = 1; break;
        case 23: valid = 1; break;
        case 24: valid = 1; break;
        case 25: valid = 1; break;
        case 26: valid = 1; break;
        case 27: valid = 1; break;
        case 28: valid = 1; break;
        case 29: valid = 1; break;
        }
        if (!valid) {
            continue;
        }
        convertUtf8ToSjisWork(pd.name_);
        pP->PDA_INDEX = i;
        pP->FLAG = flag;
        pP->INDEX = pd.index_;
        ProfileUtility::nameCopy(pP->NAME, sizeof(pP->NAME), (unsigned char*)pd.name_);
        pP->NAME_CHANGED = pd.nameChanged_;
        pP->SEX = pd.nameBasedSex_;
        pP->COMMAND = pd.command_;
        pP->STATUS_FLAG = pd.flag_.flag_;
        pP->EXP = pd.baseStatus_.exp_;
        pP->STRENGTH = pd.baseStatus_.strength_;
        pP->PROTECTION = pd.baseStatus_.protection_;
        short hp;
        if (status::HaveStatusInfo::apathy_) {
            if (pd.baseStatus_.hp_ == 0) {
                hp = 0;
            } else {
                hp = 1;
            }
        } else {
            hp = pd.baseStatus_.hp_;
        }
        pP->HP = hp;
        pP->HPMAX = pd.baseStatus_.hpMax_;
        pP->HPMAXORG = pd.baseStatus_.hpMaxOrg_;
        short mp;
        if (status::HaveStatusInfo::apathy_) {
            mp = 0;
        } else {
            mp = pd.baseStatus_.mp_;
        }
        pP->MP = mp;
        pP->MPMAX = pd.baseStatus_.mpMax_;
        pP->MPMAXORG = pd.baseStatus_.mpMaxOrg_;
        pP->AGILITY = pd.baseStatus_.agility_;
        pP->WISDOM = pd.baseStatus_.wisdom_;
        pP->COOL = pd.baseStatus_.cool_;
        pP->LEVEL = pd.baseStatus_.level_;
        for (j = 0; j < 12; j++) {
            status::ItemData& item = hi.itemArray_[j];
            pP->ITEM[j] = item.index_;
            if (item.isEquipment()) {
                pP->ITEM[j] |= 0x8000;
            }
        }
        dss::memcpy(pP->BATTLE_ACTION, &ha.battleAction_, sizeof(pP->BATTLE_ACTION));
        dss::memcpy(pP->NORMAL_ACTION, &ha.normalAction_, sizeof(pP->NORMAL_ACTION));
        dss::memcpy(pP->ACTION, &ha.action_, sizeof(pP->ACTION));
        pP->JOB = hj.job_;
        for (int k = 0; k < 19; k++) {
            pP->JOB_LEVEL[k] = hj.level_[k];
            pP->JOB_BATTLE_COUNT[k] = hj.battleCount_[k];
        }
        pP++;
    }
}

void profile::Profile::collect_PROFILE_MONSTER()
{
    PROFILE_MONSTER* pm = pMONSTER;
    for (int i = 0; i < 197; i++) {
        pm->KILL = status::g_BattleResult.getMonsterCount(i);
        pm->ITEMCOUNT = status::g_BattleResult.getMonsterItemCount(i);
        pm->LEVEL = status::g_BattleResult.getMonsterLevel(i);
        pm->ENCOUNT = status::g_BattleResult.isMonsterEncount(i);
        pm++;
    }
}

void profile::Profile::deliver_PROFILE_SYSTEM()
{
    status::g_StageInfo.profileBank_ = pSYSTEM->BOOKNO;
    status::g_StageInfo.unknown1F8_ = pSYSTEM->SAVETYPE;
    status::g_Game.setUniqueID(pSYSTEM->UNIQUEID);
}

void profile::Profile::deliver_PROFILE_LOCATION()
{
    cmn::g_cmnPartyInfo.rideOnType_ = pLOCATION->RIDEON_TYPE;
    dss::memcpy(&g_Vehicle, pLOCATION->VEHICLE, sizeof(pLOCATION->VEHICLE));
    status::g_StageInfo.returnChurchData_ = pLOCATION->RETURN_CHURCH;
    status::g_StageInfo.loadChurchData_ = pLOCATION->LOAD_CHURCH;
    status::g_StageInfo.unknown1E0_[1] = pLOCATION->ENTRANCE_LINK_INDEX;
    status::g_StageInfo.unknown1E0_[2] = pLOCATION->ENTRANCE_MAP_ID;
    status::g_StageInfo.setFieldChange(pLOCATION->FIELD_CHANGE);
}

void profile::Profile::deliverFinish()
{
    int type = pSYSTEM->SAVETYPE;
    if (type == SAVETYPE_CHURCH) {
        status::g_StageInfo.loadChurch();
        status::g_StageAttribute.timestop_ = 1;
        g_StageTemporary.returnGame_ = 1;
        return;
    }
    if (type == SAVETYPE_INTERVAL && pSYSTEM->CLEAR) {
        status::g_StageInfo.loadChurch();
        status::g_StageAttribute.timestop_ = 1;
        g_StageTemporary.returnGame_ = 1;
        return;
    }
    if (type == SAVETYPE_RESUME) {
        g_StageTemporary.returnGame_ = 2;
    }
    dss::Fix32Vector3 pos;
    pos.vx.value = pLOCATION->PARTY_X;
    pos.vy.value = pLOCATION->PARTY_Y;
    pos.vz.value = pLOCATION->PARTY_Z;
    short dir = pLOCATION->PARTY_D;
    if (pLOCATION->PART_TYPE == 0) {
        cmn::g_BasicMapLink.setDirectLinkTownPosition(dq6::level::g_LevelDataUtility.getMapNameIdByName((char*)pLOCATION->RESTART), pos, dir);
    } else if (pLOCATION->PART_TYPE == 1) {
        cmn::g_BasicMapLink.setDirectFieldPosition(pLOCATION->FIELDTYPE, pos, 4);
    }
}

void profile::Profile::deliver_PROFILE_ASSETS()
{
    status::g_Party.setGold(pASSETS->HAVING_GOLD);
    status::g_Party.setBankMoney(pASSETS->BANK_GOLD);
    status::g_Party.setCasinoCoin(pASSETS->CASINO_TOKEN);
    status::g_Party.setPlayerMedalCoin(pASSETS->PLAYER_MEDAL);
    status::g_Party.setMedalCoin(pASSETS->KINGS_MEDAL);
    status::g_Party.carriage_ = pASSETS->BASHA;
    status::HaveItemSack& hisack = status::g_Party.haveItemSack_;
    hisack.clear();
    for (int i = 0; i < 258; i++) {
        hisack.add(pASSETS->SACKITEM[i], pASSETS->SACKCOUNT[i]);
    }
    hisack.setNameString(pASSETS->SACK_NAME);
    hisack.cursedName_ = pASSETS->CURSED_NAME;
    status::PartyStatusData& partystatusdata = status::g_Party.partyStatusData_;
    for (int i = 0; i < 8; i++) {
        partystatusdata.playerStatusFlag_[i].clear();
    }
    for (int i = 0; i < 4; i++) {
        partystatusdata.setOutsideOrder(i, -1);
    }
    for (int i = 0; i < 7; i++) {
        partystatusdata.setInsideOrder(i, -1);
    }
    for (int i = 0; i < 2; i++) {
        partystatusdata.setBacksideOrder(i, -1);
    }
    status::g_Story.setDefaultHeroName(pASSETS->HERO_NAME);
}

void profile::Profile::deliver_PROFILE_PARTY()
{
    g_Option.setSackSort(pPARTY->OPTION_SACK_SORT);
    g_Option.setBgmVolume(pPARTY->OPTION_BGM_VOLUME);
    g_Option.setSeVolume(pPARTY->OPTION_SEVOLUME);
    g_Option.setBattleSpeed(pPARTY->OPTION_BATTLE_SPEED);
    g_AreaFlag.clear();
    g_LocalFlag.clear();
    g_GlobalFlag.clear();
    ProfileUtility::deliverGameFlag(&g_AreaFlag, pPARTY->GLOBALFLAG);
    ProfileUtility::deliverGameFlag(&g_LocalFlag, pPARTY->AREAFLAG);
    status::g_Story.flag_.flag_ = pPARTY->STORY_FLAG;
    status::g_Story.chapter_ = pPARTY->STORY_CHAPTER_NO;
    status::g_Game.setPlayTime(pPARTY->PLAY_TIME);
    status::g_StageInfo.deliverMapFlag((SAVETYPE)pSYSTEM->SAVETYPE, pPARTY);
    status::g_SlimeArenaData.winningFlag_ = pPARTY->ARENA_WINNING;
    status::g_SlimeArenaData.championIndex_ = pPARTY->ARENA_CHAMPION;
    status::g_SlimeCurlingData.playFlag_ = pPARTY->CURLING_PLAY_FLAG;
    for (int i = 0; i < 6; i++) {
        status::g_SlimeCurlingData.setMaxScore(i, pPARTY->CURLING_MAX_SCORE[i]);
    }
    status::g_SlimeCurlingData.playCount_ = pPARTY->CURLING_PLAY_COUNT;
    status::StatusChange::setToherosInfo(pPARTY->INFO_TOHEROS);
    status::StatusChange::setSinobiasiInfo(pPARTY->INFO_SINOBIASI);
    status::StageAttribute::toramana_ = pPARTY->ATTR_TORAMANA;
    btl::Encount::getSingleton()->setEnable(pPARTY->NO_ENCOUNT_FLAG);
    for (int i = 0; i < 30; i++) {
        status::PlayerDataAll::nameIndex_[i] = pPARTY->NAME_INDEX[i];
    }
    for (int i = 0; i < 60; i++) {
        status::g_DreamStatus.characterFlag_[i] = pPARTY->DREAM_CHARACTER[i];
    }
    for (int i = 0; i < 64; i++) {
        status::g_DreamStatus.placeFlag_[i] = pPARTY->DREAM_PLACE[i];
    }
    status::g_DreamStatus.setSurechigaiCount(pPARTY->SURECHIGAI_COUNT);
    status::g_DreamStatus.setSurechigaiAllCount(pPARTY->SURECHIGAI_ALL_COUNT);
    status::g_DreamStatus.setSurechigaiSendCount(pPARTY->SURECHIGAI_SEND_COUNT);
    status::g_DreamStatus.admissionMessage_ = pPARTY->DREAM_13D7;
    status::g_DreamStatus.setOldDenominator(pPARTY->OLD_DENOMINATOR);
    status::g_DreamStatus.oldNumerator_ = pPARTY->DREAM_13D8;
    for (int i = 0; i < 8; i++) {
        cmn::g_CommonCounterInfo.dayCounter_[i] = pPARTY->DAY_COUNTER[i];
    }
    status::HaveStatusInfo::apathy_ = pPARTY->APATHY;
}

void profile::Profile::deliver_PROFILE_PLAYER()
{
    PROFILE_PLAYER* pP = pPLAYER;
    for (int i = 0; i < 30; i++, pP++) {
        int index = pP->PDA_INDEX;
        if (index == 0) {
            continue;
        }
        status::PlayerData& pd = status::PlayerDataAll::playerData_[index];
        status::PlayerDataAll::playerFlag_[index].flag_ = pP->FLAG;
        int j;
        status::HaveAction& ha = pd.haveAction_;
        status::HaveJob& hj = pd.haveJob_;
        status::HaveItem& hi = pd.haveItem_;
        pd.setNameString((char*)pP->NAME);
        pd.nameChanged_ = pP->NAME_CHANGED;
        pd.nameBasedSex_ = pP->SEX;
        pd.command_ = pP->COMMAND;
        pd.flag_.flag_ = pP->STATUS_FLAG;
        pd.baseStatus_.exp_ = pP->EXP;
        pd.baseStatus_.setStrength(pP->STRENGTH);
        pd.baseStatus_.setProtection(pP->PROTECTION);
        pd.baseStatus_.setHp(pP->HP);
        pd.baseStatus_.setHpMax(pP->HPMAX);
        pd.baseStatus_.setHpMaxOrg(pP->HPMAXORG);
        pd.baseStatus_.setMp(pP->MP);
        pd.baseStatus_.setMpMax(pP->MPMAX);
        pd.baseStatus_.setMpMaxOrg(pP->MPMAXORG);
        pd.baseStatus_.setAgility(pP->AGILITY);
        pd.baseStatus_.setWisdom(pP->WISDOM);
        pd.baseStatus_.setCool(pP->COOL);
        pd.baseStatus_.level_ = pP->LEVEL;
        if (pP->PDA_INDEX == 11) {
            continue;
        }
        hi.clear();
        for (j = 0; j < 12; j++) {
            unsigned short no = pP->ITEM[j];
            status::ItemData& item = hi.itemArray_[j];
            int index = no & 0x7fff;
            int equip = no & 0x8000;
            item.index_ = index;
            if (index == 0) {
                item.count_ = 0;
            } else {
                item.count_ = 1;
            }
            if (equip) {
                item.setEquipment(true);
            }
        }
        pd.haveAction_.loadLevelup(pP->LEVEL, 0, 0);
        dss::memcpy(&ha.battleAction_, pP->BATTLE_ACTION, sizeof(pP->BATTLE_ACTION));
        dss::memcpy(&ha.normalAction_, pP->NORMAL_ACTION, sizeof(pP->NORMAL_ACTION));
        dss::memcpy(&ha.action_, pP->ACTION, sizeof(pP->ACTION));
        hj.clear();
        hj.job_ = (DQ6_PLAYER_JOB)pP->JOB;
        for (int k = 0; k < 19; k++) {
            hj.level_[k] = pP->JOB_LEVEL[k];
            hj.battleCount_[k] = pP->JOB_BATTLE_COUNT[k];
        }
    }
}

void profile::Profile::deliver_PROFILE_MONSTER()
{
    PROFILE_MONSTER* pm = pMONSTER;
    for (int i = 0; i < 197; i++) {
        status::g_BattleResult.setMonsterCount(i, pm->KILL);
        status::g_BattleResult.setMonsterItemCount(i, pm->ITEMCOUNT);
        status::g_BattleResult.setMonsterLevel(i, pm->LEVEL);
        status::g_BattleResult.setMonsterEncount(i, pm->ENCOUNT);
        pm++;
    }
}
