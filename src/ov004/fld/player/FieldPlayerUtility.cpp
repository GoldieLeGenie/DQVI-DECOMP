#include "ov004/fld/FieldPlayerUtility.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

fld::FieldPlayerUtility fld::g_FieldPlayerUtility;

bool fld::FieldPlayerUtility::isCarpetGetOn()
{
    if (FieldActionCalculate::isSymbolAttach(cmn::g_cmnPartyInfo.position_, g_FieldPlayerInfo.getCarpetR(), true)) {
        return false;
    }
    if (isGetOffToWalk(cmn::g_cmnPartyInfo.position_) == false) {
        return false;
    }
    return FieldCollMapManager::getSingleton()->isEnable(6, g_Global.getFieldType(), cmn::g_cmnPartyInfo.position_, g_FieldPlayerInfo.getCarpetR());
}

bool fld::FieldPlayerUtility::isCarpetGetOff()
{
    return isGetOffToWalk(cmn::g_cmnPartyInfo.position_);
}

bool fld::FieldPlayerUtility::isBedGetOff()
{
    if (FieldStage::getSingleton()->getAttr(cmn::g_cmnPartyInfo.position_.vx.value / 0x10000, cmn::g_cmnPartyInfo.position_.vy.value / 0x10000) == 0x15) {
        return false;
    }
    if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), cmn::g_cmnPartyInfo.position_, g_FieldPlayerInfo.getWalkR())) {
        int x = cmn::g_cmnPartyInfo.position_.vx.value / 0x10000;
        int y = cmn::g_cmnPartyInfo.position_.vy.value / 0x10000;
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), x + 1, y)) {
            return true;
        }
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), x - 1, y)) {
            return true;
        }
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), x, y + 1)) {
            return true;
        }
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), x, y - 1)) {
            return true;
        }
    }
    return isGetOffToWalk(cmn::g_cmnPartyInfo.position_);
}

int fld::FieldPlayerUtility::getCollMoveType()
{
    int type = 1;
    switch (g_FieldPlayerInfo.rideType_) {
    case 0:
        type = 1;
        break;
    case 1:
        type = 2;
        break;
    case 2:
        type = 3;
        break;
    case 3:
        type = 5;
        break;
    case 4:
        type = 6;
        break;
    case 5:
        type = 4;
        break;
    }
    return type;
}

dss::Fix32Vector3 fld::FieldPlayerUtility::getCollOffset()
{
    dss::Fix32Vector3 offset(0, 0, 0);
    switch (g_FieldPlayerInfo.rideType_) {
    case 1:
        offset.vy -= g_FieldPlayerInfo.getShipHeight();
        break;
    case 2:
        offset.vy -= g_FieldPlayerInfo.getIslandHeight();
        break;
    case 3:
        offset.vy -= g_FieldPlayerInfo.getBubbleHeight();
        break;
    }
    return offset;
}

dss::Fix32 fld::FieldPlayerUtility::getMoveCollR()
{
    dss::Fix32 r = g_FieldPlayerInfo.walkR_;
    switch (g_FieldPlayerInfo.rideType_) {
    case 0:
        r = g_FieldPlayerInfo.getWalkR();
        break;
    case 1:
        r = g_FieldPlayerInfo.getShipR();
        break;
    case 2:
        r = g_FieldPlayerInfo.getIslandR();
        break;
    case 3:
        r = g_FieldPlayerInfo.getBubbleR();
        break;
    case 4:
        r = g_FieldPlayerInfo.getCarpetR();
        break;
    case 5:
        r = g_FieldPlayerInfo.getBedR();
        break;
    }
    return r;
}

void fld::FieldPlayerUtility::relocation()
{
    dss::Fix32Vector3 org = cmn::g_cmnPartyInfo.position_;
    dss::Fix32Vector3 pos = org;
    int type = getCollMoveType();
    int fieldType = g_Global.getFieldType();
    dss::Fix32 r = getMoveCollR();
    if (FieldCollMapManager::getSingleton()->isEnable(type, fieldType, pos, r) == false) {
        pos.vy.value -= 0x6000;
        cmn::wrapFieldPosition(pos.vx, pos.vy);
        FieldCollMapManager::getSingleton()->isEnable(type, fieldType, pos, r);
        cmn::g_cmnPartyInfo.position_ = pos;
    }
}

bool fld::FieldPlayerUtility::isGetOffToWalk(const dss::Fix32Vector3& pos)
{
    if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), pos, g_FieldPlayerInfo.getWalkR()) == false) {
        return false;
    }
    if (FieldStage::getSingleton()->getAttr(pos.vx.value / 0x10000, pos.vy.value / 0x10000) == 0x15) {
        return false;
    }
    FieldSymbolData* symbol = FieldStage::getSingleton()->fieldData.getSearchSymbolAttach(FieldPlayerInfo::SEARCH_LEFT, FieldPlayerInfo::SEARCH_TOP,
                                                                                           FieldPlayerInfo::SEARCH_RIGHT, FieldPlayerInfo::SEARCH_BOTTOM, pos);
    if (symbol == 0) {
        return true;
    }
    int uid = symbol->uid_;
    if (uid != -1) {
        switch (cmn::g_BasicMapLink.isSpecialLinkSymbol(uid)) {
        case 0: {
            util::StageLinkTarget link = util::StageLink::getLink(9999, uid);
            if (link.mapId_ > 0) {
                return false;
            }
            if (symbol->type_ == 0xb) {
                return false;
            }
            break;
        }
        case 3:
            break;
        case 4:
            break;
        }
    }
    return true;
}
