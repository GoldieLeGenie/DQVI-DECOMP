#include "main/status/StageInfo.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#pragma always_inline off

THUMB void status::StageInfo::initialize()
{
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    cmn::g_cmnPartyInfo.prevLocation_ = 0;
    unknown1E0_[1] = -1;
    unknown1E0_[2] = -1;
    magicMoveMap_ = -1;
    magicMoveAttr_ = -1;
    timeZone_ = TIME_ZONE_DAYTIME;
    initSymbolFlag();
    initFurnFlag();
    initDoorOpenFlag();
    resetVeil(true);
}

THUMB void status::StageInfo::collectMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY* pparty)
{
    for (int i = 0; i < 16; i++) {
        pparty->MAPVEIL_FLAG[i] = mapVeil_[i].flag_;
    }
    for (int i = 0; i < 16; i++) {
        pparty->MAPVEIL_OTHER_FLAG[i] = mapVeilOther_[i].flag_;
    }
    pparty->MAPVEIL_SMALL_FLAG = mapVeilSmall_.flag_;
    for (int i = 0; i < 48; i++) {
        pparty->MAPSYMBOL_FLAG[i] = symbolFlag_[i].flag_;
    }
    for (int i = 0; i < 256; i++) {
        pparty->FURN_FLAG[i] = furnFlag_[i].flag_;
    }
    for (int i = 0; i < 36; i++) {
        pparty->DOOR_FLAG[i] = doorFlag_[i].flag_;
    }
    for (int i = 0; i < 32; i++) {
        if (savetype == profile::SAVETYPE_RESUME) {
            pparty->BREAK_FLAG[i] = breakFlag_[i].flag_;
        } else {
            pparty->BREAK_FLAG[i] = 0;
        }
    }
    profile::ProfileUtility::collectFx32Vector3(&pparty->OVERVIEW_POSITION, &overviewPosition_);
    profile::ProfileUtility::collectFx32Vector3(&pparty->OVERVIEW_TEMP_POSITION, &overviewTempPosition_);
    pparty->TIMEZONE = timeZone_;
    pparty->RETURN_CHURCH = returnChurchData_;
    pparty->LOAD_CHURCH = loadChurchData_;
    pparty->FIELD_CHANGE = fieldChangeIndex_;
    pparty->STAGE_INFO[0] = unknown1E0_[0];
    pparty->STAGE_INFO[1] = unknown1E0_[1];
    pparty->STAGE_INFO[2] = unknown1E0_[2];
    pparty->STAGE_INFO[3] = magicMoveMap_;
    pparty->STAGE_INFO[4] = magicMoveAttr_;
}

THUMB void status::StageInfo::deliverMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY* pparty)
{
    for (int i = 0; i < 16; i++) {
        mapVeil_[i].flag_ = pparty->MAPVEIL_FLAG[i];
    }
    for (int i = 0; i < 16; i++) {
        mapVeilOther_[i].flag_ = pparty->MAPVEIL_OTHER_FLAG[i];
    }
    mapVeilSmall_.flag_ = pparty->MAPVEIL_SMALL_FLAG;
    for (int i = 0; i < 48; i++) {
        symbolFlag_[i].flag_ = pparty->MAPSYMBOL_FLAG[i];
    }
    for (int i = 0; i < 256; i++) {
        furnFlag_[i].flag_ = pparty->FURN_FLAG[i];
    }
    // as in DQ V, the door flags go to the profile here too
    for (int i = 0; i < 36; i++) {
        pparty->DOOR_FLAG[i] = doorFlag_[i].flag_;
    }
    for (int i = 0; i < 32; i++) {
        if (savetype == profile::SAVETYPE_RESUME) {
            breakFlag_[i].flag_ = pparty->BREAK_FLAG[i];
        } else {
            breakFlag_[i].flag_ = 0;
        }
    }
    profile::ProfileUtility::deliverFx32Vector3(&overviewPosition_, &pparty->OVERVIEW_POSITION);
    profile::ProfileUtility::deliverFx32Vector3(&overviewTempPosition_, &pparty->OVERVIEW_TEMP_POSITION);
    timeZone_ = (TIME_ZONE)pparty->TIMEZONE;
    returnChurchData_ = pparty->RETURN_CHURCH;
    loadChurchData_ = pparty->LOAD_CHURCH;
    fieldChangeIndex_ = pparty->FIELD_CHANGE;
    unknown1E0_[0] = pparty->STAGE_INFO[0];
    unknown1E0_[1] = pparty->STAGE_INFO[1];
    unknown1E0_[2] = pparty->STAGE_INFO[2];
    magicMoveMap_ = pparty->STAGE_INFO[3];
    magicMoveAttr_ = pparty->STAGE_INFO[4];
}
