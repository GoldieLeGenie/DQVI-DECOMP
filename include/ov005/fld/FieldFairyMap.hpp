#pragma once
#include <globaldefs.h>
#include "ov005/fld/FieldRegionMap.hpp"

namespace fld
{
    struct FieldFairyMap : FieldRegionMap {
        FieldFairyMap();
        ~FieldFairyMap();
        virtual void setup(const char* mapPath, const char* veilPath, int mapIndex);
    };
} // namespace fld
