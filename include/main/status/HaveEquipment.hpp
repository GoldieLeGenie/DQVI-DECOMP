#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status {
    struct HaveItem;

    struct HaveEquipment {
        static const int EQUIP_NONE = 0;

        int playerIndex_;                   // 0x00
        int calcNoEquipmentItemIndex_;      // 0x04 item left out of calcEffect
        int calcEquipmentItemIndex_;        // 0x08 item counted by calcEffect as if equipped
        short strength_;                    // 0x0C
        short agility_;                     // 0x0E
        short protection_;                  // 0x10
        short wisdom_;                      // 0x12
        short cool_;                        // 0x14
        short hp_;                          // 0x16
        short mp_;                          // 0x18
        short attack_;                      // 0x1A
        short defence_;                     // 0x1C
        HaveItem* haveItem_;                // 0x20

        HaveEquipment();
        HaveEquipment(const HaveEquipment& rhs);
        ~HaveEquipment();
        void setup(HaveItem* haveItem);
        void clear();
        void resetEquipment(int itemIndex);
        int getEquipment(ItemType type, int index) const;
        int isEquipment(int itemIndex) const;
        void calcEffect();
        void calcEffect(int itemIndex, ItemType type);
        // the items that change a stat in their own way (instead of a bonus)
        bool isEquipmentSpecialEquipmentForDefence();
        bool isEquipmentSpecialEquipmentForAgility();
        bool isEquipmentSpecialEquipmentForWisdom();
        short getEquipmentSpecialEquipmentForDefence(short defence);
        short getEquipmentSpecialEquipmentForAgility(short agility);
        short getEquipmentSpecialEquipmentForWisdom(short wisdom);
        bool isSpecialEquipmentForAgility(int itemIndex);
        bool isSpecialEquipmentForWisdom(int itemIndex);
        short getSpecialEquipmentForAgility(int itemIndex, short agility);
        short getSpecialEquipmentForWisdom(int itemIndex, short wisdom);
        short getStrength() const;
        short getAgility() const;
        short getProtection() const;
        short getWisdom() const;
        short getCool() const;
        short getAttack() const;
        short getDefence() const;
    };
}
