#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/BaseStatus.hpp"
#include "main/leveldata/PlayerData1.hpp"

namespace status {
    struct HaveStatus {
        static const int TYPE_HERO = 1;
        static const int TYPE_FRIEND = 2;
        static const int TYPE_BATTLENPC = 3;
        static const int TYPE_NOBATTLENPC = 4;
        static const int TYPE_FRIENDMONSTER = 5;
        static const int TYPE_CALLBACKMONSTER = 6;
        static const int TYPE_MONSTER = 7;

        unsigned short playerIndex_;                    // 0x00
        unsigned short playerKindIndex_;                // 0x02
        unsigned short charaIndex_;                     // 0x04
        unsigned short monsterIndex_;                   // 0x06
        int exp_;                                       // 0x08
        unsigned short gold_;                           // 0x0C
        unsigned short jobId_;                          // 0x0E
        unsigned short sexId_;                          // 0x10
        unsigned char iconIndex_;                       // 0x12
        unsigned char level_;                           // 0x13
        unsigned char levelMax_;                        // 0x14
        char playerType_;                               // 0x15
        char isPlayer_;                                 // 0x16
        char isBattleNpc_;                              // 0x17
        char isNoBattleNpc_;                            // 0x18
        char isSpecialNpc_;                             // 0x19
        char isMonster_;                                // 0x1A
        unsigned char monsterId_;                       // 0x1B
        int equipAttrIndex_;                            // 0x1C
        unsigned char command_;                         // 0x20
        unsigned char actionCursorIndex_;               // 0x21
        BaseStatus baseStatus_;                         // 0x24 (exp_: the next level's)

        static const int EXP_MAX = 0xffffff;

        static BaseStatus diffStatus_;                  // what the last levelup added

        HaveStatus();
        ~HaveStatus();
        void setup(unsigned short index, int flag);     // flag: 1 for a party member, 0 for a monster
        void setupPlayer(unsigned short index);
        void setupMonster(unsigned short index, bool flag);
        void cleanup();
        void cleanupPlayer();
        void setPlayerType();
        bool isLevelup();
        void debugLevelup(int level);
        void levelup(bool flag);
        unsigned short levelupAjust(unsigned short value, unsigned short diff, unsigned short normal);
        unsigned short levelupAjustSpecial(unsigned short value, unsigned short diff, unsigned short normal);
        void setCharaIndex(int index);
        int getCharaIndex() const;
        int getIconIndex() const;
        void addExp(int exp);
        void setExp(int exp);
        int getLevelupExp() const;
        Sex getSex() const;
        unsigned short getCareer1() const;
        unsigned short getCareer2() const;
        void addStrength(short value);
        short getAgility() const;
        void addAgility(short value);
        void addProtection(short value);
        short getWisdom() const;
        void addWisdom(short value);
        void addCool(short value);
        short getCool() const;
        void setHp(short hp);
        short getHp() const;
        void setHpMax(short hpMax);
        short getHpMax() const;
        short getHpMaxOrg() const;
        void addHpMaxOrg(short value);
        void addHpMax(short value);
        void setMp(short mp);
        short getMp() const;
        void setMpMax(short mpMax);
        short getMpMax() const;
        short getMpMaxOrg() const;
        void addMpMax(short value);
        void addMpMaxOrg(short value);
        void addBaseHp(short value);
        void addBaseMp(short value);
        static dq6::level::PlayerData1* getLevelupData(int playerKindIndex, int level);

        bool isPlayer() const;
        int getPlayerIndex() const;
        int getPlayerKindIndex() const;
        int getCommand() const;
        void setCommand(CommandType type);          // inline (battle tactics)
        bool isNoBattleNpc() const;
        bool isBattleNpc() const;                       // a battle NPC or a callback monster
        bool isFriendMonster() const;
        unsigned short getMonsterIndex() const;
        int getMonsterKind() const;
        short getStrength() const;
        short getProtection() const;
        int getExp() const;
        int getGold() const;
        int getLevel() const;
        int getLevelMax() const;
    };
}
