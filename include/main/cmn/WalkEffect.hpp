#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "GameInfo.hpp"

namespace dq6 {
    enum WalkEffectType {
        WALK_EFFECT_BARRIER = 0,
        WALK_EFFECT_POISON = 1,
        WALK_EFFECT_YOGAN = 2,
        WALK_EFFECT_HARI = 3,
        WALK_EFFECT_PUDDLE = 4,
        WALK_EFFECT_NONE = 5,
    };
}

namespace cmn {
    struct MEMBER_EFFECT {
        int type;                               // 0x00 dq6::WalkEffectType
        int counter;                            // 0x04
        int frame;                              // 0x08
    };

    // DQ VI (iOS WalkEffect): the damage floors (barrier, poison, lava, spikes, puddles) walked on by the party
    // (CommonWalkDamage in DQ V)
    struct WalkEffect {
        static const int MEMBER_EFFECT_COUNT = 7;
        static const int EFFECT_COUNT = 0x8e;

        // vtable                               // 0x00
        int seCounter_;                         // 0x04
        int nextSe_;                            // 0x08
        int nextSeType_;                        // 0x0C
        int nextWatSe_;                         // 0x10
        int watCounter_;                        // 0x14
        int count_;                             // 0x18 party members on the map (+2 for the carriage)
        int carriage_;                          // 0x1C 1: the carriage follows (indexes 1 and 2)

        static int topStride_;
        static int effectFlag_;
        static int walkCount_;
        static int partyStride_;
        static MEMBER_EFFECT memberEffect_[MEMBER_EFFECT_COUNT];
        static char effect_[EFFECT_COUNT];

        void setup();
        void clear();
        void checkWalk(dss::Fix32Vector3& position, dss::Fix32Vector3& prevPosition);
        void checkMapEffect();
        virtual bool checkBarrier() = 0;
        virtual bool checkPoison() = 0;
        virtual bool checkYogan();
        virtual bool checkPuddle();
        virtual bool checkHari();
        virtual void setPartyMemberColor(int playerIndex, dq6::WalkEffectType type) = 0;
        virtual void setPuddleEffect(int index);
        void checkEncount();
        bool checkWalkStride();
        void checkPartyEffect();
        void setSePlay();
        void setPartyEffect();
        bool isPlaySe();
        void setNextSe(int type);
        void resetMemberColor();
        int getEffectStride(dq6::WalkEffectType type);
        StageDamage getStageDamage(dq6::WalkEffectType type);
    };
}
