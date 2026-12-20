#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // dq6ds_partytalk_chapter_ending.dat (record: cmn::PARTY_TALK_RECORD)
    struct PartyTalkChapterEnding {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static void* getRecord(int index);         // DQ VI: cmn::PARTY_TALK_RECORD
        static unsigned int getArraySize();
    };
}
}
