#pragma ipa file
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownMoveReserve.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/stage/TownExtraCollManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "main/cmn/SaveScriptManager.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/window/MapPoint.hpp"
#include <nitro/fx/fx_atan.h>

#pragma thumb on

inline short twn::TownCharacterBase::getMoveCounter()
{
    return data_.move_.getCounter();
}

inline void twn::TownCharacterBase::setMoveCounter(short counter)
{
    data_.move_.setCounter(counter);
}

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::CharaData::getType()
{
    return (voiceFlag & 0x18) >> 3;
}

inline bool twn::TownStageManager::checkObectIn(int objectId, dss::Fix32Vector3& pos)
{
    return stage_.getObjectIn(objectId, pos);
}

const dss::Fix32 TownCharacterManager::defaultSpeed((fx32)0x66);

TownCharacterManager::TownCharacterManager()
{
}

TownCharacterManager* TownCharacterManager::getSingleton()
{
    static TownCharacterManager m_singleton;
    return &m_singleton;
}

TownCharacterManager::~TownCharacterManager()
{
}

void TownCharacterManager::initialize()
{
    characterStorage_.initialize();
    twn::TownCharacterBase::areaCheck_ = 0;
    for (int i = 0; i < 8; i++) {
        screenPosChara_[i] = -1;
        screenPosMain_[i].vx = -1;
        screenPosMain_[i].vy = -1;
        screenPosSub_[i].vx = -1;
        screenPosSub_[i].vy = -1;
        screenPosReady_[i] = 0;
    }
    screenPosCount_ = 0;
}

void TownCharacterManager::terminate()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            if (character_[i].isRemeberPosFlag() == true) {
                dss::Fix32Vector3 pos = character_[i].getPosition();
                short dir = character_[i].getDir();
                cmn::SaveScriptManager::getSingleton()->save(character_[i].data_.saveScript_, pos, dir, character_[i].getMoveCounter());
            }
            cleanup(i);
        }
    }
    if (screenPosCount_ != 0) {
        gMapPointsShown = 0;
        gMapPointsKeepOutside = 0;
    }
    characterStorage_.terminate();
}

void TownCharacterManager::execute()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].execSetup();
            if (character_[i].isMove() == true) {
                character_[i].moveExecute();
                charaToPlayerColl(i);
                charaToCharaColl(i);
                character_[i].moveUpdate();
            } else if (character_[i].data_.moveReserveNo_ != -1) {
                character_[twn::g_TownMoveReserve.entry_[character_[i].data_.moveReserveNo_].owner].setSyncroPos();
            }
            character_[i].execute();
        }
    }
    twn::TownCharacterBase::areaCheck_ = 0;
    resetCharaTalk();
}

void TownCharacterManager::charaToPlayerColl(int index)
{
    if (character_[index].getCollFlag() && character_[index].isHitPlayer() == true) {
        int no = character_[index].data_.moveReserveNo_;
        if (no != -1) {
            character_[twn::g_TownMoveReserve.entry_[no].owner].setSyncroPos();
        }
    }
}

void TownCharacterManager::charaToCharaColl(int index)
{
    if (character_[index].isCharaColl()) {
        dss::Fix32 len;
        int no = 0;
        for (int i = 0; i < 2; i++) {
            if (!character_[index].data_.moveFlag_.check(0x40) == false) {
                break;
            }
            if (checkAllCharaColl(index, &len, &no) == false) {
                break;
            }
            character_[index].settingToCharaColl(i, len, no);
        }
    }
}

