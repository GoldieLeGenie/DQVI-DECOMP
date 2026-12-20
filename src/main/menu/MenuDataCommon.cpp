#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/PlayerJob.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextHook.hpp"
#include "main/dss/DssUtils.hpp"

#pragma thumb on

inline dq6::level::PlayerJob* dq6::level::PlayerJob::getRecord(int index)
{
    return (PlayerJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

int menu::MenuDataCommon::getTacticsName(int tactics)
{
    int name = 0;
    switch (tactics) {
    case 0:
        name = 0xf5384;
        break;
    case 1:
        name = 0xf5385;
        break;
    case 2:
        name = 0xf5388;
        break;
    case 3:
        name = 0xf5386;
        break;
    case 4:
        name = 0xf5387;
        break;
    case 5:
        name = 0xf5389;
        break;
    }
    return name;
}

int menu::MenuDataCommon::getEquipKind(int index)
{
    int kind = 0;
    switch (index) {
    case 0:
        kind = 0xf52a8;
        break;
    case 1:
        kind = 0xf52a9;
        break;
    case 2:
        kind = 0xf52aa;
        break;
    case 3:
        kind = 0xf52ab;
        break;
    case 4:
        kind = 0xf52ac;
        break;
    }
    return kind;
}

int menu::MenuDataCommon::getAbilityKind(STATUS_INDEX index)
{
    int kind = 0;
    switch (index) {
    case ATTACK:
        kind = 0xf51f9;
        break;
    case DEFENCE:
        kind = 0xf51fa;
        break;
    case STRENGTH:
        kind = 0xf52fc;
        break;
    case AGILITY:
        kind = 0xf52fd;
        break;
    case PROTECTION:
        kind = 0xf52fe;
        break;
    case WISDOM:
        kind = 0xf52ff;
        break;
    case LUCK:
        kind = 0xf5300;
        break;
    case MAXHP:
        kind = 0xf5471;
        break;
    case MAXMP:
        kind = 0xf5472;
        break;
    }
    return kind;
}

int menu::MenuDataCommon::getStatus(int activeChara, STATUS_INDEX index, int noEquip)
{
    status::HaveStatusInfo* statusInfo = 0;
    status::PlayerData* playerData = 0;
    int status = 0;
    int max = 0;
    int effect;
    if (noEquip == true) {
        effect = 1;
    } else {
        effect = 0;
    }
    bool party = status::g_MenuStatusWork.ruidaMode_ == 0 ? true : false;
    if (party == true) {
        statusInfo = &MenuStatusInfo::getHaveStatusInfo(activeChara);
    } else {
        playerData = &MenuStatusInfo::getPlayerData(activeChara);
    }
    if (index == ATTACK) {
        max = 9999;
        status = party == true ? statusInfo->getAttack(effect) : playerData->getEquipAttack();
    }
    if (index == DEFENCE) {
        max = 9999;
        status = party == true ? statusInfo->getDefence(effect) : playerData->getEquipDefence();
    }
    if (index == STRENGTH) {
        max = 500;
        status = party == true ? statusInfo->getStrength(effect) : playerData->getEquipStrength();
    }
    if (index == AGILITY) {
        max = 500;
        status = party == true ? statusInfo->getAgility(effect) : playerData->getEquipAgility();
    }
    if (index == PROTECTION) {
        max = 500;
        status = party == true ? statusInfo->getProtection(effect) : playerData->getEquipProtection();
    }
    if (index == WISDOM) {
        max = 500;
        status = party == true ? statusInfo->getWisdom(effect) : playerData->getEquipWisdom();
    }
    if (index == LUCK) {
        max = 500;
        status = party == true ? statusInfo->getCool(effect) : playerData->getEquipCool();
    }
    if (index == NOWHP) {
        max = 999;
        if (party == true) {
            status = statusInfo->getHp();
        } else if (status::HaveStatusInfo::apathy_) {
            if (playerData->baseStatus_.hp_ == 0) {
                status = 0;
            } else {
                status = 1;
            }
        } else {
            status = playerData->baseStatus_.hp_;
        }
    }
    if (index == MAXHP) {
        max = 999;
        if (party == true) {
            status = statusInfo->getHpMax();
        } else if (status::HaveStatusInfo::apathy_) {
            status = 1;
        } else {
            status = playerData->baseStatus_.hpMax_;
        }
    }
    if (index == NOWMP) {
        max = 999;
        if (party == true) {
            status = statusInfo->getMp();
        } else if (status::HaveStatusInfo::apathy_) {
            status = 0;
        } else {
            status = playerData->baseStatus_.mp_;
        }
    }
    if (index == MAXMP) {
        max = 999;
        if (party == true) {
            status = statusInfo->getMpMax();
        } else if (status::HaveStatusInfo::apathy_) {
            status = 0;
        } else {
            status = playerData->baseStatus_.mpMax_;
        }
    }
    if (index == LEVEL) {
        max = 99;
        status = party == true ? statusInfo->haveStatus_.level_ : playerData->baseStatus_.level_;
    }
    if (index == EXP) {
        max = 0xffffff;
        status = party == true ? statusInfo->getExp() : playerData->baseStatus_.exp_;
    }
    return dss::clamp<int>(status, 0, max);
}

int menu::MenuDataCommon::getItemTypeMessageNo(int itemID)
{
    int message = 0xf52a8;
    switch (status::UseItem::getItemType(itemID)) {
    case 0:
        message = 0xf52a8;
        break;
    case 1:
        message += 1;
        break;
    case 2:
        message += 2;
        break;
    case 3:
        message += 3;
        break;
    case 4:
        message += 4;
        break;
    case 5:
        message += 5;
        break;
    case 6:
        message += 6;
        break;
    case 7:
        message += 7;
        break;
    case 8:
        message += 0xa;
        break;
    }
    return message;
}

int menu::MenuDataCommon::getItemCommentType(int itemID)
{
    int type = status::UseItem::getCommentType(itemID);
    switch (type) {
    case 0:
        return 0xf52f1;
    case 1:
        return 0xf52b7;
    case 2:
        return 0xf52b8;
    case 3:
        return 0xf52b9;
    case 4:
        return 0xf52ba;
    case 5:
        return 0xf52bb;
    case 6:
        return 0xcc359;
    case 7:
        return 0xcc35b;
    case 8:
        return 0xcc35d;
    case 9:
        return 0xcc35f;
    case 11:
        return 0xf5300;
    }
    return type;
}

int menu::MenuDataCommon::getCareerParam(int activeChara)
{
    int career = MenuStatusInfo::getPlayerCareer(activeChara);
    if (MenuStatusInfo::isPlayerType(activeChara, (MenuStatusInfo::PLAYER_TYPE)5) == true) {
        return career + 0x60000000;
    }
    return career - 0x20000000;
}

int menu::MenuDataCommon::getPlayerJobParam(int playerIndex, DQ6_PLAYER_JOB job)
{
    int param = 0;
    switch (job) {
    case 1:
        param = 0xf59b1;
        break;
    case 2:
        param = 0xf59b2;
        break;
    case 3:
        param = 0xf59b3;
        break;
    case 4:
        param = 0xf59b4;
        break;
    case 5:
        param = 0xf59b5;
        break;
    case 6:
        param = 0xf59b6;
        break;
    case 7:
        param = 0xf59b7;
        break;
    case 8:
        param = 0xf59b8;
        break;
    case 9:
        param = 0xf59b9;
        break;
    case 10:
        param = 0xf59ba;
        break;
    case 11:
        param = 0xf59bb;
        break;
    case 12:
        param = 0xf59bc;
        break;
    case 13:
        param = 0xf59bd;
        break;
    case 14:
        param = 0xf59be;
        break;
    case 15:
        param = 0xf59bf;
        break;
    case 16:
        param = 0xf59c0;
        break;
    case 17:
        param = 0xf59c1;
        break;
    case 18:
        param = 0xf59c2;
        break;
    }
    if (UserExtractWordHook::getPlayerSex(playerIndex) == 1) {
        param += 0xc8;
    }
    return param;
}

int menu::MenuDataCommon::getPlayerJobLevelParam(int playerIndex, DQ6_PLAYER_JOB job, int level)
{
    dq6::level::PlayerJob* data = dq6::level::PlayerJob::getRecord(job);
    int param = 0xf59b0;
    switch (level) {
    case 1:
        param += data->titleLevel1;
        break;
    case 2:
        param += data->titleLevel2;
        break;
    case 3:
        param += data->titleLevel3;
        break;
    case 4:
        param += data->titleLevel4;
        break;
    case 5:
        param += data->titleLevel5;
        break;
    case 6:
        param += data->titleLevel6;
        break;
    case 7:
        param += data->titleLevel7;
        break;
    case 8:
        param += data->titleLevel8;
        break;
    }
    if (UserExtractWordHook::getPlayerSex(playerIndex) == 1) {
        param += 0xc8;
    }
    return param;
}

int menu::MenuDataCommon::getPlayerCondition(int activeChara)
{
    bool female = MenuStatusInfo::getPlayerSex(activeChara) == 0x110 ? true : false;
    int condition = 0;
    if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)1)) {
        if (female == true) {
            condition = 0xf520d;
        } else {
            condition = 0xf5203;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)10)) {
        if (female == true) {
            condition = 0xf520e;
        } else {
            condition = 0xf5204;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)6)) {
        if (female == true) {
            condition = 0xf520f;
        } else {
            condition = 0xf5205;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)9)) {
        if (female == true) {
            condition = 0xf5210;
        } else {
            condition = 0xf5206;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)4)) {
        if (female == true) {
            condition = 0xf5214;
        } else {
            condition = 0xf520a;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)7)) {
        if (female == true) {
            condition = 0xf5212;
        } else {
            condition = 0xf5208;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)8)) {
        if (female == true) {
            condition = 0xf5213;
        } else {
            condition = 0xf5209;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)3)) {
        if (female == true) {
            condition = 0xf5211;
        } else {
            condition = 0xf5207;
        }
    } else if (MenuStatusInfo::isPlayerCondition(activeChara, (MenuStatusInfo::PLAYER_CONDITION)5)) {
        if (female == true) {
            condition = 0xf5215;
        } else {
            condition = 0xf520b;
        }
    }
    return condition;
}

