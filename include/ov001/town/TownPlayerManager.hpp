#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PlayerAction.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownActionClimb.hpp"
#include "ov001/town/player/TownActionDoor.hpp"
#include "ov001/town/player/TownActionFall.hpp"
#include "ov001/town/player/TownActionGimmick.hpp"
#include "ov001/town/player/TownActionIce.hpp"
#include "ov001/town/player/TownActionIkada.hpp"
#include "ov001/town/player/TownActionJump.hpp"
#include "ov001/town/player/TownActionKaidan.hpp"
#include "ov001/town/player/TownActionKaidanDown.hpp"
#include "ov001/town/player/TownActionKaifuku.hpp"
#include "ov001/town/player/TownActionRanaruta.hpp"
#include "ov001/town/player/TownActionRiremito.hpp"
#include "ov001/town/player/TownActionRope.hpp"
#include "ov001/town/player/TownActionRura.hpp"
#include "ov001/town/player/TownActionRuraFailed.hpp"
#include "ov001/town/player/TownActionShip.hpp"
#include "ov001/town/player/TownActionSpa.hpp"
#include "ov001/town/player/TownActionSube.hpp"
#include "ov001/town/player/TownActionTabi.hpp"
#include "ov001/town/player/TownActionTruck.hpp"
#include "ov001/town/player/TownActionWalk.hpp"

namespace twn {
    // DQ VI (iOS twn::TOWN_PLAYER_ACTION_TYPE order of the xxxNext functions)
    enum TOWN_PLAYER_ACTION_TYPE {
        ACTION_TYPE_WALK = 0,
        ACTION_TYPE_ROPE = 1,
        ACTION_TYPE_SUBE = 2,
        ACTION_TYPE_FALL = 3,
        ACTION_TYPE_KAIDAN = 4,
        ACTION_TYPE_SHIP = 5,
        ACTION_TYPE_IKADA = 6,
        ACTION_TYPE_DOOR = 7,
        ACTION_TYPE_RURA = 8,
        ACTION_TYPE_RURA_FAILED = 9,
        ACTION_TYPE_KAIFUKU = 10,
        ACTION_TYPE_ICE = 11,
        ACTION_TYPE_KAIDAN_DOWN = 12,
        ACTION_TYPE_CLIMB = 13,
        ACTION_TYPE_SPA = 14,
        ACTION_TYPE_JUMP = 15,
        ACTION_TYPE_GIMMICK = 16,
        ACTION_TYPE_NONE = -1,
    };

    // DQ VI (iOS twn::TownPlayerAction::TOWN_START_POS_TYPE)
    enum TOWN_START_POS_TYPE {
        START_POS_NORMAL = 0,                   // map link (BasicMapLink), checks the floor below
        START_POS_IDO_LINK = 1,                 // StageTemporary idoLink position
        START_POS_FALL = 2,                     // StageTemporary fall flag
        START_POS_FALL_DOWN = 3,                // high above the floor: fall
        START_POS_ROPE = 4,                     // on a rope surface (type 6)
        START_POS_CLIMB = 5,
        START_POS_KEEP = 6,                     // StageTemporary battleReturnFlag_ / CommonPartyInfo prevLocation_
    };

    enum CAMERA_ROT_TYPE {
        ROT_NONE = 0,
        ROT_TO_R = 1,
        ROT_TO_L = 2,
        ROT_TO_NORTH = 3,
        ROT_TO_NORTH_END = 4,
        ROT_TO_NORTH_FREE = 5,
    };

    enum EXIT_LOCK_TYPE {
        EXIT_LOCK_DOOR = 1,
        EXIT_LOCK_KAIDAN = 2,
        EXIT_LOCK_TABI = 4,
        EXIT_LOCK_RURA = 8,
    };

    enum RESET_EXIT_LOCK_TYPE {
        RESET_EXIT_LOCK_DOOR = 1,
        RESET_EXIT_LOCK_KAIDAN = 2,
        RESET_EXIT_LOCK_TABI = 4,
        RESET_EXIT_LOCK_RURA = 8,
        RESET_EXIT_ALL = -1,
    };

