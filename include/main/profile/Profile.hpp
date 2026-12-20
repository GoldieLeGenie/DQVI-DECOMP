#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status {
    struct GameFlag;
}

namespace profile {
    enum SAVETYPE {
        SAVETYPE_NONE = 0,
        SAVETYPE_CHURCH = 1,
        SAVETYPE_INTERVAL = 2,
        SAVETYPE_RESUME = 3,
        SAVETYPE_NEW = 4,
        SAVETYPE_INVALID = 255,
    };

    // DQ VI: every block of the save record is preceded by an 8-byte chunk header
    struct CHUNK_HEADER {
        char ID[4];                             // 0x0 "arte", "asst", "plyr", "loca", "paty", "mnst", "envy"
        unsigned short SIZE;                    // 0x4 size of one element
        unsigned short COUNT;                   // 0x6 element count
    };

    struct PROFILE_SYSTEM {
        unsigned int VER;                       // 0x00
        unsigned int CHECKSUM;                  // 0x04
        unsigned int UNIQUEID;                  // 0x08
        unsigned char BOOKNO;                   // 0x0C
        unsigned char SAVETYPE;                 // 0x0D
        unsigned char CLEAR;                    // 0x0E
        unsigned char padPosSize;               // 0x0F
        unsigned char PROTECT_ERROR_MARK[4];                // 0x10 set to 1, 2, 3, 4 when the protect check fails
    };

    struct PROFILE_ASSETS {
        unsigned int HAVING_GOLD;               // 0x000
        unsigned int BANK_GOLD;                 // 0x004
        unsigned int CASINO_TOKEN;              // 0x008
        unsigned int PLAYER_MEDAL;              // 0x00C
        unsigned int KINGS_MEDAL;               // 0x010
        int BASHA;                              // 0x014
        unsigned short SACKITEM[258];           // 0x018
        unsigned char SACKCOUNT[258];           // 0x21C
        char SACK_NAME[26];                     // 0x31E
        int CURSED_NAME;                        // 0x338
        unsigned short ALL_MEMBER[10];          // 0x33C
        unsigned int ALL_MEMBER_FLAG[10];       // 0x350
        int OUTSIDE_MEMBER[4];                  // 0x378
        int INSIDE_MEMBER[7];                   // 0x388
        int BACKSIDE_MEMBER[2];                 // 0x3A4
        unsigned short BACKSIDE_MEMBER_CHARINDEX[2];    // 0x3AC
        char HERO_NAME[26];                     // 0x3B0
        unsigned char unused_3ca[0x1E];            // 0x3CA
    };

    struct PROFILE_PLAYER {
        int EXP;                                // 0x00
        short HP;                               // 0x04
        short HPMAX;                            // 0x06
        short HPMAXORG;                         // 0x08
        short MP;                               // 0x0A
        short MPMAX;                            // 0x0C
        short MPMAXORG;                         // 0x0E
        unsigned short PDA_INDEX;               // 0x10 PlayerDataAll index (0: unused)
        unsigned short ITEM[12];                // 0x12 0x8000: equipped
        unsigned char FLAG;                     // 0x2A PlayerDataAll::playerFlag_
        unsigned char INDEX;                    // 0x2B
        unsigned char NAME[26];                 // 0x2C
        unsigned char COMMAND;                  // 0x46
        unsigned char STATUS_FLAG;              // 0x47
        short STRENGTH;                         // 0x48
        short PROTECTION;                       // 0x4A
        short AGILITY;                          // 0x4C
        short WISDOM;                           // 0x4E
        short COOL;                             // 0x50
        unsigned char LEVEL;                    // 0x52
        unsigned char NAME_CHANGED;                   // 0x53
        unsigned char SEX;                      // 0x54
        unsigned char BATTLE_ACTION[0x1C];      // 0x55
        unsigned char NORMAL_ACTION[0x1C];      // 0x71
        unsigned char ACTION[0x1C];             // 0x8D
        int JOB;                                // 0xAC
        signed char JOB_LEVEL[19];              // 0xB0
        unsigned short JOB_BATTLE_COUNT[19];    // 0xC4
        unsigned char UNUSED_EA[0xA];              // 0xEA
    };

