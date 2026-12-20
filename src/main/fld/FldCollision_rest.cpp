// FldCollision.cpp, part 2 (0x020436ec-0x02044cfc, after computeCollWall)
#pragma ipa file
#include "main/fld/FldCollision.hpp"
#include "main/fld/FldStage.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Matrix43.hpp"

inline int fld::FLDObject::CollCrossCheck(VecFx32* pos0, VecFx32* pos1, int start, fx32* len)
{
    if (start == 0) {
        m_cross_pos = *pos0;
        VEC_Subtract(pos1, pos0, &m_cross_dir);
        VEC_Normalize(&m_cross_dir, &m_cross_dir);
        m_cross_len = VEC_Distance(pos0, pos1);
    }
    return coll_CrossCheck(m_coll, &m_cross_pos, &m_cross_dir, m_cross_len, start, len);
}

ARM bool FldCollision::checkSignPoly(const dss::Fix32Vector3& newPos, dss::Fix32Vector3& cross, int polyNo, COLL_POLY* poly)
{
    dss::Fix32 len2;
    if (poly->obj_id != -1) {
        if (isAnimObject(searchObjectId_) == true) {
            return true;
        }
        if (isAnimObject(poly->obj_id) == true) {
            searchObjectId_ = poly->obj_id;
            searchPolyNo_ = polyNo;
            searchLen2 = len2;
            return true;
        }
        len2 = (cross - newPos).lengthsq();
        if (len2 < searchLen2) {
            dss::Fix32Vector3 vec = cross - newPos;
            vec.vy = 0L;
            vec.normalize();
            if (playerDirFlag_ == 0) {
                playerDir_.vx.value = 0;
                playerDir_.vy.value = 0;
                playerDir_.vz.value = FX32_ONE;
                dss::Matrix43 mat;
                mat.setRotY(playerIdx_);
                playerDir_ = mat * playerDir_;
                playerDirFlag_ = 1;
            }
            dss::Fix32 dot = playerDir_ * vec;
            if (dot > dss::Fix32(0x800) && dot >= dot_) {
                searchObjectId_ = poly->obj_id;
                searchPolyNo_ = polyNo;
                searchLen2 = len2;
                dot_ = dot;
            }
        }
    }
    if (poly->id != -1) {
        if (poly->id & 0xa0000) {
            len2.value = FX_Mul(cross.vx.value - newPos.vx.value, cross.vx.value - newPos.vx.value) + FX_Mul(cross.vz.value - newPos.vz.value, cross.vz.value - newPos.vz.value);
            if (surfaceType_[10] != -1 && surfaceLen < len2) {
                return true;
            }
            surfaceLen = len2;
        }
        if (isEraseSurfaceId(poly->id) == true) {
            eraseCheckSurface_[eraseCheckCount_] = poly->id;
            eraseCheckCount_++;
            return true;
        }
        int tempSurfaceID = poly->id;
        unsigned int type = (unsigned int)tempSurfaceID >> 16;
        if (surfaceType_[type] == -1) {
            surfaceType_[type] = tempSurfaceID;
            surfacePolyNo_[type] = polyNo;
        } else {
            dss::Fix32Vector3 p1 = FldStage::getFx32Vector3(poly->bbox[0]);
            dss::Fix32Vector3 p2 = FldStage::getFx32Vector3(poly->bbox[1]);
            p1.vy = p2.vy = 0L;
            dss::Fix32Vector3 tpos(newPos);
            tpos.vy = 0L;
            if ((tpos - p1) * (p1 - p2) > dss::Fix32(0L)) {
                return true;
            }
            if ((tpos - p2) * (p2 - p1) > dss::Fix32(0L)) {
                return true;
            }
            if (type == 0xc) {
                COLL_POLY oldPoly;
                coll_GetPoly(g_fld->m_coll, surfacePolyNo_[type], &oldPoly);
                dss::Fix32Vector3 newNormal = FldStage::getFx32Vector3(poly->normal);
                dss::Fix32Vector3 oldNormal = FldStage::getFx32Vector3(oldPoly.normal);
                if (playerDirFlag_ == 0) {
                    playerDir_.vx.value = 0;
                    playerDir_.vy.value = 0;
                    playerDir_.vz.value = FX32_ONE;
                    dss::Matrix43 mat;
                    mat.setRotY(playerIdx_);
                    playerDir_ = mat * playerDir_;
                    playerDirFlag_ = 1;
                }
                if (oldNormal * playerDir_ < newNormal * playerDir_) {
                    return true;
                }
            }
            surfaceType_[type] = tempSurfaceID;
            surfacePolyNo_[type] = polyNo;
        }
    }
    return true;
}

