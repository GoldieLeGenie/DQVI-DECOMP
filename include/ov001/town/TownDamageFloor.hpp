#pragma once
#include <globaldefs.h>
#include "main/cmn/WalkEffect.hpp"

// DQ VI: the town damage floors (cmn::WalkEffect, DQ V's CommonWalkDamage)
struct TownDamageFloor : cmn::WalkEffect {
    dss::Fix32Vector3 nowPos_;                  // 0x20
    dss::Fix32Vector3 nextPos_;                 // 0x2C
    int check_;                                 // 0x38

    static const dss::Fix32 puddleHeight_;     // puddle splash above the surface
    static const dss::Fix32 puddleDistance_;   // puddle splash in front of the member

    static TownDamageFloor& getSingleton();
    void setup();
    virtual bool checkBarrier();
    virtual bool checkPoison();
    virtual bool checkYogan();
    virtual bool checkPuddle();
    virtual bool checkHari();
    virtual void setPartyMemberColor(int index, dq6::WalkEffectType type);
    virtual void setPuddleEffect(int index);
    void checkDamageFloor(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos);
    void checkEncount();
};
