#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace fld
{
    struct FieldPlayerMoveInfo {
        dss::Fix32Vector3 nowPos;               // 0x00
        dss::Fix32Vector3 nextPos;              // 0x0C
        short dirIdx;                           // 0x18
    };

    struct FieldCollInfo {
        dss::Fix32 collLine[4];                 // 0x00
        dss::Fix32 fixLine[4];                  // 0x10
        int blockColl[9];                       // 0x20
    };

    struct FieldSymbolData;

    // DQ VI (iOS fld::FieldActionCalculate)
    struct FieldActionCalculate {
        static short getDir8ByVector3(dss::Fix32Vector3& vec);
        static short getDir8RotIdx(short idx, int rot);
        static dss::Fix32Vector3 getVector3ByDir8(short dir);
        static int getIdxByParam4(int param);
        static bool searchObject(const dss::Fix32Vector3& searchPos, const dss::Fix32Vector3& pos, dss::Fix32 dr);
        static FieldSymbolData* getSearchSymbolAttach(int left, int top, int right, int bottom, const dss::Fix32Vector3& pos, bool flag);
        static dss::Fix32Vector3 getSymbolCollPos(dss::Fix32Vector3& pos, dss::Fix32Vector3& nextPos, dss::Fix32 r, int flag);
        static bool isSymbolAttach(dss::Fix32Vector3& pos, dss::Fix32 r, bool flag);
    };
} // namespace fld
