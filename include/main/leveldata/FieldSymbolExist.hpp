#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (ov004, iOS dq6::level::FieldSymbolExist): which field symbols exist on each world map
    // (data/leveldata/dq6ds_field_symbol_exist.dat, one byte per symbol texture, one bit per map)
    struct FieldSymbolExist {
        signed char exist;                          // 0x00

        static FieldSymbolExist* getRecord(int index) { return (FieldSymbolExist*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0xb4];

        static void setup();
        static void cleanup();
    };
}
}
