#pragma ipa file
#include "main/text/TextHook.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/UseItem.hpp"

inline bool status::HaveStatusInfo::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)haveStatus_.playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

TextHook gTextHook;

#pragma thumb on

int TextHook::extractDefaultText(char* text, int size, int id, int param)
{
    int result = 0;
    unsigned int accessMode = status::g_Party.getAccessMode();
    status::g_Party.setNormalMode();
    checkPlayer();
    if (extractDefaultTextTest(text, size, id, param)) {
        result = 1;
    } else if (extractDefaultTextString(text, size, id, param)) {
        result = 1;
    } else if (extractDefaultTextNumber(text, size, id, param)) {
        result = 1;
    }
    status::g_Party.setAccessMode(accessMode);
    return result;
}

int TextHook::extractDefaultTextTest(char* text, int size, int id, int param)
{
    switch (id) {
    case 0x1a:
        return 1;
    case 0x1c:
    case 0x8f: {
        const char* str = "----";
        if (status::g_DreamStatus.playerDream_.isDream_ == 1) {
            unsigned char* name = (unsigned char*)status::g_DreamStatus.playerDream_.author_;
            if (name[0] != 0 && name[0] != 0xff) {
                str = (const char*)name;
            }
        }
        dss::strcpy_s(text, size, str);
        return 1;
    }
    }
    return 0;
}

int TextHook::extractDefaultTextString(char* text, int size, int id, int param)
{
    char buffer[0x200];
    char number[0x200];
    switch (id) {
    case 9:
        extractParty(text, size, 1);
        return 1;
    case 0xc8:
        extractParty(text, size, 2);
        return 1;
    case 0xc9:
        extractParty(text, size, 3);
        return 1;
    case 0xcb:
        extractParty(text, size, 4);
        return 1;
    case 0xca:
        extractParty(text, size, 5);
        return 1;
    case 0xcc:
        extractParty(text, size, 6);
        return 1;
    case 0xcd:
        extractParty(text, size, 7);
        return 1;
    case 0xce:
        extractParty(text, size, 8);
        return 1;
    case 0xcf:
        extractParty(text, size, 9);
        return 1;
    case 0xd0:
        extractParty(text, size, 0x17);
        return 1;
    case 0xd1:
        extractParty(text, size, 0x18);
        return 1;
    case 0xd2:
        extractParty(text, size, 0x19);
        return 1;
    case 0xd3:
        extractParty(text, size, 0x1a);
        return 1;
    case 0xd4:
        extractParty(text, size, 0x1b);
        return 1;
    case 0xd5:
        extractParty(text, size, 0x1c);
        return 1;
    case 0xd6:
        extractParty(text, size, 0x1d);
        return 1;
    case 0x16:
        for (int i = 0; i < equipable_pc_count_; i++) {
            const char* delimiter = "";
            if (i > 0) {
                delimiter = equipable_pc_delimiter1_;
            }
            if (i + 1 == equipable_pc_count_) {
                delimiter = equipable_pc_delimiter2_;
            }
            if (i == 0) {
                delimiter = "";
            }
            dss::strcat_s(text, size, delimiter);
            if (TextAPI::m_lang == 0 && i == 4) {
                dss::strcat_s(text, size, "\n\t");
            }
            extractParty(buffer, sizeof(buffer), equipable_pc_list_[i]);
            dss::strcat_s(text, size, buffer);
        }
        if (TextAPI::m_lang == 0) {
            if (equipable_pc_count_ == 4) {
                dss::strcat_s(text, size, "\n");
            }
            if (equipable_pc_count_ == 8) {
                dss::strcat_s(text, size, "\n");
            }
        }
        return 1;
    case 0xb:
        extractParty(text, size, leaderpc_);
        return 1;
    case 0xc:
        extractParty(text, size, leader_);
        return 1;
    case 0xe:
        extractParty(text, size, mostheroic_);
        return 1;
    case 0x8c:
        extractParty(text, size, 0x1f);
        return 1;
    case 0x6c: {
        int low = raceResultA_ + 1;
        int high = raceResultB_ + 1;
        int max = high;
        if (low > high) {
            max = low;
            low = high;
        }
        dss::sprintf_s(number, sizeof(number), "%d-%d", low, max);
        translateText(g_widthTable[0], g_widthTable[1], text, size, number);
        return 1;
    }
    case 0xec:
        return extractSister(text, size);
    case 0xee:
        return extractArmor(text, size);
    case 0xe0:
        extractParty(text, size, status::g_SlimeArenaData.championIndex_);
        return 1;
    case 0xda: {
        int rank = status::g_SlimeArenaData.getMoreThanRank();
        int messages[] = {0, 0xf5571, 0xf5572, 0xf5573, 0xf5574, 0xf5575, 0xf5576, 0xf5577};
        g_text_extractor.extractText(text, size, 0x10000000, messages[rank]);
        return 1;
    }
    case 0xe1: {
        int index = DssRand::rand(5);
        int messages[] = {0xf4a14, 0xf4a18, 0xf4abd, 0xf4ab0, 0xf4abb};
        g_text_extractor.extractText(text, size, 0x10000000, messages[index]);
        return 1;
    }
    }
    return 0;
}