ARM int FldCollision::characterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32Vector3* retPos, int type)
{
    int ret = -1;
    if (type & 1) {
        ret = coll_GetNextMove(g_fld->m_coll, (VecFx32*)&oldPos, (VecFx32*)&newPos, radius.value, (VecFx32*)retPos);
    } else {
        COLL_HEADER* header = g_fld->m_coll;
        fx32 x = newPos.vx.value;
        fx32 z = newPos.vz.value;
        fx32 r = radius.value;
        VecFx32 p0;
        VecFx32 p1;
        p0.x = x - r;
        p1.x = x + r;
        p0.z = z - r;
        p1.z = z + r;
        if (header->check_point[0].x > p0.x || header->check_point[0].z > p0.z || header->check_point[1].x < p1.x || header->check_point[1].z < p1.z) {
            p0.x -= r;
            p1.x += r;
            p0.z -= r;
            p1.z += r;
            p0.y = 0;
            p1.y = 0;
            header->check_point[0] = p0;
            header->check_point[1] = p1;
            coll_PreSearchWallPoly(header, &p0, &p1);
        }
    }
    if (type & 2) {
        retPos->vy += radius * 2;
        coll_SearchFloorPoly(g_fld->m_coll, (VecFx32*)retPos, radius.value, (VecFx32*)retPos);
        retPos->vy -= radius;
    }
    return ret;
}

ARM int FldCollision::getSearchObjectId()
{
    return searchObjectId_;
}

ARM int FldCollision::getSearchPolyNo()
{
    return searchPolyNo_;
}

ARM int FldCollision::boxCompute(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 rad, dss::Fix32Vector3* retVec)
{
    fx32 r;
    int polyNo;
    int surfaceId;
    unsigned int type;
    int ret;
    VecFx32 tpos, center, old_center, fixYPos;
    for (int i = 0; i < 24; i++) {
        surfaceType_[i] = -1;
        surfacePolyNo_[i] = -1;
    }
    searchObjectId_ = -1;
    searchPolyNo_ = -1;
    tpos = FldStage::getVecFx32(nowPos);
    center = FldStage::getVecFx32(nextPos);
    r = rad.value;
    polyNo = coll_GetNextMoveBox(g_fld->m_coll, &tpos, &center, r, &old_center);
    id_ = polyNo;
    int objNo = coll_GetObjId(g_fld->m_coll, polyNo);
    if (objNo != -1) {
        searchObjectId_ = objNo;
        searchPolyNo_ = polyNo;
    }
    surfaceId = coll_GetSurface(g_fld->m_coll, polyNo);
    if (surfaceId != -1) {
        type = (unsigned int)surfaceId >> 16;
        surfaceType_[type] = surfaceId;
        surfacePolyNo_[type] = polyNo;
    }
    fixYPos = old_center;
    ret = coll_SearchFloorPoly(g_fld->m_coll, &old_center, r, &fixYPos);
    if (ret >= 0) {
        floorPolygonNo_ = ret;
        if (coll_GetSurface(g_fld->m_coll, floorPolygonNo_) == -1 && surfaceType_[0] == -1) {
            surfaceType_[0] = 0;
            surfacePolyNo_[0] = floorPolygonNo_;
        }
    }
    *retVec = FldStage::getFx32Vector3(old_center);
    return polyNo;
}

