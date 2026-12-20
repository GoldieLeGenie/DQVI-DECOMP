#pragma once

#define WORLD_TIME_MORNING  0xCC0
#define WORLD_TIME_DAYTIME  0x80
#define WORLD_TIME_EVENING  0x7C0
#define WORLD_TIME_NIGHT    0x8C0

enum Sex {
    SEX_MALE = 0x0,
    SEX_FEMALE = 0x1,
    SEX_NONE = 0x2,
};
enum StageDamage {
    Barrier = 0,
    Poison = 1,
    Yogan = 2,
    Puddle = 3,
    StageDamageNone = 4,
};

// the command a character chose for the round (CharacterStatus::selectCommand_)
enum SelectCommand {
    SelectAttack = 0,
    SelectDefence = 1,
    SelectUseAction = 2,
    SelectUseItem = 3,
    NoSelect = 5,
    AISelect = 6,
};



enum CommandType {
    COMMAND_GANGANIKOUZE = 0,
    COMMAND_BACCHIRIGANBARE = 1,
    COMMAND_ORENIMAKASERO = 2,
    COMMAND_JYUMONTUKAUNA = 3,
    COMMAND_INOCHIDAIZINI = 4,
    COMMAND_MEIREISASERO = 5,
    COMMAND_DEBUG = 6,
    COMMAND_NONE = 7
};


enum LandType {
    Floor = 0,
    Sea = 1,
    Desert = 2,
    Mountain = 3,
    Pond = 4,
    Bush = 5,
    Field = 6,
    Forest = 7
};


enum Language {
    Japanese = 0x0,
    English = 0x1,
    French = 0x2,
    German = 0x3,
    Italian = 0x4,
    Spanish = 0x5,
};

namespace dq6 {
    enum GAME_PART {
        MENU_PART = 0,
        TITLE_PART = 1,
        LOGO_PART = 2,
        GAME_START_PART = 3,
        TOWN_PART = 4,
        BATTLE_PART = 5,
        FIELD_PART = 6,
        CASINO_PART = 7,
        BOOK_PART = 8,
        SLIME_RACE_PART = 9,
        SLIME_TOUCH_PART = 10,
        CEREMONY_PART = 11,
        MAP_VIEWER_PART = 12,
        CHARACTER_VIEWER_PART = 13,
        FLD_VIEWER_PART = 14,
        SSA_VIEWER_PART = 15,
        CHR_VIEWER_PART = 16,
        FIELD_VIEWER_PART = 17,
        CARDCHECK_PART = 18,
        GAME_END_PART = 19,
        BATTLE_MENU_PART = 20,
        MACADDRESS_PART = 21,
        MPEXCHANGE_PART = 22,
        IMATEST_PART = 23,
        FUKAYATEST_PART = 24,
        SHIKATATEST_PART = 25,
        NONE_PART = 26,
    };
}

enum TIME_ZONE
{
    TIME_ZONE_NONE = 0x0,
    TIME_ZONE_MORNING = 0x1,
    TIME_ZONE_DAYTIME = 0x2,
    TIME_ZONE_EVENING = 0x3,
    TIME_ZONE_NIGHT = 0x4,
};
enum CharacterType {
    PLAYER = 0x0,
    MONSTER = 0x1,
};

// the vocations of DQ VI, in the order of the job table (data/leveldata/dq6ds_player_job.dat)
enum DQ6_PLAYER_JOB {
    JOB_NONE = 0,
    JOB_WARRIOR = 1,
    JOB_MARTIAL_ARTIST = 2,
    JOB_MAGE = 3,
    JOB_PRIEST = 4,
    JOB_DANCER = 5,
    JOB_THIEF = 6,
    JOB_MONSTER_MASTER = 7,
    JOB_MERCHANT = 8,
    JOB_GADABOUT = 9,
    JOB_GLADIATOR = 10,
    JOB_ARMAMENTALIST = 11,
    JOB_PALADIN = 12,
    JOB_SAGE = 13,
    JOB_RANGER = 14,
    JOB_LUMINARY = 15,
    JOB_HERO = 16,
    JOB_DRAGON = 17,
    JOB_LIQUID_METAL_SLIME = 18,
    JOB_MAX = 19,
};

namespace btl {
    enum FirstAttack {
        FirstAttackNone = 0x0,
        FirstAttackPlayer = 0x1,
        FirstAttackMonster = 0x2,
    };
}

enum EncountType {
    TYPE_NONE=-1,
    TYPE_A=0,
    TYPE_B=1,
    TYPE_C=2,
    TYPE_D=3,
    TYPE_E=4,
    TYPE_F=5,
    TYPE_G=6,
    TYPE_H=7,
    TYPE_I=8,
    TYPE_J=9,
    TYPE_K=10,
    TYPE_L=11,
    TYPE_M=12,
    TYPE_N=13
};



enum ItemType
{
    ITEM_WEAPON = 0x0,
    ITEM_ARMOR = 0x1,
    ITEM_SHIELD = 0x2,
    ITEM_HELMET = 0x3,
    ITEM_ACCESSORY = 0x4,
    ITEM_ITEM = 0x5,
    ITEM_SEED = 0x6,
    ITEM_KEY = 0x7,
    ITEM_CASINO = 0x8,
    ITEM_OTHER = 0x9,
    ITEM_IMPORTANT = 0xA,
    ITEM_SPECIALTY = 0xB,
    ITEM_DEBUG = 0xC,
};
enum EquipType {
    Attack = 0,
    Defence = 1,
    Strength = 2,
    Agility = 3,
    Wisdom = 4,
    Cool = 5,                   // DQ VI style points
};

enum eMessageWindow 
{
    TEST_MESSAGE_WINDOW = 0x0,
    TALK_MESSAGE_WINDOW = 0x1,
    MENU_MESSAGE_WINDOW = 0x2,
    ENCOUNT_MESSAGE_WINDOW = 0x3,
    BATTLE_MESSAGE_WINDOW = 0x4,
    BATTLE_SHOP_MESSAGE_WINDOW = 0x5,
    MESSAGE_WINDOW_UNUSED_7 = 0x7,                 // battle shop window of this game
    NARRATION_MESSAGE_WINDOW = 0x9,             // DQ VI: NarrationMessage, drawn on a black screen
};