bool TownCharacterManager::checkAllCharaColl(int index, dss::Fix32* llen, int* no)
{
    dss::Fix32 RR = dss::Fix32(twn::g_TownPlayerActionInfo.walkCollR_) * dss::Fix32(twn::g_TownPlayerActionInfo.walkCollR_) * 4;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].isCharaColl() && character_[i].isDisplay()
            && character_[i].data_.ctrlNo_ != character_[index].data_.ctrlNo_) {
            twn::TownCharacterBase& chara = character_[index];
            dss::Fix32Vector3 vec = character_[i].getPosition() - chara.getPosition();
            if (!(vec.vy > dss::Fix32(1L))) {
                vec.vy = 0L;
                if (vec.lengthsq() <= RR) {
                    dss::Fix32Vector3 move = chara.data_.newPos_ - chara.data_.position_;
                    if (!(vec * move < dss::Fix32(0L))) {
                        vec.normalize();
                        move.normalize();
                        if (!(vec * move < dss::Fix32(0x800))) {
                            if (llen) {
                                *llen = vec.lengthsq();
                            }
                            if (no) {
                                *no = i;
                            }
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int TownCharacterManager::setup(TOWN_CHARACTER& chara)
{
    int result = -1;
    int charaparam = dq6::level::g_LevelDataUtility.getCharaParamIndex(chara.charaIndex);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ == 0) {
            twn::TownCharacterDrawBase* draw = characterStorage_.getContainer(dq6::level::CharaData::getRecord(charaparam)->getType());
            character_[i].draw_ = draw;
            character_[i].charaParamIndex_ = charaparam;
            character_[i].draw_->camera_ = &TownCamera::getSingleton()->camera_.m_camera0;
            character_[i].setup(chara, charaparam);
            if (dq6::level::CharaData::getRecord(charaparam)->getType() == 1) {
                character_[i].data_.charaType_ = 0;
            } else {
                character_[i].data_.charaType_ = (dq6::level::CharaData::getRecord(charaparam)->voiceFlag & 0x18) >> 3;
            }
            character_[i].data_.ctrlNo_ = i;
            character_[i].setMonsterSpeak(0);
            if (g_StageTemporary.sepiaFlag_ && dq6::level::CharaData::getRecord(charaparam)->getType() == 1) {
                character_[i].setHueChange(1, 1);
            }
            result = i;
            break;
        }
    }
    townCharacterCount_++;
    if (isAddCollChara(charaparam) == true) {
        int type = character_[result].data_.charaType_;
        character_[result].data_.flag_.set(0x8000000);
        twn::TownExtraCollManager::getSingleton().addCharacterColl(result, type);
    }
    return result;
}

bool TownCharacterManager::isAddCollChara(int charaParam)
{
    if ((unsigned char)dq6::level::CharaData::getRecord(charaParam)->byte_1 == 0) {
        return false;
    }
    if (dq6::level::CharaData::getRecord(charaParam)->dummy0 != 0) {
        return true;
    }
    return false;
}

void TownCharacterManager::draw()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].draw();
        }
    }
}

void TownCharacterManager::requestCharacterReload()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].requestReload();
        }
    }
}

void TownCharacterManager::setPosing(int index, int pose)
{
    character_[index].setPosing(pose);
}

void TownCharacterManager::setBoxTestOnOffAll(bool flag)
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].setBoxTestOff(flag);
        }
    }
}

void TownCharacterManager::cleanup(int index)
{
    townCharacterCount_--;
    if (character_[index].data_.charaType_ == 0) {
        characterStorage_.restoreContainer(1);
    } else {
        characterStorage_.restoreContainer(character_[index].data_.charaType_);
    }
    character_[index].cleanup();
    character_[index].data_.enable_ = 0;
}

void TownCharacterManager::setPlayerDirection(int index)
{
    dss::Fix32Vector3 pos(twn::TownPlayerManager::getSingleton().getPosition());
    dss::Fix32Vector3 target(getPosition(index));
    dss::Fix32Vector3 dir = pos - target;
    dir.normalize();
    character_[index].setSwingRoundIdx();
    setRotate(index, FX_Atan2Idx(dir.vx.value, dir.vz.value));
}

dss::Fix32Vector3& TownCharacterManager::getPosition(int index)
{
    return character_[index].getPosition();
}

void TownCharacterManager::setRotate(int index, int dir)
{
    character_[index].setDir(dir);
}

void TownCharacterManager::setRotate(int index, dss::Vector3<short>& rot)
{
    character_[index].setRotation(rot);
}

void TownCharacterManager::setTalkedArea(int index, bool flag)
{
    character_[index].setSpeak(flag);
}

void TownCharacterManager::setTalked(int index, bool flag)
{
    character_[index].setTalked(flag);
}

bool TownCharacterManager::isTalked(int index)
{
    return character_[index].getTalked();
}

void TownCharacterManager::setShadow(int index, int flag)
{
    character_[index].setShadow(flag);
}