int TextHook::extractDefaultTextNumber(char* text, int size, int id, int param)
{
    switch (id) {
    case 0x29:
        extractNumber(text, size, status::g_Party.gold_);
        return 1;
    case 0x4a:
        extractNumber(text, size, status::g_BattleResult.battleTurnCount_);
        return 1;
    }
    return 0;
}

void TextHook::resetEQUIPABLE_PC()
{
    const char* delimiter1 = "";
    const char* delimiter2 = "";
    switch (TextAPI::m_lang) {
    case 0:
        delimiter1 = "\xe3\x80\x80";
        delimiter2 = "\xe3\x80\x80";
        break;
    case 1:
        delimiter1 = ", ";
        delimiter2 = " and ";
        break;
    case 2:
        delimiter1 = ", ";
        delimiter2 = " et ";
        break;
    case 3:
        delimiter1 = ", ";
        delimiter2 = " und ";
        break;
    case 4:
        delimiter1 = ", ";
        delimiter2 = " e ";
        break;
    case 5:
        delimiter1 = ", ";
        delimiter2 = " y ";
        break;
    }
    equipable_pc_count_ = 0;
    for (int i = 0; i < EQUIPABLE_PC_MAXCOUNT; i++) {
        equipable_pc_list_[i] = -1;
    }
    equipable_pc_delimiter1_ = delimiter1;
    equipable_pc_delimiter2_ = delimiter2;
}

void TextHook::setEQUIPABLE_PC(int playerIndex)
{
    equipable_pc_list_[equipable_pc_count_++] = playerIndex;
}

void TextHook::checkPlayer()
{
    humanPC_ = -1;
    humanNPC_ = -1;
    monsterPC_ = -1;
    topchar_ = -1;
    deadleadpc_ = -1;
    deadleader_ = -1;
    leader_ = -1;
    leaderpc_ = -1;
    mostheroic_ = -1;
    sister_ = 0;
    male_ = 0;
    female_ = 0;
    monster_ = 0;
    corpse_ = 0;
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        int pc;
        int npc;
        int sex;
        int mon;
        int playerIndex = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        int death = status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath();
        int isHuman = status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isPlayer() != false ? 1 : 0;
        int inCarriage = status::PartyStatus::isInsideCarriageForPlayerIndex(playerIndex);
        if (!death) {
            if (!inCarriage) {
                sex = UserExtractWordHook::getPlayerSex(playerIndex);
                if (leader_ == -1) {
                    leader_ = playerIndex;
                    leaderSex_ = (Sex)sex;
                }
                if (leaderpc_ == -1 && isHuman) {
                    leaderpc_ = playerIndex;
                    leadPcSex_ = (Sex)sex;
                }
                pc = -1;
                npc = -1;
                mon = -1;
                switch (playerIndex) {
                case 1:
                    pc = playerIndex;
                    break;
                case 2:
                    pc = playerIndex;
                    break;
                case 3:
                    pc = playerIndex;
                    break;
                case 4:
                    pc = playerIndex;
                    break;
                case 5:
                    pc = playerIndex;
                    break;
                case 6:
                    pc = playerIndex;
                    break;
                case 7:
                    pc = playerIndex;
                    break;
                case 8:
                    mon = playerIndex;
                    break;
                case 9:
                    mon = playerIndex;
                    break;
                case 0x17:
                    mon = playerIndex;
                    break;
                case 0x18:
                    mon = playerIndex;
                    break;
                case 0x19:
                    mon = playerIndex;
                    break;
                case 0x1a:
                    mon = playerIndex;
                    break;
                case 0x1b:
                    mon = playerIndex;
                    break;
                case 0x1c:
                    mon = playerIndex;
                    break;
                case 0x1d:
                    mon = playerIndex;
                    break;
                }
                if (humanPC_ == -1) {
                    humanPC_ = pc;
                }
                if (humanNPC_ == -1) {
                    humanNPC_ = npc;
                }
                if (mostheroic_ == -1) {
                    mostheroic_ = playerIndex;
                } else if (mostheroic_ > playerIndex) {
                    mostheroic_ = playerIndex;
                }
                if (monsterPC_ == -1) {
                    monsterPC_ = mon;
                }
                if (sex == SEX_MALE) {
                    male_++;
                }
                if (sex == SEX_FEMALE) {
                    female_++;
                }
                if (sex == SEX_NONE) {
                    monster_++;
                }
            }
        } else if (isHuman) {
            corpse_++;
        }
        if (deadleader_ == -1) {
            deadleader_ = playerIndex;
        }
        if (isHuman && deadleadpc_ == -1) {
            deadleadpc_ = playerIndex;
        }
    }
    if (topchar_ == -1) {
        topchar_ = humanPC_;
    }
    if (topchar_ == -1) {
        topchar_ = humanNPC_;
    }
    if (topchar_ == -1) {
        topchar_ = monsterPC_;
    }
    if (topchar_ == -1) {
        topchar_ = deadleadpc_;
    }
    if (topchar_ == -1) {
        topchar_ = deadleader_;
    }
    if (topchar_ == -1) {
        topchar_ = 1;
    }
    if (leader_ == -1) {
        leader_ = topchar_;
    }
    if (leaderpc_ == -1) {
        leaderpc_ = leader_;
    }
    if (mostheroic_ == -1) {
        mostheroic_ = humanPC_;
    }
    if (mostheroic_ == -1) {
        mostheroic_ = monsterPC_;
    }
    if (mostheroic_ == -1) {
        mostheroic_ = topchar_;
    }
}

