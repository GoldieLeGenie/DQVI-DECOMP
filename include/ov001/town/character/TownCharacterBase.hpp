#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/dss/Camera.hpp"
#include "main/cmn/MoveBase.hpp"
#include "ov001/town/character/CharacterExecute.hpp"

struct Render;

struct TOWN_CHARACTER {
    int enable;                                 // 0x00
    int charaIndex;                             // 0x04
    int dir;                                    // 0x08
    int ctrlNo;                                 // 0x0C
    dss::Fix32Vector3 position;                 // 0x10
    dss::Flag flag;                             // 0x1C
};

namespace twn {
    extern const dss::Fix32 fixLen;

    enum SCRIPT_MOVE_TYPE {
        MOVE_TYPE_NONE = 0,
        MOVE_TYPE_AREA = 1,
        MOVE_TYPE_ROOT = 2,
        MOVE_TYPE_PURSUE = 3,
        MOVE_TYPE_TO_PARTY = 4,
        MOVE_TYPE_SIMPLE_MOVE = 5,
        MOVE_TYPE_JUMP = 6,
        MOVE_TYPE_PASSIVE = 7,
        MOVE_TYPE_RANDOM = 8,
        MOVE_TYPE_REVESE = 9,
        MOVE_TYPE_BIG_ROCK = 10,
        MOVE_TYPE_WAIT = 11,
        MOVE_TYPE_MAP_OBJ = 12,
    };

    struct SCRIPT_MOVE_DATA {
        dss::Fix32Vector3 vector[4];            // 0x00
        dss::Fix32 speed;                       // 0x30
        int frame;                              // 0x34
        int counter;                            // 0x38
    };

    struct TownCharacterDrawBase;

    // DQ VI (iOS twn::TownCharacterBase): no vtable, 0x108 bytes. The drawing is done by draw_ (TownCharacterDraw,
    // TownMonsterDraw or TownModelDraw of the TownCharacterStorage), the moves by execute_.
    struct TownCharacterBase {
        enum {
            SYNCHRONOUS_NONE = 0,
            SYNCHRONOUS_STOP = 1,
            SYNCHRONOUS_MOVE = 2,
        };

        int charaParamIndex_;                   // 0x000 CharaData record (LevelDataUtility::getCharaParamIndex)
        int charaIndex_;                        // 0x004
        TownCharacterDrawBase* draw_;           // 0x008
        TownCharacterData data_;                // 0x00C
        CharacterExecute execute_;              // 0x0FC

        static int areaCheck_;
        static int allEventLock_;
        static int monsterTalk_;
        static const dss::Fix32 unkFix_02155c00;   // 0.1 (unused)
        static const dss::Fix32 unkFix_02155c04;   // 0.2 (unused)

        TownCharacterBase();
        ~TownCharacterBase();
        void setup(TOWN_CHARACTER& chara, int no);
        void cleanup();
        void draw();
        void setDir(int dir);
        int getDir();
        dss::Fix32Vector3& getPosition();
        void setPosition(dss::Fix32Vector3& pos);
        void setRotation(dss::Vector3<short>& rot);
        void setShadow(int flag);
        void setAnimation(int flag);
        void setNearCharacter(int flag);
        void setDisplay(int flag);
        int isDisplay();
        void setSleepCharacter(int flag);
        void setWriggleCharacter(int flag);
        void setAlpha(unsigned char alpha);
        unsigned char getAlpha();
        void changePose(int pose);
        void requestReload();
        void setHueChange(unsigned char type, unsigned short frame);
        bool isHueChange();
        void allHueChange(unsigned char type);
        void setShadowOnly(int flag);
        void setScale(dss::Fix32 scale);
        void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
        void setMotion(int motion, int flag);
        bool isMotion();
        void setCurrentFrame(int frame);
        int getCurrentFrame();
        int getMaxFrame();
        void setBoxTestOff(bool flag);
        dss::Fix32Vector3 getNullPosition(int index, int no);
        void start2DDraw(int flag);
        void setPosing(int pose);
        void setSleepCloseup(int flag);
        void execSetup();
        bool isMove();
        void moveExecute();
        void moveUpdate();
        void settingToCharaColl(int type, dss::Fix32 len, int no);
        bool isHitPlayer();
        void execute();
        void setChangePaletteRate(dss::Fix32Vector3& rate, int frame);
        bool isEndPalletRate();
        void changeRGB();
        void changeAlpha();
        void setFadeType(int type, int frame);
        bool isEndFade();
        void resetTalk();
        void setVoice(int voice);
        bool checkVoice();
        int getVoice();
        bool isEndMoveToPoint();
        bool isJumpEnd();
        void setTremble();
        bool isTrembleEnd();
        void setSynchronous(int flag, int no);
        void setSyncroPos();
        void setCollFlag(int flag);
        bool getCollFlag();
        bool isCharaColl();
        void setPersonalEventLock(bool flag);
        void setMonsterSpeak(int flag);
        bool getSpeak();
        void setSpeak(bool flag);
        bool getTalked();
        void setTalked(bool flag);
        void setCounterTalk(bool flag);
        bool getCounterTalk();
        void setLockRot(int flag);
        void setSwingRoundIdx();
        void setSwingRound(int flag);
        void setMotionLock(int flag);
        void setRemeberPosFlag(bool flag);
        bool isRemeberPosFlag();
        void setStageColl(char flag);
        void setMoveToParty();
        void setScriptData(TOWN_SCRIPT_DATA& data);
        void setSimpleMove();
        void setMoveArea(dss::Fix32Vector3 start, dss::Fix32Vector3 end, dss::Fix32 speed);
        void setJumpMove(dss::Fix32Vector3 target, int frame);
        void setObjectMove(int uid, dss::Fix32Vector3& offset, int type);
        void setMovePassive();
        void setEnableLockWait(int frame);
        bool isMoveWaitEnd();
        void setEndlessRot(short idx);
        void cancelEndlessRot();
        void setUpAndDown(dss::Fix32Vector3& offset, int frame);
        void cancelUpAndDown();
        void setStopUpAndDown(int flag);
        void setEndUpAndDownThisCycle();
        void setSimpleRot(short idx, int frame, int mode);
        bool isRotEnd();
        void setRotFrame(int frame, short idx, int flag, int typeA);
        bool isRotFrameEnd();
        void execWait();
        void setRiseup(TOWN_SCRIPT_DATA data);
        bool isRiseupEnd();
        void execTremble();

        short getMoveCounter();                 // inline in TownCharacterManager.cpp
        void setMoveCounter(short counter);     // inline in TownCharacterManager.cpp
        int getCtrlNo();                        // inline in TownCharacterManager.cpp
        void setCtrlNo(int no);                 // inline in TownCharacterManager.cpp
        void setCharaType(char type);           // inline in TownCharacterManager.cpp

        // DQ V names kept for the callers
        int getCharaIndex();
        static void setAllEventLock(bool flag);
        static void setAreaCheck(bool flag);
        static bool getMonsterSpeakAll();
    };
}