ARM bool FldCollision::checkCrossPolygon(VecFx32& pos, VecFx32& pos1, int polyNo)
{
    bool ret = false;
    COLL_HEADER* header = g_fld->m_coll;
    if (header->poly[polyNo].flag & 1) {
        return ret;
    }
    VecFx32 dir;
    VEC_Subtract(&pos1, &pos, &dir);
    VEC_Normalize(&dir, &dir);
    fx32 len = VEC_Distance(&pos, &pos1);
    fx32 tmp_len;
    if (coll_TriangleIntersect(&pos, &dir, &header->poly[polyNo], 0, &tmp_len, NULL, NULL)) {
        if (tmp_len <= len) {
            ret = true;
        }
    } else if ((header->poly[polyNo].type & 1) == 1) {
        if (coll_TriangleIntersect(&pos, &dir, &header->poly[polyNo], 1, &tmp_len, NULL, NULL)) {
            if (tmp_len <= len) {
                ret = true;
            }
        }
    }
    return ret;
}

ARM int FldCollision::getSurfaceByType(int type)
{
    return surfaceType_[type];
}

ARM int FldCollision::checkCrossNum(VecFx32& pos0, VecFx32& pos1, int notFloor)
{
    int no = 0;
    int count = 0;
    int floorCount = g_fld->m_coll->floor_poly_size;
    fx32 len;
    while ((no = g_fld->CollCrossCheck(&pos0, &pos1, no, &len)) != -1) {
        if (notFloor == true && no < floorCount) {
            no++;
            continue;
        }
        count++;
        no++;
    }
    return count;
}

ARM int FldCollision::checkCrossNumCheckUnder(VecFx32& pos0, VecFx32& pos1, int notFloor)
{
    int no = 0;
    int count = 0;
    int floorCount = g_fld->m_coll->floor_poly_size;
    fx32 len;
    while ((no = g_fld->CollCrossCheck(&pos0, &pos1, no, &len)) != -1) {
        if (notFloor == true && no < floorCount) {
            no++;
            continue;
        }
        if (len < 0) {
            no++;
        } else {
            count++;
            no++;
        }
    }
    return count;
}

// DQ VI: surfaces (and polygons) crossed by the segment, at most max
ARM void FldCollision::getCrossSurfaceAndPoly(VecFx32& pos0, VecFx32& pos1, int* surface, int* polyNo, int max, int notFloor)
{
    int no = 0;
    int count = 0;
    int floorCount = g_fld->m_coll->floor_poly_size;
    fx32 len;
    while ((no = g_fld->CollCrossCheck(&pos0, &pos1, no, &len)) != -1) {
        if (notFloor == true && no < floorCount) {
            no++;
            continue;
        }
        if (len < 0) {
            no++;
            continue;
        }
        int polySurface = coll_GetSurface(g_fld->m_coll, no);
        if (polySurface == -1) {
            no++;
            continue;
        }
        if (count < max) {
            surface[count] = polySurface;
            polyNo[count] = no;
        }
        count++;
        no++;
        if (count >= max) {
            return;
        }
    }
}

// DQ VI
ARM void FldCollision::getCrossSurface(VecFx32& pos0, VecFx32& pos1, int* surface, int max, int notFloor)
{
    int no = 0;
    int count = 0;
    int floorCount = g_fld->m_coll->floor_poly_size;
    fx32 len;
    while ((no = g_fld->CollCrossCheck(&pos0, &pos1, no, &len)) != -1) {
        if (notFloor == true && no < floorCount) {
            no++;
            continue;
        }
        if (len < 0) {
            no++;
            continue;
        }
        int polySurface = coll_GetSurface(g_fld->m_coll, no);
        if (polySurface == -1) {
            no++;
            continue;
        }
        if (count < max) {
            surface[count] = polySurface;
        }
        count++;
        no++;
        if (count >= max) {
            return;
        }
    }
}

