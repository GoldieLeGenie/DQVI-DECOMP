#pragma ipa file
#include "ov004/fld/FieldPlayer.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"

#pragma thumb on

fld::FieldPlayer::FieldPlayer()
{
}

fld::FieldPlayer::~FieldPlayer()
{
}

void fld::FieldPlayer::setup()
{
    initialize();
    actionRegist(FIELD_ACTION_WALK, &walk_);
    actionRegist(FIELD_ACTION_SHIP, &ship_);
    actionRegist(FIELD_ACTION_RURA, &rura_);
    actionRegist(FIELD_ACTION_CARPET, &carpet_);
    actionRegist(FIELD_ACTION_BED, &bed_);
    actionRegist(FIELD_ACTION_PEGASUS, &pegasus_);
    actionRegist(FIELD_ACTION_GO_TO_SEA, &goToSea_);
    actionRegist(FIELD_ACTION_GO_TO_DOWN, &goToDown_);
    moveType_ = getStartAction();
    actions_[moveType_]->setupAction();
    if (g_FieldPlayerInfo.rideType_ == 0) {
        g_FieldPlayerUtility.relocation();
    }
    g_FieldPlayerInfo.setDefaultAction(false);
}

void fld::FieldPlayer::cleanup()
{
}

void fld::FieldPlayer::execute()
{
    actions_[moveType_]->execute();
}

bool fld::FieldPlayer::update()
{
    int next;
    if (actions_[moveType_]->isActionEnd_ != 0) {
        next = actions_[moveType_]->nextActionType_;
    } else {
        next = getNextAction((FIELD_ACTION_TYPE)moveType_);
    }
    if (next != -1) {
        actions_[moveType_]->endAction();
        actions_[next]->setupAction();
        moveType_ = next;
        g_FieldPlayerInfo.setDefaultAction(false);
    }
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    return false;
}

int fld::FieldPlayer::getMoveType()
{
    return moveType_;
}

int fld::FieldPlayer::getStartAction()
{
    if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
        g_FieldPlayerInfo.setDefaultAction(true);
        return FIELD_ACTION_SHIP;
    }
    if (cmn::g_cmnPartyInfo.rideOnType_ == 4) {
        g_FieldPlayerInfo.setDefaultAction(true);
        if (cmn::g_cmnPartyInfo.menuAction_ == 0x17) {
            cmn::g_cmnPartyInfo.menuAction_ = 0;
        }
        return FIELD_ACTION_BED;
    }
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x1C) {
        cmn::g_cmnPartyInfo.menuAction_ = 0;
        g_FieldPlayerInfo.pegasusCall_ = 1;
        return FIELD_ACTION_PEGASUS;
    }
    return FIELD_ACTION_WALK;
}

int fld::FieldPlayer::getNextAction(FIELD_ACTION_TYPE type)
{
    switch (type) {
    case FIELD_ACTION_WALK:
        return getWalkNext();
    case FIELD_ACTION_SHIP:
        return getShipNext();
    case FIELD_ACTION_RURA:
        return getRuraNext();
    case FIELD_ACTION_CARPET:
        return getCarpetNext();
    case FIELD_ACTION_BED:
        return getBedNext();
    case FIELD_ACTION_PEGASUS:
        return getPegasusNext();
    case FIELD_ACTION_GO_TO_SEA:
        return -1;
    case FIELD_ACTION_GO_TO_DOWN:
        return -1;
    }
    return -1;
}

int fld::FieldPlayer::getWalkNext()
{
    if (g_FieldPlayerActionCheck.isActionRura()) {
        return FIELD_ACTION_RURA;
    }
    if (g_FieldPlayerActionCheck.isActionCarpet()) {
        return FIELD_ACTION_CARPET;
    }
    if (g_FieldPlayerActionCheck.isActionPegasus()) {
        return FIELD_ACTION_PEGASUS;
    }
    if (g_FieldPlayerActionCheck.isActionBed()) {
        return FIELD_ACTION_BED;
    }
    if (g_FieldPlayerActionCheck.isActionShip()) {
        return FIELD_ACTION_SHIP;
    }
    return -1;
}

int fld::FieldPlayer::getShipNext()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x1A) {
        return FIELD_ACTION_WALK;
    }
    if (g_FieldPlayerActionCheck.isActionRura()) {
        return FIELD_ACTION_RURA;
    }
    if (g_FieldPlayerActionCheck.isActionGoToFieldSea()) {
        return FIELD_ACTION_GO_TO_SEA;
    }
    if (g_FieldPlayerActionCheck.isActionGoToFieldDown()) {
        return FIELD_ACTION_GO_TO_DOWN;
    }
    return -1;
}

int fld::FieldPlayer::getRuraNext()
{
    return -1;
}

int fld::FieldPlayer::getCarpetNext()
{
    switch (cmn::g_cmnPartyInfo.menuAction_) {
    case 0x1A:
        return FIELD_ACTION_WALK;
    }
    return -1;
}

int fld::FieldPlayer::getBedNext()
{
    switch (cmn::g_cmnPartyInfo.menuAction_) {
    case 0x1A:
        return FIELD_ACTION_WALK;
    }
    return -1;
}

int fld::FieldPlayer::getPegasusNext()
{
    switch (cmn::g_cmnPartyInfo.menuAction_) {
    case 0x1A:
        return FIELD_ACTION_WALK;
    }
    return -1;
}

bool fld::FieldPlayer::isGetOffVehicle()
{
    switch (moveType_) {
    case FIELD_ACTION_CARPET:
        return carpet_.isGetOff();
    case FIELD_ACTION_BED:
        return bed_.isGetOff();
    case FIELD_ACTION_PEGASUS:
        return pegasus_.isGetOff();
    }
    return false;
}

void fld::FieldPlayer::execCollision()
{
}

void fld::FieldPlayer::execMove()
{
}
