#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct CharacterInitData {
        unsigned long exp; // 0x00
        unsigned short friendID; // 0x04
        unsigned short strength; // 0x06
        unsigned short agility; // 0x08
        unsigned short vitality; // 0x0A
        unsigned short intelligence; // 0x0C
        unsigned short cool; // 0x0E
        unsigned short HP; // 0x10
        unsigned short MP; // 0x12
        unsigned short gold; // 0x14
        unsigned short weapon; // 0x16
        unsigned short armor; // 0x18
        unsigned short shield; // 0x1A
        unsigned short hat; // 0x1C
        unsigned short battle1; // 0x1E
        unsigned short battle2; // 0x20
        unsigned short battle3; // 0x22
        unsigned short battle9; // 0x24
        unsigned short normal1; // 0x26
        unsigned short normal2; // 0x28
        unsigned short normal3; // 0x2A
        unsigned short normal9; // 0x2C
        unsigned short CGNumber; // 0x2E
        unsigned short actionMonsterID; // 0x30
        unsigned short monsterID; // 0x32
        unsigned short battle4; // 0x34
        unsigned short battle5; // 0x36
        unsigned short battle6; // 0x38
        unsigned short battle7; // 0x3A
        unsigned short battle8; // 0x3C
        unsigned short normal4; // 0x3E
        unsigned short normal5; // 0x40
        unsigned short normal6; // 0x42
        unsigned short normal7; // 0x44
        unsigned short normal8; // 0x46
        unsigned short career1; // 0x48
        unsigned short career2; // 0x4A
        unsigned short unknown4C; // 0x4C
        unsigned short mosyasMonster; // 0x4E the monster shown when a monster copies this character (Mosyas)
        unsigned short battle10; // 0x50
        unsigned short battle11; // 0x52
        unsigned short battle12; // 0x54
        unsigned short battle13; // 0x56
        unsigned short battle14; // 0x58
        unsigned short battle15; // 0x5A
        unsigned char job; // 0x5C
        unsigned char equipment; // 0x5D
        unsigned char icon; // 0x5E
        unsigned char mostLv; // 0x5F
        unsigned char level; // 0x60
        char byte_1; // 0x61
        char jobLevelBytes_[9]; // 0x62

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[3240];

        char getType() { return (byte_1 & 0x0E) >> 1; }  // bits 1-3 of 0x61
        unsigned long getExp();
        unsigned short getFriendID();
        unsigned short getStrength();
        unsigned short getAgility();
        unsigned short getVitality();
        unsigned short getIntelligence();
        unsigned short getLuck();
        unsigned short getHP();
        unsigned short getMP();
        unsigned short getWeapon();
        unsigned short getArmor();
        unsigned short getShield();
        unsigned short getHat();
        unsigned short getBattle1();
        unsigned short getBattle2();
        unsigned short getBattle3();
        unsigned short getNormal1();
        unsigned short getNormal2();
        unsigned short getNormal3();
        unsigned short getJob();
        unsigned short getSex();
        unsigned short getActionMonsterID();
        unsigned short getMonsterID();
        unsigned short getBattle4();
        unsigned short getBattle5();
        unsigned short getBattle6();
        unsigned short getBattle7();
        unsigned short getBattle8();
        unsigned short getNormal4();
        unsigned short getNormal5();
        unsigned short getNormal6();
        unsigned short getNormal7();
        unsigned short getNormal8();
        unsigned char getEquipment();
        unsigned char getIcon();
        unsigned char getMostLv();
        unsigned char getLevel();
        char getDemolition();
        char getCharacter();
        static void setup();
        static void cleanup();
        static CharacterInitData* getRecord(int index);
    };
}
}