ARM int FldCollision::checkCrossNumEraseSurface(VecFx32 pos0, VecFx32 pos1, int surface, int notFloor, int& polyNo)
{
    int no = 0;
    int count = 0;
    int floorCount = g_fld->m_coll->floor_poly_size;
    fx32 len;
    while ((no = g_fld->CollCrossCheck(&pos0, &pos1, no, &len)) != -1) {
        if (notFloor == true && no < floorCount) {
            no++;
            continue;
        }
        int polySurface = coll_GetSurface(g_fld->m_coll, no);
        if ((polySurface & 0xffff0000) == surface & 0xffff0000) {
            no++;
            continue;
        }
        if (len < 0) {
            no++;
        } else {
            polyNo = no;
            count++;
            no++;
        }
    }
    return count;
}

// DQ VI: sets bit 0 of the flags of a polygon
ARM void FldCollision::setPolyFlag(int polyNo)
{
    COLL_HEADER* coll = g_fld->m_coll;
    if (coll->poly_size > polyNo && polyNo >= 0) {
        coll->poly[polyNo].flag |= 1;
    }
}

ARM bool FldCollision::getObjectPos(int objectID, int polyNo, dss::Fix32Vector3* pos)
{
    pos->vx = 0L;
    pos->vy = 0L;
    pos->vz = 0L;
    dss::Fix32Vector3 tpos[6];
    dss::Fix32Vector3 center;
    COLL_POLY* collPoly;
    int move = 1;
    int next = 0;
    int no = polyNo;
    int count = 0;
    dss::Fix32Vector3* tp;
    COLL_HEADER* header = g_fld->m_coll;
    int size = header->poly_size;
    if (polyNo == 0) {
        no = coll_GetPolyNoByMapObj(header, objectID, polyNo);
        if (no == -1) {
            return false;
        }
    }
    if (header->poly[no].obj_id != objectID || no >= size) {
        return false;
    }
    if (objectID == -1) {
        return false;
    }
    tp = tpos;
    while (true) {
        collPoly = &header->poly[no];
        if (objectID != collPoly->obj_id || no < 0 || no >= size || next == 2 || count == 4) {
            break;
        }
        center.set(0, 0, 0);
        if (collPoly->type & 1) {
            for (int i = 0; i < 4; i++) {
                center.vx.value += collPoly->vertex[i].x;
                center.vy.value += collPoly->vertex[i].y;
                center.vz.value += collPoly->vertex[i].z;
            }
            center /= 4;
        } else {
            for (int i = 0; i < 3; i++) {
                center.vx.value += collPoly->vertex[i].x;
                center.vy.value += collPoly->vertex[i].y;
                center.vz.value += collPoly->vertex[i].z;
            }
            center /= 3;
        }
        *tp = center;
        tp++;
        no += move;
        count++;
        if (no < size) {
            if (header->poly[no].obj_id != objectID) {
                next++;
                no = polyNo - 1;
                move = -1;
            }
        } else {
            next++;
            no = polyNo - 1;
            move = -1;
        }
    }
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            tpos[i].vx /= count;
            tpos[i].vy /= count;
            tpos[i].vz /= count;
            *pos += tpos[i];
        }
    } else {
        return false;
    }
    return true;
}

ARM void FldCollision::searchFloorSurface(dss::Fix32Vector3& pos, dss::Fix32 radius, dss::Fix32 judgeLen, dss::Fix32Vector3& retVec)
{
    int no;
    unsigned int type;
    int tempSurfaceID;
    floorSurfaceId_ = -1;
    no = coll_SearchFloorPoly2(g_fld->m_coll, (VecFx32*)&pos, radius.value, 0, judgeLen.value, (VecFx32*)&retVec);
    while (no != -1) {
        tempSurfaceID = coll_GetSurface(g_fld->m_coll, no);
        if (tempSurfaceID != -1) {
            if (isEraseSurfaceId(tempSurfaceID) == false) {
                type = (unsigned int)tempSurfaceID >> 16;
                surfaceType_[type] = tempSurfaceID;
                surfacePolyNo_[type] = no;
                floorSurfaceId_ = tempSurfaceID;
            }
        } else if (surfaceType_[0] != 0) {
            surfaceType_[0] = 0;
            surfacePolyNo_[0] = floorPolygonNo_;
        }
        if (g_fld->m_coll->poly[no].uid != 0) {
            floorMapUid_ = g_fld->m_coll->poly[no].uid;
            floorMapUidPolyNo_ = no;
        }
        no = coll_SearchFloorPoly2(g_fld->m_coll, (VecFx32*)&pos, radius.value, no + 1, judgeLen.value, (VecFx32*)&retVec);
    }
}

