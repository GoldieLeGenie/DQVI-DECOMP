#include "ov004/fld/FieldCollMapManager.hpp"
#include "main/status/StageInfo.hpp"

#pragma thumb on

bool fld::FieldCollMapUtility::getCollmapName(int type, int fieldType, char* name)
{
    const char* typeName[] = {"", "wlk", "shp", "ild", "bed", "bbl", "jyu"};
    const char* fieldName[] = {"fieldu", "fieldd", "fields", "fieldm", "debug"};
    int sub = 0;
    if (fieldType == 0) {
        sub = status::g_StageInfo.fieldChangeIndex_;
    }
    const char* subName[] = {"", "_a", "_b", "_c", "_d"};
    dss::sprintf_s(name, 0x80, "%s_%s%s", typeName[type], fieldName[fieldType], subName[sub]);
    return true;
}
