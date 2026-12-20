#pragma ipa file
#include "main/fld/FldCollision.hpp"
#include "main/fld/FldStage.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Matrix43.hpp"

static int g_floor_ret;

ARM FldCollision::FldCollision()
{
    polyIndex_ = -1;
    animObjectCheck_ = NULL;
}

ARM FldCollision::~FldCollision()
{
}

ARM bool FldCollision::setExitPosition(dss::Fix32Vector3* pos, int index)
{
    int polyNo = coll_GetPolyNoBySurface(g_fld->m_coll, index, 0);
    if (polyNo == -1) {
        pos->set(0, 0, 0);
        return false;
    }
    COLL_POLY polyInfo;
    coll_GetPoly(g_fld->m_coll, polyNo, &polyInfo);
    dss::Fix32Vector3* normal = (dss::Fix32Vector3*)&polyInfo.normal;
    dss::Fix32Vector3 axisY(0, 1, 0);
    dss::Fix32 dot = *normal * axisY;
    static const dss::Fix32 fix(0x8cd);
    if (dot.value < 0x165) {
        exitType_ = 0;
        dss::Fix32Vector3 sum;
        sum = *(dss::Fix32Vector3*)&polyInfo.vertex[0];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[1];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[2];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[3];
        sum /= 4;
        sum += *normal * fix;
        *pos = sum;
    } else {
        exitType_ = 1;
        dss::Fix32Vector3 sum;
        sum = *(dss::Fix32Vector3*)&polyInfo.vertex[0];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[1];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[2];
        sum += *(dss::Fix32Vector3*)&polyInfo.vertex[3];
        sum /= 4;
        sum.vy += 0x28;
        *pos = sum;
    }
    return true;
}

ARM dss::Fix32Vector3 FldCollision::compute(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32 surfaceR, dss::Fix32 preR, dss::Fix32& height)
{
    static const dss::Fix32 judgeLen(0xccd);
    if (*collisionFlag_ == 0) {
        return newPos;
    }
    g_floor_ret = getTick();
    floorPolygonNo_ = -1;
    polyIndex_ = -1;
    playerDirFlag_ = 0;
    eraseCheckCount_ = 0;
    dot_ = 0L;
    searchClear();
    dss::Fix32Vector3 retVec;
    searchFloorSurface(newPos, radius, judgeLen, retVec);
    dss::Fix32Vector3 correctedPosition;
    computeCollWall(oldPos, newPos, radius, surfaceR, preR, correctedPosition);
    correctedPosition.vy = oldPos.vy;
    dss::Fix32Vector3 fixYPos;
    computeCollFloor(correctedPosition, radius, fixYPos);
    correctedPosition.vy = oldPos.vy;
    height = fixYPos.vy - oldPos.vy;
    g_floor_ret = getTick() - g_floor_ret;
    return correctedPosition;
}

ARM void FldCollision::computeCollFloor(dss::Fix32Vector3& pos, dss::Fix32 radius, dss::Fix32Vector3& fixYPos)
{
    int ret = coll_SearchFloorPoly(g_fld->m_coll, (VecFx32*)&pos, radius.value, (VecFx32*)&fixYPos);
    if (ret < 0) {
        return;
    }
    floorPolygonNo_ = ret;
    if (coll_GetSurface(g_fld->m_coll, floorPolygonNo_) == -1 && surfaceType_[0] == -1) {
        surfaceType_[0] = 0;
        surfacePolyNo_[0] = floorPolygonNo_;
    }
}

ARM void FldCollision::searchClear()
{
    for (int i = 0; i < 24; i++) {
        surfaceType_[i] = -1;
    }
    searchObjectId_ = -1;
    floorMapUid_ = 0;
    floorMapUidPolyNo_ = -1;
}

