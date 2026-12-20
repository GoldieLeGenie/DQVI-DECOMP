#include "ov004/fld/FieldAction.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"

#pragma thumb on

fld::FieldPartyDraw* fld::FieldActionBase::partyDraw_;
fld::FieldParty* fld::FieldActionBase::party_;
int fld::FieldActionBase::move_;
dss::Fix32Vector3 fld::FieldActionBase::positionN_(0, 0, 0);
dss::Fix32Vector3 fld::FieldActionBase::moveVec_(0, 0, 0);

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}


void fld::FieldActionBase::moveNormal(const dss::Fix32& speed, const dss::Fix32& xspeed, const dss::Fix32& yspeed)
{
    if (dirInput_ != 0) {
        dirIdx_ = (unsigned int)remote_ >> 13;
        move_ = 1;
        switch (dirIdx_) {
        case 0:
            moveVec_.vx = 0L;
            moveVec_.vy = speed * -1;
            break;
        case 1:
            moveVec_.vx = xspeed;
            moveVec_.vy = yspeed * -1;
            break;
        case 2:
            moveVec_.vx = speed;
            moveVec_.vy = 0L;
            break;
        case 3:
            moveVec_.vx = xspeed;
            moveVec_.vy = yspeed;
            break;
        case 4:
            moveVec_.vx = 0L;
            moveVec_.vy = speed;
            break;
        case 5:
            moveVec_.vx = xspeed * -1;
            moveVec_.vy = yspeed;
            break;
        case 6:
            moveVec_.vx = speed * -1;
            moveVec_.vy = 0L;
            break;
        case 7:
            moveVec_.vx = xspeed * -1;
            moveVec_.vy = yspeed * -1;
            break;
        }
        positionN_ = position_ + moveVec_;
    } else {
        positionN_ = position_;
    }
}

void fld::FieldActionBase::endlessMove(dss::Fix32& rate1, dss::Fix32& rate2, short no)
{
    dss::Fix32Vector3 balVec[8];
    balVec[0] = dss::Fix32Vector3(0L, g_FieldPlayerInfo.getBalSpeed() * -1, 0L);
    balVec[1] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalXSpeed(), g_FieldPlayerInfo.getBalYSpeed() * -1, 0L);
    balVec[2] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalSpeed(), 0L, 0L);
    balVec[3] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalXSpeed(), g_FieldPlayerInfo.getBalYSpeed(), 0L);
    balVec[4] = dss::Fix32Vector3(0L, g_FieldPlayerInfo.getBalSpeed(), 0L);
    balVec[5] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalXSpeed() * -1, g_FieldPlayerInfo.getBalYSpeed(), 0L);
    balVec[6] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalSpeed() * -1, 0L, 0L);
    balVec[7] = dss::Fix32Vector3(g_FieldPlayerInfo.getBalXSpeed() * -1, g_FieldPlayerInfo.getBalYSpeed() * -1, 0L);
    if (no != -1) {
        dirIdx_ = no;
    } else if (dirInput_ != 0) {
        dirIdx_ = ((unsigned int)remote_ >> 13) & 7;
    }
    if (dirIdx_ % 2 == 0) {
        moveVec_ = balVec[dirIdx_] * rate1;
    } else {
        moveVec_ = balVec[dirIdx_] * rate2;
    }
    positionN_ = position_ + moveVec_;
}
