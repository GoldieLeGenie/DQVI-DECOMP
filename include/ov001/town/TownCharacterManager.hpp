#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "ov001/town/character/TownCharacterStorage.hpp"

struct TownCharacterManager {
    static const int TOWN_CHARACTER_MAX = 32;

    int townCharacterCount_;                    // 0x0000
    twn::TownCharacterBase character_[32];      // 0x0004
    twn::TownCharacterStorage characterStorage_;    // 0x2104
    int screenPosChara_[8];                     // 0xAA2C character of each projected point
    int screenPosCount_;                        // 0xAA4C
    dss::Vector2<int> screenPosMain_[8];        // 0xAA50 screen position (main screen)
    dss::Vector2<int> screenPosSub_[8];         // 0xAA90 screen position (sub screen)
    int screenPosReady_[8];                     // 0xAAD0

    static const dss::Fix32 defaultSpeed;

    // DQ VI (iOS twn::TownCharacterManager), in the DS order
    TownCharacterManager();
    static TownCharacterManager* getSingleton();
    ~TownCharacterManager();
    void initialize();
    void terminate();
    void execute();
    void charaToPlayerColl(int index);
    void charaToCharaColl(int index);
    bool checkAllCharaColl(int index, dss::Fix32* llen, int* no);
    int setup(TOWN_CHARACTER& chara);
    bool isAddCollChara(int charaParam);
    void draw();
    void requestCharacterReload();
    void setPosing(int index, int pose);
    void setBoxTestOnOffAll(bool flag);
    void cleanup(int index);
    void setPlayerDirection(int index);
    dss::Fix32Vector3& getPosition(int index);
    void setRotate(int index, int dir);
    void setRotate(int index, dss::Vector3<short>& rot);
    void setTalkedArea(int index, bool flag);
    void setTalked(int index, bool flag);
    bool isTalked(int index);
    void setShadow(int index, int flag);
    void setAnimation(int index, int flag);
    void setWriggleCharacter(int index, int flag);
    void setNearCharacter(int index, int flag);
    void setDisplay(int index, int flag);
    void setAlpha(int index, unsigned char alpha);
    void setPosition(int index, dss::Fix32Vector3& pos);
    void setSleepCharacter(int index, int flag);
    void setCollFlag(int index, int flag);
    int getDirection(int index);
    void resetCharaTalk();
    void characterColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 r);
    bool checkFarTalk(dss::Fix32Vector3& pos, dss::Fix32Vector3& vecN, dss::Fix32 ctrLen, int polyNo, bool farTalk);
    bool checkTalkingNearCharacter(dss::Fix32Vector3& pos, short dirIdx, int searchObject);
    void eventLockAllChraraAnim();
    int getCharaIndex(int index);
    void restoreCharacterAnim();
    void setAllEventLock(bool flag);
    void setCopyPlayerChara(int index, dss::Fix32Vector3& pos, short idx, int charNo);
    bool checkIkadaTalk(dss::Fix32Vector3& target, dss::Fix32Vector3& playerDir);
    void checkObjectInTalk(int objectId);
    void setSaveScript(int index, char script);
    void resetSaveScript(int index);
    void loadSaveScriptPos(int index, char script);
    void setupAfterScriptStartup();
    bool checkCalculateScreenPos(int index);

    // inline helpers of the callers (defined in their TUs)
    bool isCharacterEnable(int index);
    twn::TownCharacterBase& getCharacterData(int index);    // DQ VI: 0x108-byte entries from 0x04
    void changePose(int index, int pose);
    bool checkVoice(int index);
    int getVoice(int index);
    void setObjectMove(int ctrl, int uid, dss::Fix32Vector3& offset, int dir);
    void setScriptData(int index, twn::TOWN_SCRIPT_DATA& script);
    int isScriptEnd(int index);
    void execWait(int index);
    void execRiseup(int index);
    void execTremble(int index);
    void setFadeType(int index, int type, int frame);
    bool isEndFade(int index);
    void setScale(int index, dss::Fix32 scale);
    void setChangePaletteRate(int index, unsigned char r, unsigned char g, unsigned char b, int rgbFrame);
    bool isEndChangePalletRate(int index);
    void setMotion(int index, int motion, int flag);       // DQ VI: int flag
    bool isMotion(int index);
    void setHueChange(int index, int type, int frame);
    bool isHueChange(int index);
    void setShadowOnly(int index, int flag);
    void setEventLock(int index, bool flag);
    void setSimpleMove(int index);
    void setSimpleRot(int index, short idx, int frame, int mode);
    void setLockRot(int index, int lockRot);
    void setMoveToParty(int index);
    void setMoveRandom(int index);
    void setMovePassive(int index);
    void setMoveReverse(int index);
    bool isRotEnd(int index);
    void setRotFrame(int index, int frame, short idx, int flag, int typeA);
    bool isRotFrameEnd(int index);
    void setStageColl(int index, char flag);
    bool getCounterTalk(int index);
    void setMapUid(int index, int uid);
    void setVoice(int ctrl, int voice);
    void setSwingRound(int index, int flag);
    void setJumpMove(int index, dss::Fix32Vector3& target, int frame);
    void setSynchronous(int index, int flag, int no);
    void setMotionLock(int index, int flag);
    void setAreaCheck(bool flag);
    void setRiseup(int index, twn::TOWN_SCRIPT_DATA data);
    dss::Fix32Vector3 getNullPosition(int index, int nullIndex, int no);
    void setStopUpAndDown(int index, int flag);
    void start2DDraw(int index, int flag);
    void setCurrentFrame(int index, int frame);
    void setEnableLockWait(int index, int frame);
    void setUpAndDown(int index, dss::Fix32Vector3& offset, int frame);
    void setMoveArea(int index, dss::Fix32Vector3 start, dss::Fix32Vector3 end, dss::Fix32 speed);
};
