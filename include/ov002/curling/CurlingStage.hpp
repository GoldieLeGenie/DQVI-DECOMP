#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/fld/FldStage.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): the curling course map
    struct CurlingStage {
        static const int ERASE_MAX = 32;
        static const int BARRIER_MAX = 8;

        int eraseFlag_;                         // 0x000 an object is being erased
        int eraseUid_[ERASE_MAX];               // 0x004 objects erased at the end of their animation
        int eraseBarrierFlag_;                  // 0x084
        int eraseBarrierUid_[BARRIER_MAX];      // 0x088 barriers fading out
        unsigned char unused_a8[0x60];             // 0x0A8
        int eraseBarrierTimer_[BARRIER_MAX];    // 0x108
        unsigned char unused_128[0x64];            // 0x128
        int unused_18c;                            // 0x18C
        FldStage fldStage_;                     // 0x190

        CurlingStage();
        ~CurlingStage();
        static CurlingStage* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
        void addEraseUid(int uid);
        void addEraseBarrierUid(int uid);
        dss::Fix32Vector3 getMapUidPos(int uid);
        dss::Fix32Vector3 getUidPosForAll(int uid);
        int getCollPoly(int poly, COLL_POLY* out);
        int getFloorPolyNum();
        void eraseObject(int uid, int flag) { fldStage_.eraseObject(uid, flag); }
        void setMapUidAlpha(int uid, int alpha, int flag) { fldStage_.m_fld.SetMapUidAlpha(uid, alpha, flag); }
        void animLocation(int uid, int frame, int flag) { fldStage_.animLocation(uid, frame, flag); }
        void collEraseMapUid(int uid) { fldStage_.m_fld.CollEraseMapUid(uid); }
        void collGetPolyNormal(int uid, VecFx32* normal) { fldStage_.collGetPolyNormal(uid, normal); }
        void collGetPolyVertex(int uid, int index, VecFx32* vertex) { fldStage_.collGetPolyVertex(uid, index, vertex); }
        int collCheckWallNo(dss::Fix32Vector3& center, dss::Fix32 r, int start, dss::Fix32Vector3& retPos) { return fldStage_.collCheckWallNo(center, r, start, retPos); }
        int collSearchFloorPoly(dss::Fix32Vector3& point, dss::Fix32& height, dss::Fix32Vector3& retPos) { return fldStage_.collSearchFloorPoly(point, height, retPos); }
    };
}
