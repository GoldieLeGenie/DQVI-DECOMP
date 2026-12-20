#pragma once
#include <globaldefs.h>

namespace cmn {
    // DQ VI (iOS SingleLinkControl): the one-way links of the current map
    struct SingleLinkControl {
        void setSingleLink();
    };

    extern SingleLinkControl g_SingleLink;
}
