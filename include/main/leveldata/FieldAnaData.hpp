#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (ov004, iOS dq6::level::FieldAnaData): the holes of the overworld (data/leveldata/dq6ds_field_ana_data.dat)
    struct FieldAnaData {
        unsigned short x;                           // 0x00 block
        unsigned short y;                           // 0x02

        static FieldAnaData* getRecord(int index) { return (FieldAnaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
    };
}
}