ARM void FldCollision::computeCollWall(const dss::Fix32Vector3& oldPos, const dss::Fix32Vector3& newPos, dss::Fix32 collRad, dss::Fix32 searchRad, dss::Fix32 preRad, dss::Fix32Vector3& retPos)
{
    unsigned short count;
    retPos = oldPos;
    COLL_HEADER* coll = g_fld->m_coll;
    // DQ VI: no collision data, the character moves freely
    if (coll == NULL) {
        retPos = newPos;
        return;
    }
    id_ = -1;
    searchLen2.value = 0x7fffffff;
    unsigned short start = coll->floor_poly_size;
    count = start + (coll->wall_poly_size + coll->common_poly_size);
    newX = newPos.vx.value;
    newY = newPos.vy.value + collRad.value;
    newZ = newPos.vz.value;
    preR = preRad.value;
    radB = searchRad.value;
    radS = collRad.value;
    dss::Fix32Vector3 dirVec = newPos - oldPos;
    dirVec32.x = -dirVec.vx.value;
    dirVec32.y = -dirVec.vy.value;
    dirVec32.z = -dirVec.vz.value;
    collCount = 0;
    crossCount = 0;
    {
        COLL_HEADER* header = g_fld->m_coll;
        fx32 x = newPos.vx.value;
        fx32 z = newPos.vz.value;
        fx32 r = FX32_ONE;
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
    wallPolyCheck(newPos, coll->poly, start, count);
    wallPolyCheck(newPos, coll->ext_data->ext_coll, 0, coll->ext_data->ext_num);
    if (crossCount == 0) {
        retPos = newPos;
        id_ = -1;
        return;
    }
    int min_poly_no = -1;
    fx32 rr = FX_Mul(collRad.value, collRad.value);
    fx32 min;
    fx32 len;
    fx32 dz;
    long i;
    VecFx32 min_cross;
    VecFx32 cross;
    VecFx32 min_crossN;
    VecFx32 ret = FldStage::getVecFx32(newPos);
    int counter = 0;
    int signPolyNo = -1;
    while (true) {
        if (counter > 2) {
            retPos = oldPos;
            if (signPolyNo == -1) {
                signPolyNo = min_poly_no;
            }
            id_ = signPolyNo;
            return;
        }
        crossCount = 0;
        min = rr;
        for (i = 0; i < collCount; i++) {
            COLL_POLY* poly = nextList[i];
            if (poly->flag & 1) {
                continue;
            }
            if (newY < poly->bbox[0].y - radS || newY > radS + poly->bbox[1].y) {
                continue;
            }
            if (coll_CheckLinePoint(&ret, radS, &poly->bbox[0], &poly->bbox[1], &poly->normal, &cross) != 1) {
                continue;
            }
            dz = cross.z - ret.z;
            len = FX_Mul(cross.x - ret.x, cross.x - ret.x) + FX_Mul(dz, dz);
            if (min > len + 2) {
                min = len;
                min_poly_no = collPolyNo[i];
                min_cross = cross;
                min_cross.y = oldPos.vy.value;
                crossCount++;
                if (nextList[i]->id != -1 || nextList[i]->obj_id != -1) {
                    signPolyNo = collPolyNo[i];
                }
            }
            if (signPolyNo == -1) {
                if (nextList[i]->id != -1 || nextList[i]->obj_id != -1) {
                    signPolyNo = collPolyNo[i];
                }
            }
        }
        if (crossCount == 0) {
            retPos = FldStage::getFx32Vector3(ret);
            if (signPolyNo == -1) {
                signPolyNo = min_poly_no;
            }
            id_ = signPolyNo;
            return;
        }
        VEC_Subtract(&ret, &min_cross, &min_crossN);
        min_crossN.y = 0;
        if (min_crossN.x == 0 && min_crossN.z == 0) {
            ret = min_cross;
        } else {
            VEC_Normalize(&min_crossN, &min_crossN);
            VEC_MultAdd(radS, &min_crossN, &min_cross, &ret);
        }
        counter++;
    }
}
