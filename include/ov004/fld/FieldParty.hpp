#pragma once
#include <globaldefs.h>
#include "main/cmn/PartyMoveAction.hpp"
#include "main/dss/DssUtils.hpp"

namespace dq6
{
    enum TYPE_DIR4 {
        TYPE_DIR4_UP = 0,
        TYPE_DIR4_RIGHT = 1,
        TYPE_DIR4_DOWN = 2,
        TYPE_DIR4_LEFT = 3,
    };
} // namespace dq6

namespace fld
{
    struct FieldParty : cmn::PartyMoveAction {
        static const int COUNT_MAX = 20;

        int flagBashaArray_;                    // 0x2C
        int flagMoveToFirst_;                   // 0x30
        int LRreset_;                           // 0x34
        int memberCount_;                       // 0x38 DQ VI

        FieldParty();
        ~FieldParty();
        void setup();
        void cleanup();
        virtual void execute();
        void moveBashaUpdate();
        void setBashaArray(bool flag);
        void getSidePos(dq6::TYPE_DIR4 side, dss::Fix32Vector3& nowPos, dss::Fix32Vector3* nextPos, short* retIdx);
        void fixSidePos(dq6::TYPE_DIR4 side, int fix);
        void collisionSide(dq6::TYPE_DIR4 side, dss::Fix32Vector3* nextPos, short dirIdx);
        void moveAllPlayerToFirst();
        virtual const dss::Fix32Vector3& getMemberPos(int index);
        virtual void setMemberPos(int index, dss::Fix32Vector3& pos);
        virtual short getMemberDir(int index);
        virtual void setMemberDir(int index, short idx);
        void setAllPlayerAtFirst();
        void resetBashaCount();
        void setFormation(dss::Fix32Vector3& dirVec, short dirIdx);
        virtual int getMemberCount();
        void resetLRMove(bool flag);
        bool isBashaEnable();
    };
} // namespace fld
