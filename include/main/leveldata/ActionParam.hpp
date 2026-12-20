#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct ActionParam {
        // DQ VI values (the DQ V list does not apply): only the types
        // whose role is established so far
        enum ACTIONTYPE {
            ACTIONTYPE_NONE = 0,
            ACTIONTYPE_SPD_PLUS = 13,               // agility up (HaveStatusInfo::agilityChange_)
            ACTIONTYPE_ASTORON = 19,
            ACTIONTYPE_ASTORON2 = 20,               // a second Astoron, tested with it (ActionCheckActor::isAstoron)
            ACTIONTYPE_MAHI = 21,                   // paralysis
            ACTIONTYPE_NEMURI = 22,                 // sleep
            ACTIONTYPE_MANUSA = 23,
            ACTIONTYPE_BAIKIRUTO = 25,
            ACTIONTYPE_FUBAHA = 28,
            ACTIONTYPE_OIKAZE = 29,                 // sends the breaths back (HaveStatusInfo::setFollowWindFlag)
            ACTIONTYPE_MAHOKANTA = 30,
            ACTIONTYPE_MAHOKANTA_ONCE = 31,         // sends one spell back, then is released
            ACTIONTYPE_MOSYASU = 32,               // transformation (Mosyasu): the monster shows a player's name
            ACTIONTYPE_TAMEKEI = 33,                // power save (tension)
            ACTIONTYPE_MAHOTON = 34,                // spell seal
            ACTIONTYPE_DORAGORAM = 35,
            ACTIONTYPE_KONRAN = 36,                 // confusion
            ACTIONTYPE_PATH_1 = 37,
            ACTIONTYPE_DOKU = 38,                   // poison
            ACTIONTYPE_MOUDOKU = 39,                // venom
            ACTIONTYPE_CLOSEDOOR = 40,
            ACTIONTYPE_DEFENCE = 42,                // a defence action (StatusChange::isDefenceEnable)
            ACTIONTYPE_FIZZLEZONE = 43,
            ACTIONTYPE_MIKAWASHI = 44,              // dodges one attack in two (ActionCheckTarget::checkJouk)
            ACTIONTYPE_ODORIFUJI = 45,              // dance seal
            ACTIONTYPE_SPIRIT_SONG = 46,            // stops the actions (BattleActor::selectSpiritSongAction)
            ACTIONTYPE_TOHEROSU = 48,
            ACTIONTYPE_SINOBIASI = 49,
            ACTIONTYPE_WALK_SLEEP = 50,             // the sleep kept out of battle (PlayerData::isSleep)
            ACTIONTYPE_MAX = 57,
        };
        enum DEFENCE {
            DEFENCE_MERA = 0,
            DEFENCE_GIRA = 1,
            DEFENCE_IO = 2,
            DEFENCE_HYADO = 3,
            DEFENCE_BAGI = 4,
            DEFENCE_DEIN = 5,
            DEFENCE_ZAKI = 6,
            DEFENCE_MEGANTE = 7,
            DEFENCE_NIFRAM = 8,
            DEFENCE_MANUSA = 9,
            DEFENCE_MEDAPANI = 10,
            DEFENCE_RARIHO = 11,
            DEFENCE_MAHOTOON = 12,
            DEFENCE_MAHOTORA = 13,
            DEFENCE_RUKANI = 14,
            DEFENCE_SUKARA = 15,
            DEFENCE_FIRE = 16,
            DEFENCE_BLIZZARD = 17,
            DEFENCE_POISON = 18,
            DEFENCE_VENOM = 19,
            DEFENCE_PARALYSIS = 20,
            DEFENCE_REST = 21,
            DEFENCE_ALL = 22,
            DEFENCE_HALF = 23,
            DEFENCE_SUCCESS_4TH = 24,
            DEFENCE_SUCCESS_6TH = 25,
            DEFENCE_SUCCESS_8TH = 26,
            DEFENCE_SUCCESS_3_4 = 27,
            DEFENCE_SUCCESS_3_8 = 28,
            DEFENCE_SUCCESS_5_8 = 29,
            DEFENCE_ENCOUNT = 30,
            DEFENCE_RARIHOMA = 31,
            DEFENCE_RUKANAN = 32,
            DEFENCE_33 = 33,                    // DQ VI: ActionDefence 0x25
            DEFENCE_34 = 34,                    // DQ VI: ActionDefence 0x26
            DEFENCE_35 = 35,                    // DQ VI: ActionDefence 0x27
            DEFENCE_MAX = 36,
        };
        enum DEFENCETYPE {
            DEFENCETYPE_TYPE_A = 0,
            DEFENCETYPE_TYPE_B = 1,
            DEFENCETYPE_TYPE_C = 2,
            DEFENCETYPE_TYPE_D = 3,
            DEFENCETYPE_TYPE_E = 4,
            DEFENCETYPE_TYPE_F = 5,
            DEFENCETYPE_TYPE_Z = 6,
            DEFENCETYPE_MAX = 7,
        };
        enum KIND {
            KIND_NONE = 0,
            KIND_BATTLE_MAGIC = 1,
            KIND_BATTLE_SKILL = 2,
            KIND_NORMAL_MAGIC = 3,
            KIND_NORMAL_SKILL = 4,
            KIND_ENEMY_ACTION = 5,
            KIND_BATTLE_ITEM = 6,
            KIND_NORMAL_ITEM = 7,
            KIND_COFUSE = 8,
            KIND_PARUPUNTE = 9,
            KIND_ADD_ACTION = 10,
            KIND_ADD_EFFECT = 11,
            KIND_MAX = 12,
        };
        enum DIRECT {
            DIRECT_NONE = 0,
            DIRECT_ME = 1,
            DIRECT_FRIEND = 2,
            DIRECT_ENEMY = 3,
            DIRECT_BOTH = 4,
            DIRECT_MAX = 5,
        };
        enum DEAD {
            DEAD_DEAD = 0,
            DEAD_ALIVE = 1,
            DEAD_MAX = 2,
        };

        // DQ VI layout (from ActionMessageSetup)
        unsigned long actionMes;                    // 0x00 the first exec message
        unsigned long endMes;                       // 0x04 finish message
        unsigned long menuMes;                      // 0x08 UseAction::getMenuMessage
        unsigned long beforeMes;                    // 0x0C
        unsigned long execSuccessMes;               // 0x10
        unsigned long execFailedMes;                // 0x14
        unsigned long playerSuccess;                // 0x18
        unsigned long monsterSuccess;               // 0x1C
        unsigned long playerFailed;                 // 0x20
        unsigned long monsterFailed;                // 0x24
        unsigned short effectFriend;                // 0x28
        unsigned short effectEnemy;                 // 0x2A
        unsigned short MonsterMin;                  // 0x2C
        unsigned short MonsterMax;                  // 0x2E
        unsigned short PlayerMin;                   // 0x30
        unsigned short PlayerMax;                   // 0x32
        unsigned short startSE;                     // 0x34
        unsigned short addAction;                   // 0x36 the action added after this one (multiple actions)
        unsigned short unused38;              // 0x38
        unsigned short actionSE;                    // 0x3A
        unsigned short animAction;                  // 0x3C DQ VI: MonsterAnim action played (btl::getMonsterAnimIndex)
        unsigned char type;                         // 0x3E
        unsigned char magictype2;                   // 0x3F
        unsigned char useMP;                        // 0x40
        unsigned char fool;                         // 0x41
        unsigned char human;                        // 0x42
        unsigned char god;                          // 0x43
        unsigned char typeID;                       // 0x44 the ACTIONTYPE of the status change it gives
        unsigned char magictype;                    // 0x45
        unsigned char macroType;                    // 0x46 the macros of the exec and result messages (UseActionMacro)
        unsigned char specialMacroType;             // 0x47 the macros of the special message
        char byte_48;                               // 0x48 1 yaiba, 4 fubaha, 8 manusa, 0x40 tikaratame, 0x80 baikiru
        char byte_49;                               // 0x49 1 kaisin, 2 syuutyuu, 4 astron, 8 mahokanta, 0x20 kaijo, 0x40 tokusyu, 0x80 missA
        char byte_4A;                               // 0x4A 1 muchi, 2 DMC, 8 saseru, 0x10 fukusuu
        char byte_4B;                               // 0x4B 2 seisi, 4 copied by Mosyas (getMosyasu), 0x10 mahotoon, 0x20 battleID, 0x80 normalID
        char byte_4C;                               // 0x4C 1: stopped by the dance (ActionCheckActor::isDanceCancel)
        char byte_4D;                               // 0x4D 7: what Mane Mane does with the copied action
        char byte_4E;                               // 0x4E 7 defencetype, 0x38 direct
        char byte_4F;                               // 0x4F 7 range, 0x38 AI

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[43200];

        unsigned long getActionMes();
        unsigned long getPlayerSuccess();
        unsigned long getMonsterSuccess();
        unsigned long getPlayerFailed();
        unsigned long getMonsterFailed();
        unsigned long getEndMes();
        unsigned long getMenuMes();
        unsigned short getIndex();
        unsigned short getEffectFriend();
        unsigned short getEffectEnemy();
        unsigned short getEffectLap();
        unsigned short getMonsterMin();
        unsigned short getMonsterMax();
        unsigned short getPlayerMin();
        unsigned short getPlayerMax();
        unsigned short getActionSE();
        unsigned short getStartSE();
        unsigned char getType();
        unsigned char getMagictype2();
        unsigned char getUseMP();
        unsigned char getFool();
        unsigned char getHuman();
        unsigned char getGod();
        unsigned char getTypeID();
        unsigned char getMagictype();
        char getYaiba();
        char getFubaha();
        char getManusa();
        char getMikawasi();
        char getTikaratame();
        char getBaikiru();
        char getKaisin();
        char getSyuutyuu();
        char getAstron();
        char getMahokanta();
        char getMohokite();
        char getFollowWind();           // DQ VI: byte_4C & 8, sent back by the follow wind (AutoActionParam)
        char getDance();                // DQ VI: byte_4C & 1, a dance (AutoActionParam::checkTargetHaveDanceAction)
        char getKaijo();
        char getTokusyu();
        char getMissA();
        char getMuchi();
        char getDMC();
        char getSaseru();
        char getFukusuu();
        char getHP();
        int getSeisi();                 // DQ VI: int
        char getMahotoon();
        char getSlimeArena();           // DQ VI: byte_4B & 8, usable in a slime arena battle (AutoAction::validAction)
        char getCheckDrop();            // DQ VI: byte_4B & 1, a killed monster rolls its item drop (BattleActionFlowExecOneTask)
        char getKeepBody();             // DQ VI: byte_4C & 0x10, a killed monster does not disappear
        char getBattleID();
        char getNormalID();
        int getDefencetype();           // DQ VI: int
        int getDirect();                // DQ VI: int
        int getRange();                 // DQ VI: int
        char getAI();
        char getDaibougyo();
        char getMane();
        char getDMD();
        char getOmake();
        char getMP();
        char getOmiyage();
        char getMosyasu();
        char getKakutou();
        char getEventBattle();
        char getDefencetypePlayer();
        static void setup();
        static void cleanup();
        static ActionParam* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
