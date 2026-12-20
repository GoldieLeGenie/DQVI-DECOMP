#pragma once
#include <globaldefs.h>
#include "main/cmn/WalkEffect.hpp"
#include "main/dss/DssUtils.hpp"

namespace fld
{
    // DQ VI (iOS fld::FieldPlayerDoku): the damage floors of the field
    struct FieldPlayerDoku : cmn::WalkEffect {
        int blockAttr_;                         // 0x20
        int walkInfo_;                          // 0x24 set by setWalkInfo, used once by checkEffect
        dss::Fix32Vector3 nowPos_;              // 0x28
        dss::Fix32Vector3 nextPos_;             // 0x34

        static FieldPlayerDoku& getSingleton();
        void setup();
        virtual bool checkBarrier();
        virtual bool checkPoison();
        virtual void setPartyMemberColor(int index, dq6::WalkEffectType type);
        void setWalkInfo(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos);
        void checkEffect();
        void setBlockAttr(int blockAttr);
        void clearMove();
    };
} // namespace fld