void TownCharacterManager::setAnimation(int index, int flag)
{
    character_[index].setAnimation(flag);
}

void TownCharacterManager::setWriggleCharacter(int index, int flag)
{
    character_[index].setWriggleCharacter(flag);
}

void TownCharacterManager::setNearCharacter(int index, int flag)
{
    character_[index].setNearCharacter(flag);
}

void TownCharacterManager::setDisplay(int index, int flag)
{
    character_[index].setDisplay(flag);
    character_[index].setCollFlag(flag);
    if (isAddCollChara(character_[index].charaParamIndex_)) {
        if (flag == 1) {
            twn::TownExtraCollManager::getSingleton().addCharacterColl(index, character_[index].data_.charaType_);
        } else {
            twn::TownExtraCollManager::getSingleton().resetCharaColl(index, 2);
        }
    } else if (character_[index].data_.charaType_ == 1) {
        if (flag == 1) {
            twn::TownExtraCollManager::getSingleton().addCharacterColl(index, 1);
        } else {
            twn::TownExtraCollManager::getSingleton().resetCharaColl(index, 0);
        }
    }
}

void TownCharacterManager::setAlpha(int index, unsigned char alpha)
{
    character_[index].setAlpha(alpha);
}

void TownCharacterManager::setPosition(int index, dss::Fix32Vector3& pos)
{
    character_[index].setPosition(pos);
}

void TownCharacterManager::setSleepCharacter(int index, int flag)
{
    if (flag == 1) {
        if (character_[index].data_.charaType_ != 1 && character_[index].getCollFlag() == 1 && character_[index].isDisplay() == 1) {
            twn::TownExtraCollManager::getSingleton().addSleepChara(index);
        }
    } else {
        if (character_[index].data_.charaType_ == 1 && character_[index].getCollFlag() == 1) {
            twn::TownExtraCollManager::getSingleton().resetCharaColl(index, 0);
        }
    }
    character_[index].setMonsterSpeak(flag);
    character_[index].setSleepCharacter(flag);
}

void TownCharacterManager::setCollFlag(int index, int flag)
{
    int param = character_[index].charaParamIndex_;
    if (flag == 1) {
        if (character_[index].data_.charaType_ == 1 && character_[index].getCollFlag() == 0) {
            twn::TownExtraCollManager::getSingleton().addSleepChara(index);
        } else if (isAddCollChara(param)) {
            twn::TownExtraCollManager::getSingleton().addCharacterColl(index, character_[index].data_.charaIndex_);
        }
    } else {
        if (character_[index].data_.charaType_ == 1 && character_[index].getCollFlag() == 1) {
            twn::TownExtraCollManager::getSingleton().resetCharaColl(index, 0);
        } else if (isAddCollChara(param)) {
            twn::TownExtraCollManager::getSingleton().resetCharaColl(index, 2);
        }
    }
    character_[index].setCollFlag(flag);
}

int TownCharacterManager::getDirection(int index)
{
    return character_[index].getDir();
}

void TownCharacterManager::resetCharaTalk()
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].resetTalk();
        }
    }
}

void TownCharacterManager::characterColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 r)
{
    dss::Fix32Vector3 vec;
    twn::TownCharacterBase::areaCheck_ = 1;
    int range = r.value + dss::Fix32(twn::g_TownPlayerActionInfo.normalNpcR_).value + 0x190;
    int cos;
    if (range < 0x1000) {
        range = 0x1000;
        cos = 0x92D;
    } else {
        cos = 0xE80;
    }
    dss::Fix32 rangeSq;
    rangeSq.value = range;
    rangeSq = rangeSq * rangeSq;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].isDisplay()) {
            dss::Fix32Vector3& target = character_[i].getPosition();
            vec = target - nowPos;
            if (dss::abs<long>(vec.vx.value) <= range && dss::abs<long>(vec.vz.value) <= range && dss::abs<long>(vec.vy.value) <= 0x1000) {
                vec.vy = 0L;
                if (vec.lengthsq() <= rangeSq) {
                    character_[i].setSpeak(1);
                    if (character_[i].getCollFlag() && character_[i].data_.charaType_ != 1) {
                        twn::TownActionCalculate::crossCheck(nowPos, nextPos, target, r, twn::g_TownPlayerActionInfo.normalNpcR_, cos);
                    }
                }
            }
        }
    }
}

