#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct FukuroItem {
        unsigned short fukuroNum;                   // 0x00
        unsigned char itemID[16];                   // 0x02 DQ VI: 16 items, the first 0 ends the list

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        unsigned char getItemID1();
        unsigned char getItemID2();
        unsigned char getItemID3();
        unsigned char getItemID4();
        unsigned char getItemID5();
        unsigned char getItemID6();
        unsigned char getItemID7();
        unsigned char getItemID8();
        unsigned char getItemID9();
        unsigned char getItemID10();
        unsigned char getItemID11();
        unsigned char getItemID12();
        unsigned char getItemID13();
        unsigned char getItemID14();
        unsigned char getItemID15();
        unsigned char getItemID16();
        unsigned char getItemID17();
        static FukuroItem* getRecord(int index);
    };
}
}