void TextHook::extractParty(char* text, int size, int value)
{
    g_text_extractor.extractText(text, size, 0x50000000, value);
}

void TextHook::extractNumber(char* text, int size, int value)
{
    g_text_extractor.extractText(text, size, 0xf0000000, value);
}

int TextHook::extractSister(char* text, int size)
{
    int count = 0;
    int message = 0;
    if (g_AreaFlag.check(0x91)) {
        message = 0xf56f8;
        count++;
    }
    if (g_AreaFlag.check(0x92)) {
        message = 0xf56f9;
        count++;
    }
    if (g_AreaFlag.check(0x93)) {
        message = 0xf56fa;
        count++;
    }
    if (count != 1) {
        dss::sprintf_s(text, size, "ERR:SISTER(145=%d,146=%d,147=%d)", g_AreaFlag.check(0x91), g_AreaFlag.check(0x92), g_AreaFlag.check(0x93));
        return 1;
    }
    g_text_extractor.extractText(text, size, 0x10000000, message);
    return 1;
}

int TextHook::extractArmor(char* text, int size)
{
    int count = 0;
    int message = 0;
    if (g_AreaFlag.check(0x2c3)) {
        message = 0xf5711;
        count++;
    }
    if (g_AreaFlag.check(0x2c4)) {
        message = 0xf570f;
        count++;
    }
    if (g_AreaFlag.check(0x2c5)) {
        message = 0xf5710;
        count++;
    }
    if (count != 1) {
        dss::sprintf_s(text, size, "ERR:ARMOR(707=%d,708=%d,709=%d)", g_AreaFlag.check(0x2c3), g_AreaFlag.check(0x2c4), g_AreaFlag.check(0x2c5));
        return 1;
    }
    g_text_extractor.extractText(text, size, 0x10000000, message);
    return 1;
}

