#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // dq6ds_partytalk_chapter_ending_index.dat (record: cmn::PARTY_TALK_INDEX)
    struct PartyTalkChapterEndingIndex {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static void* getRecord(int index);         // DQ VI: cmn::PARTY_TALK_INDEX
        static unsigned int getArraySize();
    };
}
}