int menu::MenuDataCommon::getStatusIndex(int itemID)
{
    int index = 0;
    switch (status::UseItem::getItemType(itemID)) {
    case 0:
        index = 0;
        break;
    case 1:
    case 2:
    case 3:
        index = 1;
        break;
    case 4:
        switch (status::UseItem::getEquipType(itemID)) {
        case 2:
            index = 2;
            break;
        case 0:
            index = 0;
            break;
        case 1:
            index = 1;
            break;
        case 4:
            index = 5;
            break;
        case 3:
            index = 3;
            break;
        }
        break;
    }
    return index;
}

bool menu::MenuDataCommon::isRuraEnable(int index)
{
    int type = g_Global.getFieldType();
    if (index == 0x26) {
        if (type == 3) {
            return false;
        }
        return g_AreaFlag.check(0x26);
    }
    switch (type) {
    case 0:
        if (index < 1 || index > 0xe) {
            return false;
        }
        break;
    case 1:
    case 2:
        if (index <= 0xe || index > 0x21) {
            return false;
        }
        break;
    case 3:
        if (index <= 0x21 || index > 0x25) {
            return false;
        }
        break;
    }
    return g_AreaFlag.check(index);
}

int menu::MenuDataCommon::getRuraCount()
{
    int count = 0;
    for (int i = 1; i < 0x27; i++) {
        if (isRuraEnable(i) == true) {
            count++;
        }
    }
    return count;
}

void menu::MenuDataCommon::splitString3Line(char* line1, char* line2, char* line3, char* src)
{
    dss::strcpy(line1, src);
    *line2 = 0;
    *line3 = 0;
}