int TextHook::getMacroStat(int id, int param)
{
    unsigned int accessMode = status::g_Party.getAccessMode();
    MACRO_STAT result = MST_NULL;
    checkPlayer();
    switch (id) {
    case 0xb:
        if (leadPcSex_ == SEX_MALE) {
            result = (MACRO_STAT)(result | MST_MALE);
        }
        if (leadPcSex_ == SEX_FEMALE) {
            result = (MACRO_STAT)(result | MST_FEMALE);
        }
        if (leadPcSex_ == SEX_NONE) {
            result = (MACRO_STAT)(result | UserExtractWordHook::getOriginalWordSEX(leaderpc_));
        }
        break;
    case 0xc:
        if (leaderSex_ == SEX_MALE) {
            result = (MACRO_STAT)(result | MST_MALE);
        }
        if (leaderSex_ == SEX_FEMALE) {
            result = (MACRO_STAT)(result | MST_FEMALE);
        }
        if (leadPcSex_ == SEX_NONE) {
            result = (MACRO_STAT)(result | UserExtractWordHook::getOriginalWordSEX(leaderpc_));
        }
        break;
    case 0xe:
        break;
    case 0x56: {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCarriageOutCount();
        if (count == 1) {
            result = (MACRO_STAT)(result | MST_SINGLE);
            result = (MACRO_STAT)(result | MST_SINGLE_FR);
        }
        if (count == 0) {
            result = (MACRO_STAT)(result | MST_SINGLE_FR);
        }
        break;
    }
    case 0x96:
        break;
    case 0x97: {
        MsgVar* var = g_text_env.search_msg_var(10, 0);
        if (var != 0) {
            ItemType type = status::UseItem::getItemType(var->m_no);
            if (type == 0) {
                result = (MACRO_STAT)(result | MST_BOOL);
            }
            if (type == 2) {
                result = (MACRO_STAT)(result | MST_BOOL);
            }
        }
        break;
    }
    case 0xe0: {
        int sex = UserExtractWordHook::getPlayerSex(status::g_SlimeArenaData.championIndex_);
        if (sex == SEX_MALE) {
            result = (MACRO_STAT)(result | MST_MALE);
        }
        if (sex == SEX_FEMALE) {
            result = (MACRO_STAT)(result | MST_FEMALE);
        }
        if (sex == SEX_NONE) {
            result = (MACRO_STAT)(result | MST_NEUTER);
        }
        break;
    }
    }

    int number = -1;
    if (id == 0x29) {
        number = status::g_Party.gold_;
    }
    if (id == 0x4a) {
        number = status::g_BattleResult.battleTurnCount_;
    }
    if (number >= 0) {
        result = (MACRO_STAT)(result | MST_PLUS);
    }
    if (number == 1) {
        result = (MACRO_STAT)(result | MST_SINGLE);
        result = (MACRO_STAT)(result | MST_SINGLE_FR);
    }
    if (number == 0) {
        result = (MACRO_STAT)(result | MST_SINGLE_FR);
    }

    if (id == 0x60) {
        int leader = 0;
        switch (param) {
        case 0:
            if (leader_ == 1) {
                leader = 1;
            }
            break;
        }
        if (leader) {
            result = (MACRO_STAT)(result | MST_LEADER);
        }
    }
    if (id == 0x61) {
        MsgVar* var = g_text_env.search_msg_var(1, 0);
        int playerIndex = -1;
        switch (param) {
        case 0:
            playerIndex = 2;
            break;
        case 1:
            playerIndex = 3;
            break;
        case 2:
            playerIndex = 5;
            break;
        case 3:
            playerIndex = 4;
            break;
        case 4:
            playerIndex = 6;
            break;
        case 5:
            playerIndex = 7;
            break;
        case 6:
            playerIndex = 8;
            break;
        }
        if (var->m_type == 0x50000000 && playerIndex == var->m_no) {
            result = (MACRO_STAT)(result | MST_BOOL);
        }
    }
    if (id == 0x62) {
        MsgVar* var = g_text_env.search_msg_var(1, 0);
        int playerIndex = -1;
        switch (param) {
        case 0:
            playerIndex = 9;
            break;
        case 1:
            playerIndex = 0x17;
            break;
        case 2:
            playerIndex = 0x18;
            break;
        case 3:
            playerIndex = 0x19;
            break;
        case 4:
            playerIndex = 0x1a;
            break;
        case 5:
            playerIndex = 0x1b;
            break;
        case 6:
            playerIndex = 0x1c;
            break;
        case 7:
            playerIndex = 0x1d;
            break;
        }
        if (var->m_type == 0x50000000 && playerIndex == var->m_no) {
            result = (MACRO_STAT)(result | MST_BOOL);
        }
    }
    if (sister_ == 2) {
        result = (MACRO_STAT)(result | MST_SISTER);
    }
    if (male_ == 0 && female_ != 0) {
        result = (MACRO_STAT)(result | MST_ALLMEMBER);
    }
    if (id == 0x12) {
        result = (MACRO_STAT)(result | MST_SOLO);
    }
    if (id == 0xc) {
        result = (MACRO_STAT)(result | MST_SOLO);
    }
    if (id == 0xb) {
        result = (MACRO_STAT)(result | MST_SOLO);
    }
    if (id == 0x16 && equipable_pc_count_ == 1) {
        result = (MACRO_STAT)(result | MST_SOLO);
    }
    status::g_Party.setAccessMode(accessMode);
    return result;
}