bool TownCharacterManager::checkFarTalk(dss::Fix32Vector3& pos, dss::Fix32Vector3& vecN, dss::Fix32 ctrLen, int polyNo, bool farTalk)
{
    dss::Fix32 len(0x800);
    dss::Fix32Vector3 vec;
    bool ret = false;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].isDisplay()) {
            dss::Fix32Vector3& target = character_[i].getPosition();
            vec = target - pos;
            if (polyNo != -1) {
                if (twn::TownStageManager::getSingleton()->isPolyFacePosition(polyNo, target, len) == 1) {
                    dss::Fix32Vector3 normal;
                    twn::TownStageManager::getSingleton()->getPolyDirection(normal, polyNo);
                    vec.normalize();
                    if ((vec * normal).value > 0xDDB) {
                        character_[i].setSpeak(1);
                        character_[i].setCounterTalk(1);
                        ret = true;
                    }
                }
            }
            if (farTalk == 1) {
                if (vec.lengthsq() <= ctrLen * ctrLen) {
                    vec.normalize();
                    if ((vec * vecN).value > 0xDDB) {
                        character_[i].setSpeak(1);
                        character_[i].setCounterTalk(1);
                        ret = true;
                    }
                }
            }
        }
    }
    return ret;
}

bool TownCharacterManager::checkTalkingNearCharacter(dss::Fix32Vector3& pos, short dirIdx, int searchObject)
{
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 tempPos;
    twn::TownActionCalculate::getDirByIdx(dirIdx, playerDir);
    int charNo = -1;
    dss::Fix32 dot(0xB50);
    dss::Fix32 tempLen2(0x7FFFFFFF);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].getSpeak()) {
            dss::Fix32Vector3& target = character_[i].getPosition();
            vec = target - pos;
            vec.vy = 0L;
            if (vec.lengthsq() < tempLen2) {
                dss::Fix32Vector3 tvec(vec);
                tvec.normalize();
                if (dot < tvec * playerDir) {
                    if (charNo == -1 || character_[i].getCollFlag()) {
                        charNo = i;
                        tempLen2 = vec.lengthsq();
                        tempPos = target;
                    }
                }
            }
        }
    }
    if (charNo != -1) {
        if (!(dq6::level::CharaData::getRecord(character_[charNo].charaParamIndex_)->voiceFlag & 1)) {
            return false;
        }
        dss::Fix32 retLen;
        if (character_[charNo].getCounterTalk() == 1 || character_[charNo].data_.charaType_ == 1) {
            if (twn::TownStageManager::getSingleton()->checkCrossNum(pos, tempPos, 1) == 0) {
                character_[charNo].setCounterTalk(0);
            }
            character_[charNo].setTalked(1);
            return true;
        } else if (twn::TownStageManager::getSingleton()->checkCrossNumCheckUnder(pos, tempPos, 1) == 0) {
            character_[charNo].setTalked(1);
            return true;
        }
    }
    return false;
}

void TownCharacterManager::eventLockAllChraraAnim()
{
    BillboardCharacter::setAllCharaAnim(false);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].setAnimation(2);
        }
    }
}

int TownCharacterManager::getCharaIndex(int index)
{
    if (character_[index].data_.enable_ != 0) {
        return character_[index].data_.charaIndex_;
    }
    return -1;
}

void TownCharacterManager::restoreCharacterAnim()
{
    BillboardCharacter::setAllCharaAnim(true);
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].setAnimation(1);
        }
    }
}

void TownCharacterManager::setAllEventLock(bool flag)
{
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0) {
            character_[i].setPersonalEventLock(flag);
        }
    }
}

void TownCharacterManager::setCopyPlayerChara(int index, dss::Fix32Vector3& pos, short idx, int charNo)
{
    if (character_[index].data_.enable_ != 0) {
        character_[index].setPosition(pos);
        character_[index].setDir(idx);
        character_[index].setPosing(charNo);
        character_[index].setDisplay(1);
    }
}

