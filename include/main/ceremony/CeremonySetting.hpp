#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace ceremony {
    // Settings of the opening/ending ceremony set by the scripts
    struct CeremonySetting {
        int staffrollIndex_;                    // 0x00 DQ VI: no opening_
        int nextActMap_;                        // 0x04
        dss::Fix32Vector3 nextActPosition_;     // 0x08
        int endingEnd_;                         // 0x14 DQ VI: set when the "the end"/"fin" animation ends

        static CeremonySetting* getSingleton();
        void initialize();                      // DQ VI 0x02020258
        void setOpening(int index);
        void setStaffrollIndex(int index);
        int getNextActMap();
        void setNextActMap(int index);
        void setNextActPos(dss::Fix32Vector3& pos);
        dss::Fix32Vector3& getNextActPos();
    };
}

extern ceremony::CeremonySetting g_CeremonySetting;    // DQ VI