    struct PROFILE_LOCATION {
        unsigned char PART_TYPE;                // 0x000 0: town, 1: field
        unsigned char FIELDTYPE;                // 0x001
        int RETURN_CHURCH;                      // 0x004
        int LOAD_CHURCH;                        // 0x008
        int ENTRANCE_LINK_INDEX;                            // 0x00C StageInfo 0x1E4
        int ENTRANCE_MAP_ID;                            // 0x010 StageInfo 0x1E8
        int FIELD_CHANGE;                       // 0x014
        unsigned char RESTART[16];              // 0x018 map name, cleared for SAVETYPE_NEW
        unsigned char CHURCH[16];               // 0x028
        short PARTY_D;                          // 0x038
        int PARTY_X;                            // 0x03C
        int PARTY_Y;                            // 0x040
        int PARTY_Z;                            // 0x044
        int RIDEON_TYPE;                            // 0x048 CommonPartyInfo 0x28
        unsigned char VEHICLE[0xB4];            // 0x04C status::VehicleStatus
        unsigned char unused_100[0x48];            // 0x100
    };

    struct FX32HOLDER {
        int vx;                                 // 0x0
        int vy;                                 // 0x4
        int vz;                                 // 0x8
    };

    // DQ VI layout (only the StageInfo part is known)
    struct PROFILE_PARTY {
        signed char OPTION_SACK_SORT;           // 0x000
        signed char OPTION_BGM_VOLUME;          // 0x001
        signed char OPTION_SEVOLUME;            // 0x002
        signed char OPTION_BATTLE_SPEED;        // 0x003
        unsigned char GLOBALFLAG[0x80];         // 0x004 g_AreaFlag (first 4 bytes cleared when the protect check fails)
        unsigned char AREAFLAG[0x80];           // 0x084 g_LocalFlag (idem)
        unsigned int STORY_FLAG;                // 0x104
        unsigned char STORY_CHAPTER_NO;         // 0x108
        unsigned char unused_109[3];               // 0x109
        unsigned int PLAY_TIME;                 // 0x10C
        unsigned short MAPVEIL_FLAG[16];        // 0x110
        unsigned short MAPVEIL_OTHER_FLAG[16];  // 0x130
        unsigned char MAPSYMBOL_FLAG[48];       // 0x150
        unsigned char FURN_FLAG[256];           // 0x180
        unsigned char DOOR_FLAG[36];            // 0x280
        unsigned char BREAK_FLAG[32];           // 0x2A4
        FX32HOLDER OVERVIEW_POSITION;           // 0x2C4
        FX32HOLDER OVERVIEW_TEMP_POSITION;      // 0x2D0
        int TIMEZONE;                           // 0x2DC
        int RETURN_CHURCH;                      // 0x2E0
        int LOAD_CHURCH;                        // 0x2E4
        int FIELD_CHANGE;                       // 0x2E8
        int STAGE_INFO[5];                      // 0x2EC
        unsigned char unused_300[0x10];            // 0x300
        unsigned char DAY_COUNTER[8];           // 0x310
        unsigned char unused_318[0x30];            // 0x318
        unsigned char DREAM_CHARACTER[60];      // 0x348
        unsigned char DREAM_PLACE[64];          // 0x384
        unsigned short ARENA_WINNING;           // 0x3C4
        unsigned short ARENA_CHAMPION;          // 0x3C6
        unsigned short CURLING_PLAY_FLAG;       // 0x3C8
        unsigned short CURLING_MAX_SCORE[6];    // 0x3CA
        unsigned short CURLING_PLAY_COUNT;      // 0x3D6
        unsigned short INFO_TOHEROS;            // 0x3D8
        unsigned short INFO_SINOBIASI;          // 0x3DA
        unsigned short unused_3dc;                 // 0x3DC
        unsigned short ATTR_TORAMANA;           // 0x3DE
        unsigned short NO_ENCOUNT_FLAG;         // 0x3E0
        unsigned char NAME_INDEX[30];           // 0x3E2
        int APATHY;                             // 0x400 HaveStatusInfo::apathy_
        unsigned short MAPVEIL_SMALL_FLAG;      // 0x404
        unsigned char SURECHIGAI_COUNT;         // 0x406
        unsigned char DREAM_13D7;               // 0x407
        unsigned short SURECHIGAI_ALL_COUNT;    // 0x408
        unsigned short SURECHIGAI_SEND_COUNT;   // 0x40A
        unsigned short OLD_DENOMINATOR;         // 0x40C
        unsigned char DREAM_13D8;               // 0x40E
        unsigned char unused_40f[5];               // 0x40F
    };