ARM bool FldCollision::isAnimObject(int objectId)
{
    if (animObjectCheck_ == NULL) {
        return false;
    }
    return animObjectCheck_->isAnimObject(g_fld, objectId);
}

ARM void FldCollision::setEraseSurface(int surfaceId, bool flag)
{
    for (int i = 0; i < eraseSurfaceCount_; i++) {
        if (surfaceId == eraseSurfaceId_[i]) {
            if (flag == false) {
                eraseSurfaceId_[i] = -1;
                return;
            }
        } else if (eraseSurfaceId_[i] == -1 && flag == true) {
            eraseSurfaceId_[i] = surfaceId;
            return;
        }
    }
    if (flag == true) {
        eraseSurfaceId_[eraseSurfaceCount_] = surfaceId;
        eraseSurfaceCount_++;
    }
}

ARM void FldCollision::resetEraseSurface()
{
    eraseSurfaceCount_ = 0;
}

ARM bool FldCollision::isEraseSurfaceId(int surfaceId)
{
    for (int i = 0; i < eraseSurfaceCount_; i++) {
        if (surfaceId == eraseSurfaceId_[i]) {
            return true;
        }
    }
    return false;
}

ARM void FldCollision::wallPolyCheck(const dss::Fix32Vector3& newPos, COLL_POLY* poly, int start, int count)
{
    dss::Fix32Vector3 temp;
    VecFx32* bboxA;
    VecFx32* bboxB;
    VecFx32* normal;
    for (int i = start; i < count; i++) {
        COLL_POLY* p = &poly[i];
        bboxA = &p->bbox[0];
        bboxB = &p->bbox[1];
        normal = &p->normal;
        if (p->flag & 1) {
            continue;
        }
        if (newX < MATH_MIN(bboxA->x, bboxB->x) - preR || newX > preR + MATH_MAX(bboxA->x, bboxB->x)) {
            continue;
        }
        if (newZ < MATH_MIN(bboxA->z, bboxB->z) - preR || newZ > preR + MATH_MAX(bboxA->z, bboxB->z)) {
            continue;
        }
        if (newY < MATH_MIN(bboxA->y, bboxB->y) - radS || newY > radS + MATH_MAX(bboxA->y, bboxB->y)) {
            continue;
        }
        if (collCount < 30) {
            nextList[collCount] = p;
            collPolyNo[collCount] = i;
        }
        collCount++;
        if (VEC_DotProduct(&dirVec32, normal) < 0) {
            continue;
        }
        if (coll_CheckLinePoint((VecFx32*)&newPos, radB, bboxA, bboxB, normal, (VecFx32*)&temp) == 0) {
            continue;
        }
        if (checkSignPoly(newPos, temp, i, p)) {
            crossCount++;
        }
    }
}

ARM int FldCollision::getFrontPoly(int polyNo, int objNo)
{
    COLL_POLY coll0;
    coll_GetPoly(g_fld->m_coll, polyNo, &coll0);
    dss::Fix32Vector3 normal0 = FldStage::getFx32Vector3(coll0.normal);
    int no = coll_GetPolyNoByMapObj(g_fld->m_coll, objNo, 0);
    while (no != -1) {
        COLL_POLY coll1;
        coll_GetPoly(g_fld->m_coll, no, &coll1);
        dss::Fix32Vector3 normal1 = FldStage::getFx32Vector3(coll1.normal);
        if ((normal0 * normal1).value < -0xf74) {
            return no;
        }
        no = coll_GetPolyNoByMapObj(g_fld->m_coll, objNo, no + 1);
    }
    return -1;
}

ARM bool FldCollision::isEraseHitSurface(int surfaceId)
{
    for (int i = 0; i < eraseCheckCount_; i++) {
        if (surfaceId == eraseCheckSurface_[i]) {
            return true;
        }
    }
    return false;
}
