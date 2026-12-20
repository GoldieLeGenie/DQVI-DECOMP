#pragma ipa file
#include "ov004/fld/FieldActionCalculate.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

short fld::FieldActionCalculate::getDir8ByVector3(dss::Fix32Vector3& vec)
{
    int ret;
    dss::Fix32 cos22(0.9238f);
    dss::Fix32 sin22(0.3826f);
    dss::Fix32Vector3 dir = vec;
    dir.normalize();
    if (dir.vy <= dss::Fix32(0L)) {
        if (dir.vx >= cos22) {
            ret = 2;
        } else if (dir.vx >= sin22) {
            ret = 1;
        } else if (dir.vx >= sin22 * -1) {
            ret = 0;
        } else if (dir.vx >= cos22 * -1) {
            ret = 7;
        } else {
            ret = 6;
        }
        return ret;
    }
    if (dir.vx >= cos22) {
        ret = 2;
    } else if (dir.vx >= sin22) {
        ret = 3;
    } else if (dir.vx >= sin22 * -1) {
        ret = 4;
    } else if (dir.vx >= cos22 * -1) {
        ret = 5;
    } else {
        ret = 6;
    }
    return ret;
}

short fld::FieldActionCalculate::getDir8RotIdx(short idx, int rot)
{
    int step;
    if (rot < 0) {
        step = -1;
    } else {
        step = 1;
    }
    while (rot != 0) {
        idx += step;
        if (idx < 0) {
            idx = 7;
        } else if (idx > 7) {
            idx = 0;
        }
        rot -= step;
    }
    return idx;
}

dss::Fix32Vector3 fld::FieldActionCalculate::getVector3ByDir8(short dir)
{
    static const dss::Fix32Vector3 dirVec[8] = {
        dss::Fix32Vector3(0.0f, -1.0f, 0.0f),
        dss::Fix32Vector3(0.7f, -0.7f, 0.0f),
        dss::Fix32Vector3(1.0f, 0.0f, 0.0f),
        dss::Fix32Vector3(0.7f, 0.7f, 0.0f),
        dss::Fix32Vector3(0.0f, 1.0f, 0.0f),
        dss::Fix32Vector3(-0.7f, 0.7f, 0.0f),
        dss::Fix32Vector3(-1.0f, 0.0f, 0.0f),
        dss::Fix32Vector3(-0.7f, -0.7f, 0.0f),
    };
    return dirVec[dir];
}

int fld::FieldActionCalculate::getIdxByParam4(int param)
{
    switch (param) {
    case 0:
        return 4;
    case 1:
        return 2;
    case 2:
        return 0;
    case 4:
        return 6;
    }
    return 4;
}

bool fld::FieldActionCalculate::searchObject(const dss::Fix32Vector3& searchPos, const dss::Fix32Vector3& pos, dss::Fix32 dr)
{
    bool ret = false;
    dss::Fix32Vector3 vec;
    int dy = searchPos.vy.value / 0x10000 - pos.vy.value / 0x10000;
    int dx = searchPos.vx.value / 0x10000 - pos.vx.value / 0x10000;
    if (dss::abs(dx) < 3 && dss::abs(dy) < 3) {
        vec = pos - searchPos;
        vec.vz = 0L;
        if (vec.lengthsq() < dr * dr) {
            ret = true;
        }
    }
    return ret;
}

fld::FieldSymbolData* fld::FieldActionCalculate::getSearchSymbolAttach(int left, int top, int right, int bottom, const dss::Fix32Vector3& pos, bool flag)
{
    int x = pos.vx.value / 0x1000;
    int y = pos.vy.value / 0x1000;
    int count = FieldStage::getSingleton()->fieldData.symbolCount_;
    for (int i = 0; i < count; i++) {
        FieldSymbolData* symbol = &FieldStage::getSingleton()->fieldData.symbol_[i];
        int dx = x - symbol->x_;
        if (dx >= left && dx <= right) {
            int dy = y - symbol->y_;
            if (dy >= top && dy <= bottom) {
                if (flag == true && symbol->type_ == 0x23) {
                    continue;
                }
                if (cmn::g_BasicMapLink.checkEraseSymbolNumber(symbol->uid_) == false) {
                    return symbol;
                }
            }
        }
    }
    return 0;
}

dss::Fix32Vector3 fld::FieldActionCalculate::getSymbolCollPos(dss::Fix32Vector3& pos, dss::Fix32Vector3& nextPos, dss::Fix32 r, int flag)
{
    dss::Fix32Vector3 ret = pos;
    int left = FieldPlayerInfo::SEARCH_LEFT;
    int right = FieldPlayerInfo::SEARCH_RIGHT;
    int top = FieldPlayerInfo::SEARCH_TOP;
    int bottom = FieldPlayerInfo::SEARCH_BOTTOM;
    if (cmn::g_cmnPartyInfo.widenSymbolSearch_ == 1) {
        int ir = r.value / 0x1000;
        top -= ir;
        left -= ir;
        right += ir;
        bottom += ir;
    }
    FieldSymbolData* symbol = getSearchSymbolAttach(left, top, right, bottom, pos, true);
    if (symbol != 0 && FieldCollMapManager::getSingleton()->isEraseCollSymbol(symbol->uid_) != true && symbol->type_ != 0xB && symbol->type_ != 0x23 &&
        flag == 1) {
        ret = nextPos;
    }
    return ret;
}

bool fld::FieldActionCalculate::isSymbolAttach(dss::Fix32Vector3& pos, dss::Fix32 r, bool flag)
{
    int left = FieldPlayerInfo::SEARCH_LEFT;
    int right = FieldPlayerInfo::SEARCH_RIGHT;
    int top = FieldPlayerInfo::SEARCH_TOP;
    int bottom = FieldPlayerInfo::SEARCH_BOTTOM;
    if (cmn::g_cmnPartyInfo.widenSymbolSearch_ == 1) {
        int ir = r.value / 0x1000;
        top -= ir;
        left -= ir;
        right += ir;
        bottom += ir;
    }
    FieldSymbolData* symbol = FieldStage::getSingleton()->fieldData.getSearchSymbolAttach(left, top, right, bottom, pos);
    if (symbol == 0) {
        return false;
    }
    if (flag == false) {
        return false;
    }
    if (symbol->type_ != 0x23) {
        return true;
    }
    return false;
}
