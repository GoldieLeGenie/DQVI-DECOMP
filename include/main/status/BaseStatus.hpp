#pragma once
#include <globaldefs.h>

namespace status {
    struct BaseStatus {
        static const short PARAM_MAX = 500;             // strength, protection, agility, wisdom, cool
        static const short HP_MAX = 999;                // hp, mp and their maximun
        static const short MP_INFINITE = 1000;          // mp that never runs out

        int exp_;                                       // 0x00
        short strength_;                                // 0x04
        short protection_;                              // 0x06
        short hp_;                                      // 0x08
        short hpMax_;                                   // 0x0A
        short hpMaxOrg_;                                // 0x0C
        short mp_;                                      // 0x0E
        short mpMax_;                                   // 0x10
        short mpMaxOrg_;                                // 0x12
        short agility_;                                 // 0x14
        short wisdom_;                                  // 0x16
        short cool_;                                    // 0x18
        int getApathyHp() const;                // DQ VI: hp, 0/1 while apathy is set
        short getApathyHpMax() const;           // DQ VI: hp max, 1 while apathy is set
        short getApathyMpMax() const;           // DQ VI: mp max, 0 while apathy is set
        unsigned char level_;                           // 0x1A (not cleared by the constructor)

        BaseStatus();
        ~BaseStatus();
        void clear();
        void setStrength(short strength);
        void addStrength(short value);
        void setAgility(short agility);
        void addAgility(short value);
        void setProtection(short protection);
        void addProtection(short value);
        void setWisdom(short wisdom);
        void addWisdom(short value);
        void setCool(short cool);
        void addCool(short value);
        void setHp(short hp);
        void setHpMax(short hpMax);
        void setHpMaxOrg(short hpMax);
        void addHpMax(short value);
        void addHpMaxOrg(short value);
        void setMp(short mp);
        void setMpMax(short mpMax);
        void setMpMaxOrg(short mpMax);
        void addMpMax(short value);
        void addMpMaxOrg(short value);
    };
}
