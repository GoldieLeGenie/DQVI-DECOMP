#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownPlayerManager.hpp"

inline char dq6::level::FloorParam::getSave()
{
    return byte_5 & 0xf;
}

inline dq6::level::FloorParam* dq6::level::FloorParam::getRecord(int index)
{
    return (FloorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

cmn::CommonPartyInfo cmn::g_cmnPartyInfo;

THUMB cmn::CommonPartyInfo::CommonPartyInfo()
{
    position_.set(0, 0, 0);
    startPos_.set(0, 0, 0);
    iceStartPos_.set(0, 0, 0);
    menuAction_ = 0;
    rideOnType_ = 0;
    prevLocation_ = 0;
    playerMoved_ = 0;
    isOnIce_ = 0;
    keepRideOn_ = 0;
    isClimbing_ = 0;
    playFallSe_ = 1;
    ctrlID_ = 0;
    iceCount_ = 0;
    dirIdx_ = 0;
    drawSelfChara_ = 0;
    climbSurfaceId_ = -1;
    unused_58 = 0;
    unused_5c = 0;
    unused_60 = 0;
    unused_64 = 0;
    unused_68 = 0;
    unused_70 = 0;
    widenSymbolSearch_ = 0;
    unused_74 = 1;
    unused_78 = -1;
    unused_7c = -1;
    unused_80 = 100;
}

THUMB void cmn::CommonPartyInfo::initialize()
{
    startPos_.set(0, 0, 0);
    iceStartPos_.set(0, 0, 0);
    menuAction_ = 0;
    rideOnType_ = 0;
    prevLocation_ = 0;
    playerMoved_ = 0;
    isOnIce_ = 0;
    keepRideOn_ = 0;
    isClimbing_ = 0;
    playFallSe_ = 1;
    ctrlID_ = 0;
    iceCount_ = 0;
    dirIdx_ = 0;
    drawSelfChara_ = 0;
    climbSurfaceId_ = -1;
}

THUMB void cmn::CommonPartyInfo::callCarriage()
{
    status::g_Party.carriage_ = 1;
    status::g_StageAttribute.setCarriageEnable(true);
    status::g_StageAttribute.setCarriageEnter(true);
    GameManager::getSingleton().resetParty();
}

THUMB int cmn::CommonPartyInfo::isAbortSaveTown()
{
    if (utl::PartUtility::isFieldPart() == 1) {
        return 1;
    }
    if (utl::PartUtility::isTownPart() == 1) {
        if (twn::TownPlayerManager::getSingleton().isSaveAndBattleOK() == false) {
            return 0;
        }
    }
    return dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(g_Global.nextMapNameId))->getSave();
}

THUMB int cmn::CommonPartyInfo::isAbortSaveDungeon()
{
    if (utl::PartUtility::isFieldPart() == 1) {
        return 1;
    }
    if (g_Global.areaNo_ >= 0x3c && g_Global.areaNo_ <= 0x5d) {
        if (utl::PartUtility::isTownPart() == 1) {
            if (twn::TownPlayerManager::getSingleton().isSaveAndBattleOK() == false) {
                return 0;
            }
        }
        return dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(g_Global.nextMapNameId))->getSave();
    }
    return 1;
}
