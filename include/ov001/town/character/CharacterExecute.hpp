#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/character/TownCharacterMove.hpp"

// DQ VI (iOS names): the move / rotation / offset behaviours of the town characters.
// A TownCharacterBase holds a TownCharacterData at +0x0C and a CharacterExecute at +0xFC.

namespace twn {
    struct TOWN_SCRIPT_DATA {
        dss::Fix32Vector3 node[4];              // 0x00
        int num[4];                             // 0x30
        int frame;                              // 0x40
        int counter;                            // 0x44
        int isEnd;                              // 0x48
    };

    struct TownCharacterData {
        int enable_;                                // 0x00
        int charaIndex_;                            // 0x04
        int dir_;                                   // 0x08
        int ctrlNo_;                                // 0x0C
        dss::Fix32Vector3 position_;                // 0x10
        dss::Flag flag_;                            // 0x1C
        dss::Flag moveFlag_;                        // 0x20
        TOWN_SCRIPT_DATA script_;                   // 0x24
        dss::Fix32Vector3 objectOffset_;            // 0x70
        dss::Fix32Vector3 newPos_;                  // 0x7C
        TownCharacterMove move_;                    // 0x88
        short rotIdx_;                              // 0xDC
        short swingRoundRotIdx_;                               // 0xDE
        short targetRotIdx_;                        // 0xE0
        short mapUid_;                              // 0xE2
        char charaType_;                            // 0xE4 TownCharacterManager setup: CharaData type (1: sleeping)
        char voice_;                                // 0xE5
        char moveReserveNo_;                        // 0xE6
        char saveScript_;                           // 0xE7
        char changeColorNo_;                        // 0xE8
        char fadeNo_;                               // 0xE9
        char upAndDownNo_;                          // 0xEA
        char riseupNo_;                             // 0xEB
        char unused_ec[4];                             // 0xEC
    };