    // DQ VI layout (0x4E0); the base cmn::PlayerAction registers the actions in actions_[]
    struct TownPlayerAction : cmn::PlayerAction {
        TOWN_PLAYER_ACTION_TYPE actionType_;    // 0x08C
        TOWN_PLAYER_ACTION_TYPE prevType_;      // 0x090
        TownActionWalk townActionWalk_;         // 0x094
        TownActionDoor townActionDoor_;         // 0x0A0
        TownActionFall townActionFall_;         // 0x0E0
        TownActionIkada townActionIkada_;       // 0x118
        TownActionKaidan townActionKaidan_;     // 0x148
        TownActionSube townActionSube_;         // 0x18C
        TownActionRope townActionRope_;         // 0x1D4
        TownActionShip townActionShip_;         // 0x1F8
        TownActionRura townActionRura_;         // 0x278
        TownActionRuraFailed townActionRuraFailed_; // 0x2A4
        TownActionKaifuku townActionKaifuku_;   // 0x2D4
        TownActionIce townActionIce_;           // 0x2E4
        TownActionGimmick townActionGimmick_;   // 0x308
        TownActionKaidanDown townActionKaidanDown_; // 0x314
        TownActionClimb townActionClimb_;       // 0x3E4
        TownActionSpa townActionSpa_;           // 0x3F8
        TownActionJump townActionJump_;         // 0x474

        static const dss::Fix32 rageSurfaceR;
        static const dss::Fix32 objectR;
        static const dss::Fix32 fixR;
        static const dss::Fix32 ropeSpeed;
        static const dss::Fix32 fallH;
        static const dss::Fix32 kaidanR;
        static const dss::Fix32 shipCollR;
        static const dss::Fix32 shipSpeed;
        static const dss::Fix32 getOnOffSpeed;
        static const dss::Fix32 shipCtrLen;
        static const dss::Fix32 walkCtrLen;
        static const dss::Fix32 ruraSpeed;
        static const dss::Fix32 talkR;
        static const dss::Fix32 talkRR;
        static const dss::Fix32 changePreR;
        static const dss::Fix32 fallStartFix;

        TownPlayerAction();
        ~TownPlayerAction();
        void setup();
        void cleanup();
        void execute();
        void update();
        int isRemote();                         // DQ VI 0x02139884
        void setRemote(bool flag);
        TOWN_PLAYER_ACTION_TYPE getStartAction(TOWN_START_POS_TYPE type);
        TOWN_START_POS_TYPE getStartPosType();
        TOWN_START_POS_TYPE setupPosition(TOWN_START_POS_TYPE type);
        TOWN_PLAYER_ACTION_TYPE getNextAction(TOWN_PLAYER_ACTION_TYPE type);
        TOWN_PLAYER_ACTION_TYPE walkNext();
        TOWN_PLAYER_ACTION_TYPE ropeNext();
        TOWN_PLAYER_ACTION_TYPE subeNext();
        TOWN_PLAYER_ACTION_TYPE fallNext();
        TOWN_PLAYER_ACTION_TYPE kaidanNext();
        TOWN_PLAYER_ACTION_TYPE shipNext();
        TOWN_PLAYER_ACTION_TYPE ikadaNext();
        TOWN_PLAYER_ACTION_TYPE doorNext();
        TOWN_PLAYER_ACTION_TYPE ruraNext();
        TOWN_PLAYER_ACTION_TYPE rufaFailedNext();
        TOWN_PLAYER_ACTION_TYPE iceNext();
        TOWN_PLAYER_ACTION_TYPE gimmickNext();
        TOWN_PLAYER_ACTION_TYPE kaidanDownNext();
        TOWN_PLAYER_ACTION_TYPE climbNext();
        TOWN_PLAYER_ACTION_TYPE jumpNext();
        void setVehicle();
        int getPadInput();
        int getDirInput();
        virtual void execMove();
        virtual void execCollision();
    };

    struct TownPartyDraw {
        static const int PARTY_MAX = 8;

        // vtable                               // 0x0000
        DisplayCharacter partyCharacter_[8];    // 0x0004
        DataObject dataObject_[8];              // 0x1404
        int count_;                             // 0x1484
        int countReal_;                         // 0x1488
        int shadow_;                            // 0x148C
        int exe_;                               // 0x1490
        int effectPosFlag_;                     // 0x1494
        short charaIndex_[8];                   // 0x1498
        char partyDispAlpha_[8];                // 0x14A8
        dss::Fix32Vector3 effectPos_;           // 0x14B0

        static const unsigned short colorDoku;
        static const unsigned short colorBarrier;
        static const unsigned short colorYogan;