    struct ProfileUtility {
        static void nameCopy(unsigned char* dst, int size, unsigned char* src);
        static void collectFx32Vector3(FX32HOLDER* holder, dss::Fix32Vector3* vec);
        static void deliverFx32Vector3(dss::Fix32Vector3* vec, FX32HOLDER* holder);
        static void collectGameFlag(unsigned char* WRITE, status::GameFlag* flag);
        static void deliverGameFlag(status::GameFlag* flag, unsigned char* WRITE);
        static bool isValidProfile(struct PROFILE_RECORD* record);
        static void setChunk(CHUNK_HEADER* chunk, const char* id, unsigned short size, unsigned short count);
        static bool isValidChunk(CHUNK_HEADER* chunk, const char* id, unsigned short size, unsigned short count);
    };

    struct PROFILE_MONSTER {
        unsigned short KILL;                    // 0x0
        unsigned short ITEMCOUNT;               // 0x2
        unsigned char LEVEL;                    // 0x4
        bool ENCOUNT;                           // 0x5
    };

    // "envy" chunk: the dreams (status::DreamBase), the received ones then the player's
    struct PROFILE_DREAM {
        int IS_DREAM;                           // 0x00
        unsigned int UNIQUEID;                  // 0x04
        unsigned char INTRODUCTION[4];                // 0x08 DreamBase::actor_..occupation_
        unsigned char PLACE;                   // 0x0C DreamBase::place_
        char MESSAGE[136];                      // 0x0D
        char AUTHOR[26];                        // 0x95
        unsigned char SPEAKING;                   // 0xAF DreamBase::speechStyle_
    };

    struct PROFILE_RECORD {
        CHUNK_HEADER systemChunk;               // 0x0000
        PROFILE_SYSTEM system[1];               // 0x0008
        CHUNK_HEADER assetsChunk;               // 0x001C
        PROFILE_ASSETS assets[1];               // 0x0024
        CHUNK_HEADER playerChunk;               // 0x040C
        PROFILE_PLAYER player[30];              // 0x0414
        CHUNK_HEADER locationChunk;             // 0x20AC
        PROFILE_LOCATION location[1];           // 0x20B4
        CHUNK_HEADER partyChunk;                // 0x21FC
        PROFILE_PARTY party[1];                 // 0x2204
        CHUNK_HEADER monsterChunk;              // 0x2618
        PROFILE_MONSTER monster[197];           // 0x2620
        CHUNK_HEADER dreamChunk;                // 0x2ABE
        PROFILE_DREAM dream[25];                // 0x2AC8
    };

    struct Profile {
        PROFILE_SYSTEM* pSYSTEM;                // 0x0000
        PROFILE_ASSETS* pASSETS;                // 0x0004
        PROFILE_PLAYER* pPLAYER;                // 0x0008
        PROFILE_LOCATION* pLOCATION;            // 0x000C
        PROFILE_PARTY* pPARTY;                  // 0x0010
        PROFILE_MONSTER* pMONSTER;              // 0x0014
        PROFILE_DREAM* pDREAM;                  // 0x0018
        PROFILE_RECORD profiledata_;            // 0x001C
        unsigned char profiledummy_[8];         // 0x3C14

        void setup();
        bool calcCheckSum();
        bool isValidData();
        bool collectProfile(int no, int type);
        void collect_PROFILE_MONSTER();
        void collect_PROFILE_DREAM();
        void collect_PROFILE_SYSTEM(int no, int type);
        void collect_PROFILE_PARTY();
        void collect_PROFILE_ASSETS();
        void collect_PROFILE_PLAYER();
        void collect_PROFILE_LOCATION();
        bool deliverProfile(int no);
        void deliverFinish();
        void deliver_PROFILE_MONSTER();
        void deliver_PROFILE_DREAM();
        void deliver_PROFILE_SYSTEM();
        void deliver_PROFILE_PARTY();
        void deliver_PROFILE_ASSETS();
        void deliver_PROFILE_PLAYER();
        void deliver_PROFILE_LOCATION();
    };
}