    class CharacterMoveBase {
    public:
        virtual void moveExecute(TownCharacterData* data) = 0;
        virtual void moveUpdate(TownCharacterData* data) = 0;
        virtual bool isMove(TownCharacterData* data) = 0;
        virtual bool isEnd(TownCharacterData* data) = 0;
        virtual void cleanup(TownCharacterData* data) = 0;
        virtual bool isHitPlayer(TownCharacterData* data);
        virtual void settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no);
    };

    class CharacterOffsetPosBase {
    public:
        virtual void setup(TownCharacterData* data) = 0;
        virtual void execute(TownCharacterData* data) = 0;
        virtual void cleanup(TownCharacterData* data) = 0;
        virtual bool isEnd(TownCharacterData* data) = 0;
    };

    class CharacterRotBase {
    public:
        virtual void setup(TownCharacterData* data) = 0;
        virtual void execute(TownCharacterData* data) = 0;
        virtual void cleanup(TownCharacterData* data) = 0;
        virtual bool isEnd(TownCharacterData* data) = 0;
    };

    class CharacterMoveToPoint : public CharacterMoveBase {
    public:
        static const dss::Fix32 PLAYER_TO_CHARA_LENGTH;

        virtual void moveExecute(TownCharacterData* data);
        virtual void moveUpdate(TownCharacterData* data);
        virtual bool isMove(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        virtual bool isHitPlayer(TownCharacterData* data);
        bool isSyncroStop(TownCharacterData* data);
        void setMoveToParty(TownCharacterData* data);
        void setNextMoveToParty(TownCharacterData* data);
        void setMoveToPoint(TownCharacterData* data);
    };

    class CharacterMoveRandom : public CharacterMoveBase {
    public:
        virtual void moveExecute(TownCharacterData* data);
        virtual void moveUpdate(TownCharacterData* data);
        virtual bool isMove(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        void setMoveRandom(dss::Fix32Vector3 min, dss::Fix32Vector3 max, dss::Fix32 speed, TownCharacterData* data);
    };

    class CharacterMoveJump : public CharacterMoveBase {
    public:
        virtual void moveExecute(TownCharacterData* data);
        virtual void moveUpdate(TownCharacterData* data);
        virtual bool isMove(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        void setJumpMove(dss::Fix32Vector3 target, int frame, TownCharacterData* data);
    };

    class CharacterMoveWithObject : public CharacterMoveBase {
    public:
        virtual void moveExecute(TownCharacterData* data);
        virtual void moveUpdate(TownCharacterData* data);
        virtual bool isMove(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        void setMoveWithObject(int uid, dss::Fix32Vector3& offset, int type, TownCharacterData* data);
    };

    class CharacterMovePassive : public CharacterMoveBase {
    public:
        static const dss::Fix32 passiveSpeed;
        static dss::Fix32 prevlen_;
        static int prevNo_;
        static unsigned char dir_;

        virtual void moveExecute(TownCharacterData* data);
        virtual void moveUpdate(TownCharacterData* data);
        virtual bool isMove(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        virtual bool isHitPlayer(TownCharacterData* data);
        virtual void settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no);
        void setMovePassive(TownCharacterData* data);
        void setPassiveRetPos(dss::Fix32Vector3& retPos, const dss::Fix32Vector3& playerPos, dss::Fix32Vector3& vec, dss::Fix32 len);
    };

    class CharacterRotEndless : public CharacterRotBase {
    public:
        virtual void setup(TownCharacterData* data);
        virtual void execute(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        void setRotEndless(short speed, TownCharacterData* data);
    };

    class CharacterRotNormal : public CharacterRotBase {
    public:
        virtual void setup(TownCharacterData* data);
        virtual void execute(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        void setRotFrame(int frame, short idx, int type, int flag, TownCharacterData* data);
        void setSimpleRot(short idx, int frame, int type, TownCharacterData* data);
    };

    class CharacterMoveEndless : public CharacterOffsetPosBase {
    public:
        virtual void setup(TownCharacterData* data);
        virtual void execute(TownCharacterData* data);
        virtual void cleanup(TownCharacterData* data);
        virtual bool isEnd(TownCharacterData* data);
        void setUpAndDown(dss::Fix32Vector3& offset, int frame, TownCharacterData* data);
    };

    class CharacterExecute {
    public:
        CharacterMoveBase* move_;                   // 0x00
        CharacterOffsetPosBase* offsetPos_;         // 0x04
        CharacterRotBase* rot_;                     // 0x08

        static CharacterMoveToPoint moveToPoint_;
        static CharacterMoveRandom moveRandom_;
        static CharacterMoveJump moveJump_;
        static CharacterMoveWithObject moveWithObject_;
        static CharacterMovePassive movePassive_;
        static CharacterRotEndless rotEndless_;
        static CharacterRotNormal rotNormal_;
        static CharacterMoveEndless moveEndless_;

        void initialize();
        void execute(TownCharacterData* data);
        void setMove(CharacterMoveBase* move);
        void cleanupMove(TownCharacterData* data);
        void setOffsetPos(CharacterOffsetPosBase* offsetPos);
        void cleanupOffsetPos(TownCharacterData* data);
        void setRot(CharacterRotBase* rot);
        void cleanupRot(TownCharacterData* data);
        bool isMove(TownCharacterData* data);
        bool isHitPlayer(TownCharacterData* data);
        void moveExecute(TownCharacterData* data);
        void moveUpdate(TownCharacterData* data);
        void settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no);
        void setMoveToPoint(TownCharacterData* data);
        void setMoveToParty(TownCharacterData* data);
        void setMoveRandom(dss::Fix32Vector3 min, dss::Fix32Vector3 max, dss::Fix32 speed, TownCharacterData* data);
        void setMoveJump(dss::Fix32Vector3 target, int frame, TownCharacterData* data);
        void setMoveWithObject(int uid, dss::Fix32Vector3& offset, int type, TownCharacterData* data);
        void setMovePassive(TownCharacterData* data);
        void setRotEndless(short speed, TownCharacterData* data);
        void resetRotEndless(TownCharacterData* data);
        void setSimpleRot(short idx, int frame, int type, TownCharacterData* data);
        void setRotFrame(int frame, short idx, int type, int flag, TownCharacterData* data);
        void setUpAndDown(dss::Fix32Vector3& offset, int frame, TownCharacterData* data);
        void cancelUpAndDown(TownCharacterData* data);
    };
}
