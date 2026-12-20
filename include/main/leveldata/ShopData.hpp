#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct ShopData {
        unsigned long price;                        // 0x00
        unsigned short item;                        // 0x04
        unsigned char dummy0;                       // 0x06
        unsigned char dummy1;                       // 0x07

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        unsigned long getPrice() { return price; }
        unsigned short getItem() { return item; }
        static char dataRegion[80];
        static void setup();
        static void cleanup();
        static ShopData* getRecord(int index) {
            return (ShopData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
        }
    };
}
}