        TownPartyDraw();
        ~TownPartyDraw();
        void setBashaDraw();
        void setup();
        void separateSetup();
        // separatePos is virtual (DQ VI)
        void cleanup();
        void draw();
        void setPosition(int ctrl, const dss::Fix32Vector3& pos);
        void setRotate(int index, int dirIdx);
        void resetAlpha();
        void resetDrawPartyCount();
        void setDrawPartyOne();
        bool isPartyDrawNone();
        void setDrawPartyNone();
        void setAnimationOne(int flag);
        void setAnimation(int flag);
        void setWriggleCharacter(int flag);
        void setWriggleCharaAll(int flag);
        void setAlpha(int index, char value);
        void addAlpha(int index, char value);
        void execute();
        void setExcute(bool flag);
        void setShadowExec(bool flag);          // DQ VI: TownPlayerManager::setShadowExec in DQ V
        void setEffectPos(dss::Fix32Vector3& pos);
        void setEffectPosFlag(bool flag);
        void changePose(int playerIndex, int set);
        void setMemberShadow(int index, int flag);
        void setPlayerSize(int index, int charaIndex);
        void setSleep(int flag);
        void requestCharacterReload();
        void setVanAndBasha();
        void setMemberColor(int index, unsigned short color);
        int getMemberCharaIndex(int i);
        void setHueChange(int index, int type, int frame);
        bool checkCharaDraw(int index);         // DQ VI
        void setCharacterDraw(int index);       // DQ VI
        int getDQ6CharaIndex(int chara);        // DQ VI
        void setAlphaAll(char value);           // DQ VI
        void executeAll();                      // DQ VI: BillboardCharacter::execute of the 8 characters
        void changeAllPose(int set);            // DQ VI
        virtual void separatePos();             // DQ VI
    };

    enum SPEED_TYPE {
        SPEED_DEFALUT = 0,
        SPEED_TYPE1 = 1,
        SPEED_TYPE2 = 2,
    };

    struct TownPartyAction : cmn::PartyMoveAction {
        enum {
            START_ALPHA_CHANGE = 0,
            ALPHA_CHANGING = 1,
            ALPHA_CHANGE_END = 2,
        };

        int changeAlpha_;                       // 0x02C
        int partyAlphaFlag_[8];                 // 0x030
        cmn::MoveBase partyMove_[8];            // 0x050
        TownPartyDraw* partyDraw_;              // 0x2B0
        short counter_;                         // 0x2B4

        void setup();
        void cleanup();
        virtual void execute();
        virtual int getMemberCount();
        virtual const dss::Fix32Vector3& getMemberPos(int index);
        virtual short getMemberDir(int index);
        void setPosition(dss::Fix32Vector3& pos, short dir);
        void formationMoveUpdate();
        void jumpMoveUpdate();
        bool isEqualNextPos(int index);
        void setAllPotition(dss::Fix32Vector3& pos);
        void setMemberJump(int index);
        void setFormation(dss::Fix32Vector3& dirVec, short dirIdx, dss::Fix32 speed);
        int isFormationEnd();
        bool getMoveFirstFlag();
        void setMoveFirstFlag(bool flag);
    };

    struct TownPlayerManager : cmn::PlayerManager {
        struct SEARCH_RANGE {
            int uid1;                           // 0x0
            int uid2;                           // 0x4
        };

        TownPartyDraw partyDraw_;               // 0x0098
        TownPlayerAction player_;               // 0x1554
        TownPartyAction party_;                 // 0x1A34
        CAMERA_ROT_TYPE cameraLot_;             // 0x1CEC
        CAMERA_ROT_TYPE prev_cameraLot_;        // 0x1CF0
        int scriptType_;                        // 0x1CF4
        int execFlag_;                          // 0x1CF8
        int rotLock_;                           // 0x1CFC
        int allShadowReset_;                    // 0x1D00
        int scriptRotFlag_;                     // 0x1D04
        int scriptPlayer_;                      // 0x1D08
        int unused_1d0c;                           // 0x1D0C
        int menuSearch_;                        // 0x1D10
        int searchObject_;                      // 0x1D14 the map object searched last (DQ V searchMapUid_)
        int unused_1d18;                           // 0x1D18
        int scriptColl_;                        // 0x1D1C
        int riseupIndex_;                       // 0x1D20
        unsigned int walkCounter_;              // 0x1D24
        int defaultClip_;                       // 0x1D28
        int searchRangeCount_;                  // 0x1D2C
        SEARCH_RANGE searchRange_[4];           // 0x1D30 script search ranges of map uids (DQ V uid1_/uid2_)
        int objMoveUid_;                        // 0x1D50
        int mapObjPosToPc_;                     // 0x1D54 this map object follows the player
        dss::Fix32Vector3 objMovePos_;          // 0x1D58
        short frmDirIdx_;                       // 0x1D64