bool TownCharacterManager::checkIkadaTalk(dss::Fix32Vector3& target, dss::Fix32Vector3& playerDir)
{
    int charNo = -1;
    dss::Fix32Vector3 vec;
    dss::Fix32 farTargetsq = dss::Fix32(twn::g_TownPlayerActionInfo.walkCollR_) * dss::Fix32(twn::g_TownPlayerActionInfo.walkCollR_) * 3;
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].isDisplay()) {
            vec = target - character_[i].getPosition();
            vec.vy = 0L;
            dss::Fix32Vector3 tvec(vec);
            tvec.normalize();
            if (vec.lengthsq() < farTargetsq) {
                farTargetsq = vec.lengthsq();
                charNo = i;
            }
        }
    }
    if (charNo != -1) {
        character_[charNo].setSpeak(1);
        character_[charNo].setCounterTalk(1);
        character_[charNo].setTalked(1);
        return true;
    }
    return false;
}

void TownCharacterManager::checkObjectInTalk(int objectId)
{
    dss::Fix32 one(0x2400);
    dss::Fix32Vector3 playerPos(twn::TownPlayerManager::getSingleton().getPosition());
    for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
        if (character_[i].data_.enable_ != 0 && character_[i].isDisplay()) {
            if (twn::TownStageManager::getSingleton()->checkObectIn(objectId, character_[i].getPosition()) == 1) {
                if ((character_[i].getPosition() - playerPos).lengthsq() < one) {
                    character_[i].setSpeak(1);
                    character_[i].setCounterTalk(1);
                }
            }
        }
    }
}

void TownCharacterManager::setSaveScript(int index, char script)
{
    character_[index].data_.saveScript_ = script;
    character_[index].setRemeberPosFlag(true);
    cmn::SaveScriptManager::getSingleton()->setupChara(script);
}

void TownCharacterManager::resetSaveScript(int index)
{
    cmn::SaveScriptManager::getSingleton()->resetChara(character_[index].data_.saveScript_);
    character_[index].data_.saveScript_ = 0;
    character_[index].setRemeberPosFlag(false);
}

void TownCharacterManager::loadSaveScriptPos(int index, char script)
{
    if (script != 0 && cmn::SaveScriptManager::getSingleton()->isReturnCommand(script) == true) {
        dss::Fix32Vector3 pos;
        short dir;
        short anim;
        cmn::SaveScriptManager::getSingleton()->load(script, pos, dir, anim);
        setPosition(index, pos);
        setRotate(index, dir);
        character_[index].setMoveCounter(anim);
    }
}

void TownCharacterManager::setupAfterScriptStartup()
{
    if (g_StageTemporary.dreamCameraFlag_ == 1) {
        for (int i = 0; i < TOWN_CHARACTER_MAX; i++) {
            if (character_[i].data_.enable_ != 0) {
                character_[i].setBoxTestOff(true);
            }
        }
    }
}

bool TownCharacterManager::checkCalculateScreenPos(int index)
{
    gMapPointsShown = 1;
    gMapPointsKeepOutside = 1;
    int first = 0;
    int slot = -1;
    for (int i = 0; i < screenPosCount_; i++) {
        if (index == screenPosChara_[i]) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        screenPosChara_[screenPosCount_] = index;
        slot = screenPosCount_;
        screenPosCount_++;
        first = 1;
    }
    setProjectedPointPos(slot + 3, character_[index].getPosition());
    if (first == 1) {
        return false;
    }
    if (screenPosReady_[slot] == 0) {
        screenPosReady_[slot] = 1;
        return false;
    }
    if (getDisplayFrame() & 1) {
        screenPosMain_[slot] = *getProjectedPointScreenPos(slot + 3);
    } else {
        screenPosSub_[slot] = *getProjectedPointScreenPos(slot + 3);
    }
    if (screenPosMain_[slot].vx > -10 && screenPosMain_[slot].vx < 0x109 && screenPosMain_[slot].vy > 0 && screenPosMain_[slot].vy < 0xD7) {
        return true;
    }
    if (screenPosSub_[slot].vx > -10 && screenPosSub_[slot].vx < 0x109 && screenPosSub_[slot].vy > 0 && screenPosSub_[slot].vy < 0xD7) {
        return true;
    }
    return false;
}
