#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace cmn {
    struct CommonCalculate {
        static void getDirByIdx(short dir, dss::Fix32Vector3& vec);
        static bool simpleAreaInCheck(dss::Fix32Vector3& min, dss::Fix32Vector3& max, dss::Fix32Vector3 pos);
        static bool areaCheck(dss::Fix32Vector3& pos, short dir, dss::Fix32Vector3& min, dss::Fix32Vector3& max, int check, int type);
        static bool isDirScriptParam8(int param, short dir);   // dir faces the param's direction (8 directions)
        static bool isDirScriptParam4(int param, short dir);   // dir faces the param's direction (4 directions)
        static int getFrameByVector(dss::Fix32Vector3& start, dss::Fix32Vector3& target, dss::Fix32 speed);
        static dss::Fix32Vector3 setVecByParam(int x, int y, int z);
        static short getIdxByParam(unsigned char param);
        static dss::Fix32Vector3 getAxisMoveTargetByParam(unsigned int axis, unsigned int type, int value, dss::Fix32Vector3& base);
        static void getIdxByVec(short& idx, dss::Fix32Vector3& vec);
        static dss::Fix32 getCosValueBy15(int angle, int max);   // DQ VI: cosine read from a 15 degree table
    };
}

const short* getUnusedCalcShortA();
const short* getUnusedCalcShortB();
const int* getUnusedCalcIntA();
const int* getUnusedCalcIntB();