        TownPlayerManager();
        ~TownPlayerManager();
        static TownPlayerManager& getSingleton();
        // DQ VI vtable (0x021565d4): cmn::PlayerManager's 26 slots
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual dss::Fix32Vector3& getPosition();
        virtual short getDirection();
        virtual void setDirection(short idx);
        virtual void resetParty();
        virtual void requestCharacterReload();
        virtual int getPartyDrawCount();
        virtual void resetDrawPartyCount();
        virtual void setPartyDrawOne();
        virtual void setDrawPartyNone();
        virtual void setAnimation(int flag);
        virtual void setDistance();
        virtual void setMemberColor(int index, unsigned short color);
        virtual unsigned short getDamageColor(int type);
        virtual void changePlayerPose(int index, int set);
        virtual void changeAllPartyPose(int set);
        virtual void setMoveToFirstFlag();
        virtual bool getMoveToFirstFlag();
        virtual bool isEqalNextPos(int index);
        virtual bool checkScriptSearch();
        virtual void resetAlpha();
        virtual void setPartyDrawAlpha(int index, char alpha);
        virtual char getPartyDrawAlpha(int index);
        virtual void setAlphaAll(char alpha);
        virtual void addPartyDrawAlpha(int index, char a);
        virtual void setStartEraseParty();
        int getSearchObject();                  // DQ VI: the object searched last, at 0x1D14
        void setSearchObject(int object);       // DQ VI: 0x1D14
        short getPartyCharaIndex(int index);    // DQ VI: partyDraw_.charaIndex_ is at 0x1530
        void scriptActionExec();                // DQ VI (iOS)
        void playerActionExec();                // DQ VI (iOS)
        void setNPCMilayou();                   // DQ VI (iOS)
        void riseupSetParty(int mark, int index);   // DQ VI (iOS)
        bool riseupEnd();                       // DQ VI (iOS)
        int isMenuSearch();                     // DQ VI (iOS)
        void initialize();
        void terminate();
        void execute();
        void update();
        void draw();
        void setup();
        void cleanup();
        void normalExec();
        bool normalMapLink();
        bool execMapLink();
        void inputPad(int padDir);
        void setMapLink(bool flag);
        int isRemote();
        bool isLinked();
        TOWN_PLAYER_ACTION_TYPE getActionType();
        void setActionType(int type);
        void inputClear();
        void lockMapLink(EXIT_LOCK_TYPE type);
        void resetMapLink(RESET_EXIT_LOCK_TYPE type);
        void setPartyToFirst(dss::Fix32Vector3& pos);
        void setFormation(int frmDir, int charaDir, dss::Fix32 speed);
        void setRemote(bool flag);
        bool isLock();
        void setLock(bool lock);
        void setCameraRotToNorth();
        void setCameraRot();
        void setSimpleMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame);
        void setShadowExec(int flag);
        void setEffectPosFlag(bool flag);
        void setEffectPos(dss::Fix32Vector3& pos);
        void setExitSE(bool flag);
        int getPadInput();
        int getDirInput();
        void setSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed);
        void setJumpMove(dss::Fix32Vector3& endPos, int frame);
        int isFinish();
        void setMapObjMove(int flag, int mapUid, dss::Fix32Vector3& pos);
        void setCameraRotType(int type);
        bool isIdoLinkPos();
        void setShadow();
        void setMenuAction(int type);
        void scriptExecute();
        void setScriptRot(int frame, short idx, int flag);
        void rizeupSet(int icon);
        int getInpasMapObj();
        bool getPlayerCopyInfo(int playerNo, dss::Fix32Vector3& pos, short& idx, int& charNo);
        void setIkadaSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed);
        void setIkadaFrameMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame);
        void setIkadaMove();
        void rizeupSetParty(int charaNo, int markNo);
        void setVanAndBasha();
        bool isSaveAndBattleOK();
        bool checkSearchMapObj(bool searchFlag);
        bool checkIdo();
        bool checkTalkToCharacter();
        void setMenuSearch(bool flag);              // DQ VI (iOS)
        int getSearchMapUid();
        void setSearchMapUid(int uid);
        void setScriptSearchRange(int uid1, int uid2);
        void setLockRot(int flag);
        void setScriptColl(int scriptColl);
        void removeScriptColl(int scriptColl);
        void setAnimationOne(int flag);
        void setPlayExitSE(bool flag);
        void setWriggleCharacter(int flag);
        void setSleep(int flag);
        void setScriptPlayer(int flag);
        bool isEndScriptRot();
        int isFormationEnd();
        bool isMapObjBackSide(int uid);
        void scriptTruckAction();
        TownPartyAction& getPartyAction();
    };
}
