#pragma thumb on
#pragma ipa file
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownExtraMapObjManager.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/player/gimmick/TownGimmickManager.hpp"
#include "ov001/leveldata/FurnitureData.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/fld/Coll.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/leveldata/CharacterWidth.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StageTemporary.hpp"

inline bool twn::TownPlayerManager::isEqalNextPos(int index)
{
    return party_.isEqualNextPos(index);
}

inline short cmn::PartyMoveAction::getMemberDir(int index)
{
    return partyData_[index].direction;
}

inline const dss::Fix32Vector3& cmn::PartyMoveAction::getMemberPos(int index)
{
    return partyData_[index].position;
}

inline cmn::PartyMoveAction::PartyMoveAction()
{
}

inline void twn::TownStageManager::setBoxtestFlag(int flag)
{
    stage_.m_fld.m_box_test = flag;
}

inline int twn::TownStageManager::getMapObjUid(int obj_id)
{
    return stage_.m_fld.GetMapObjUid(obj_id);
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

inline int twn::TownStageManager::characoterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 rad, dss::Fix32Vector3* retVec, int flag)
{
    return coll_.characterColl(oldPos, newPos, rad, retVec, flag);
}

inline void twn::TownStageManager::setMapUidPosFX32(int uid, dss::Fix32Vector3& pos)
{
    stage_.m_fld.SetMapUidPosFX32(uid, (VecFx32*)&pos);
}

inline int fld::FLDObject::CollGetPolyNoBySurface(int surface_id, int start)


{
    return coll_GetPolyNoBySurface(m_coll, surface_id, start);
}

inline int twn::TownStageManager::collGetPolyIDbySurfaceID(int surfaceID)
{
    return stage_.m_fld.CollGetPolyNoBySurface(surfaceID, 0);
}

inline void twn::TownPartyDraw::setMemberColor(int index, unsigned short color)
{
    partyCharacter_[index].setColor(color);
}

inline dq6::level::FurnitureData* dq6::level::FurnitureData::getRecord(int index)
{
    return (FurnitureData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharacterWidth* dq6::level::CharacterWidth::getRecord(int index)
{
    return (CharacterWidth*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::CharacterWidth::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::CharacterWidth::getIndex()
{
    return index;
}


twn::TownPlayerManager::TownPlayerManager()
{
}

twn::TownPlayerManager& twn::TownPlayerManager::getSingleton()
{
    static TownPlayerManager m_singleton;
    return m_singleton;
}

twn::TownPlayerManager::~TownPlayerManager()
{
}

void twn::TownPlayerManager::initialize()
{
    locked_ = 0;
    unused_1d18 = 0;
    riseupIndex_ = 0;
    searchRangeCount_ = 0;
    walkCounter_ = 0;
    mapObjPosToPc_ = 0;
    execFlag_ = 0;
    charaColl_ = 1;
    scriptPlayer_ = 0;
    allShadowReset_ = 1;
    unused_1d0c = 0;
    menuSearch_ = 0;
    cameraLot_ = ROT_NONE;
    prev_cameraLot_ = ROT_NONE;
    scriptColl_ = 0;
    scriptType_ = 0;
    for (int i = 0; i < SCRIPT_SEARCH_OBJECT_NUM; i++) {
        scriptSearchUid_[i] = 0;
    }
    TownActionBase::setPartyDraw(partyDraw_);
    TownActionBase::setPartyAction(party_);
    party_.partyDraw_ = &partyDraw_;
    setNPCMilayou();
    partyDraw_.setup();
    defaultClip_ = 2;
    TownStageManager::getSingleton()->setBoxtestFlag(defaultClip_);
    setAnimation(1);
    BillboardCharacter::setAllCharaAnim(1);
}

void twn::TownPlayerManager::terminate()
{
    if (g_Global.isNextPart(6) == false) {
        if (g_StageTemporary.playExitSE_ != 0) {
            SoundManager::playSe(0x131, 0);
        }
        g_StageTemporary.clearOneFloorGimmick();
    }
    if (g_Global.isNextPart(6)) {
        TownGimmickManager::getSingleton().saveBattleBefore();
    }
    if (g_Global.isNextPart(7)) {
        g_StageTemporary.setFallFlag(false);
        cmn::g_cmnPartyInfo.isClimbing_ = 0;
    }
    partyDraw_.cleanup();
}

void twn::TownPlayerManager::execute()
{
    execFlag_ = 1;
    searchObject_ = 0;
    cmn::g_cmnPartyInfo.startPos_ = cmn::g_cmnPartyInfo.position_;
    cmn::ActionBase::dirInput_ = player_.padInput_;
    cmn::ActionBase::remote_ = player_.dirInput_;
    if (prev_cameraLot_ != ROT_NONE || cameraLot_ != ROT_NONE) {
        if (player_.isRemote() == 0 || g_TownPlayerActionInfo.spa_ == 1) {
            setCameraRot();
        }
    }
    if (cmn::PlayerManager::isLock() == false || scriptPlayer_ == 1) {
        playerActionExec();
    } else {
        scriptActionExec();
    }
    if (partyDraw_.effectPosFlag_ == 0) {
        party_.setPosition(cmn::g_cmnPartyInfo.position_, cmn::g_cmnPartyInfo.dirIdx_);
    } else {
        party_.setPosition(partyDraw_.effectPos_, cmn::g_cmnPartyInfo.dirIdx_);
    }
    partyDraw_.executeAll();
    if (mapObjPosToPc_ != 0) {
        TownStageManager::getSingleton()->setMapUidPosFX32(mapObjPosToPc_, getPosition());
    }
}

void twn::TownPlayerManager::update()
{
    if (execFlag_ == 1) {
        if (locked_ == 0 || scriptPlayer_ == 1) {
            player_.update();
        }
    }
}

void twn::TownPlayerManager::draw()
{
    setShadow();
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        partyDraw_.setPosition(i, party_.getMemberPos(i));
        partyDraw_.setRotate(i, party_.getMemberDir(i));
    }
    partyDraw_.draw();
}

void twn::TownPlayerManager::setup()
{
    partyDraw_.setExcute(true);
    g_StageTemporary.exitSEEnable_ = 1;
    int exitIndex = util::StageLink::getTownExitIndex();
    if (exitIndex != -1 && cmn::g_cmnPartyInfo.prevLocation_ == 0 && g_StageTemporary.battleReturnFlag_ == 0) {
        dss::Fix32Vector3 pos;
        TownStageManager::getSingleton()->setExitPosition(&pos, exitIndex);
        dss::abs<int>(exitIndex);
        setPosition(pos);
        dss::Fix32Vector3 dirVec = TownStageManager::getSingleton()->getSurfaceDir(exitIndex);
        if (dirVec.vy.value <= 0x320) {
            short idx = 0;
            TownActionCalculate::getIdxByVec(idx, dirVec);
            cmn::g_cmnPartyInfo.dirIdx_ = idx;
        }
        g_StageTemporary.clearOneFloorGimmick();
    }
    player_.setup();
    party_.setup();
    setDistance();
    cmn::g_BasicMapLink.moveLink_ = 1;
    cmn::g_cmnPartyInfo.prevLocation_ = 0;
    TownStageManager::getSingleton()->coll_.searchClear();
    g_StageTemporary.idoLinkEnterFlag_ = 0;
    g_StageTemporary.flagMapChange_ = 0;
    int polyNo = TownStageManager::getSingleton()->collGetPolyIDbySurfaceID(0x50065);
    if (polyNo != -1) {
        TownStageManager::getSingleton()->eraseCollPoly(polyNo);
    }
    if (player_.actionType_ != ACTION_TYPE_FALL) {
        TownCamera::getSingleton()->camera_.m_camera0.setTarget(cmn::g_cmnPartyInfo.position_);
        dss::Fix32Vector3 povPos(TownCamera::getSingleton()->camera_.m_camera0.getPosition());
        dss::Fix32Vector3 target(TownCamera::getSingleton()->camera_.m_camera0.getTarget());
        dss::Vector3<short>& now = TownCamera::getSingleton()->camera_.m_camera0.getAngle();
        dss::Vector3<short> angle(now.vx, now.vy, now.vz);
        TownCamera::getSingleton()->calcPositionFromAngle(angle, povPos, target);
        TownCamera::getSingleton()->camera_.m_camera0.setPosition(povPos);
    }
}

void twn::TownPlayerManager::cleanup()
{
    player_.cleanup();
    party_.cleanup();
}

void twn::TownPlayerManager::scriptActionExec()
{
    dss::Fix32Vector3 pos(getPosition());
    dss::Vector3<short> angle;
    angle.set(0, getDirection(), 0);
    switch (scriptType_) {
    case 7: {
        dss::Fix32Vector3 tpos = TownStageManager::getSingleton()->getMapUidPos(objMoveUid_);
        tpos += objMovePos_;
        dss::Fix32Vector3 vec = tpos - pos;
        setPosition(tpos);
        TownActionCalculate::getIdxByVec(angle.vy, vec);
        setDirection(angle.vy);
        return;
    }
    case 5:
        if (getMoveToFirstFlag() == false) {
            setLock(false);
            scriptType_ = 6;
        }
        return;
    case 6:
        return;
    default:
        if (scriptType_ != 0) {
            scriptExecute();
        }
        break;
    }
    if (scriptRotFlag_ == 1) {
        scriptMove_.execRot(angle);
        setDirection(angle.vy);
        if (scriptMove_.rotUpdate() == true) {
            scriptRotFlag_ = 0;
        }
    }
    if (player_.actionType_ == ACTION_TYPE_FALL) {
        TownCamera::getSingleton()->setCameraLock(1);
        pos.vy -= dss::Fix32(g_TownPlayerActionInfo.fallSpeed_);
        setPosition(pos);
    }
}

bool twn::TownPlayerManager::getMoveToFirstFlag()
{
    return party_.getMoveFirstFlag();
}

void twn::TownPlayerManager::playerActionExec()
{
    player_.execute();
    dss::Fix32Vector3 prevPos(cmn::g_cmnPartyInfo.startPos_);
    dss::Fix32Vector3 nextPos(cmn::g_cmnPartyInfo.position_);
    if (prevPos != nextPos) {
        switch (player_.actionType_) {
        case ACTION_TYPE_WALK:
        case ACTION_TYPE_ROPE:
        case ACTION_TYPE_KAIDAN:
        case ACTION_TYPE_CLIMB:
            partyDraw_.setWriggleCharaAll(1);
            break;
        default:
            partyDraw_.setWriggleCharaAll(0);
            break;
        }
        if (isLock() == false) {
            walkCounter_++;
            talkRefresh_++;
            if (talkRefresh_ >= 240) {
                talkRefresh_ = 0;
                cmn::PartyTalk::getSingleton().resetPartyTalk();
            }
        }
    } else {
        partyDraw_.setWriggleCharaAll(0);
    }
}

void twn::TownPlayerManager::inputPad(int padDir)
{
    player_.inputPad(padDir);
}

void twn::TownPlayerManager::inputClear()
{
    player_.inputClear();
}

void twn::TownPlayerManager::setPosition(dss::Fix32Vector3& pos)
{
    cmn::g_cmnPartyInfo.position_ = pos;
    party_.setMemberPos(0, pos);
}

dss::Fix32Vector3& twn::TownPlayerManager::getPosition()
{
    return cmn::g_cmnPartyInfo.position_;
}

void twn::TownPlayerManager::setPartyToFirst(dss::Fix32Vector3& pos)
{
    cmn::g_cmnPartyInfo.position_ = pos;
    party_.setAllPotition(pos);
}

void twn::TownPlayerManager::setDirection(short idx)
{
    cmn::g_cmnPartyInfo.dirIdx_ = idx;
    party_.setMemberDir(0, idx);
}

short twn::TownPlayerManager::getDirection()
{
    return cmn::g_cmnPartyInfo.dirIdx_;
}

void twn::TownPlayerManager::setFormation(int frmDir, int charaDir, dss::Fix32 speed)
{
    dss::Fix32Vector3 vec = TownActionCalculate::getParamVec(frmDir);
    vec.normalize();
    vec *= dss::Fix32(g_TownPlayerActionInfo.walkSpeed_);
    short idx = TownActionCalculate::getIdxByParam(charaDir);
    setDirection(idx);
    party_.setFormation(vec, idx, speed);
    vec *= -1;
    TownActionCalculate::getIdxByVec(idx, vec);
    party_.formationDir_ = idx;
    frmDirIdx_ = idx;
}

bool twn::TownPlayerManager::isLock()
{
    if (player_.isRemote() == 1 || cmn::PlayerManager::isLock() == true) {
        return true;
    }
    return false;
}

void twn::TownPlayerManager::setLock(bool lock)
{
    if (locked_ == 0) {
        partyDraw_.setExcute(false);
        TownCharacterManager::getSingleton()->setAllEventLock(true);
        TownCharacterManager::getSingleton()->eventLockAllChraraAnim();
        setAnimation(2);
        partyDraw_.setWriggleCharaAll(0);
        TownStageManager::getSingleton()->setBoxtestFlag(0);
        TownDamageFloor::getSingleton().check_ = 0;
        TownDamageFloor::getSingleton().resetMemberColor();
    }
    cmn::PlayerManager::setLock(lock);
    player_.inputClear();
    if (locked_ == 0) {
        partyDraw_.setExcute(true);
        charaColl_ = 1;
        TownCharacterManager::getSingleton()->setAllEventLock(false);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        setAnimation(1);
        TownStageManager::getSingleton()->setBoxtestFlag(defaultClip_);
    }
}

void twn::TownPlayerManager::setCameraRotToNorth()
{
    switch (cameraLot_) {
    case ROT_TO_NORTH:
    case ROT_TO_NORTH_END:
    case ROT_TO_NORTH_FREE:
        return;
    }
    if (player_.isRemote() == 0 || g_TownPlayerActionInfo.spa_ == 1) {
        cameraLot_ = ROT_TO_NORTH;
        setLock(true);
    }
}

void twn::TownPlayerManager::setCameraRot()
{
    bool ret;
    short dirIdx = getDirection();
    short prevIdx = dirIdx;
    switch (cameraLot_) {
    case ROT_NONE:
    case ROT_TO_NORTH_END:
    case ROT_TO_NORTH_FREE:
        break;
    case ROT_TO_NORTH: {
        short addAngle = 0;
        if (TownCamera::getSingleton()->setAngleNorth(addAngle) == true) {
            setLock(false);
            cameraLot_ = ROT_TO_NORTH_END;
        }
        if (player_.actionType_ != ACTION_TYPE_ROPE) {
            setDirection(addAngle + dirIdx);
        }
        cmn::g_BasicMapLink.moveLink_ = 1;
        break;
    }
    case ROT_TO_R:
        ret = TownCamera::getSingleton()->rotateR();
        if (TownCamera::getSingleton()->flagRotateR == 1 && player_.actionType_ != ACTION_TYPE_ROPE && ret == true) {
            dirIdx = (unsigned short)(short)(dirIdx - 0x100);
            setDirection(dirIdx);
        }
        break;
    case ROT_TO_L:
        ret = TownCamera::getSingleton()->rotateL();
        if (TownCamera::getSingleton()->flagRotateL == 1 && player_.actionType_ != ACTION_TYPE_ROPE && ret == true) {
            dirIdx = (unsigned short)(short)(dirIdx + 0x100);
            setDirection(dirIdx);
        }
        break;
    }
    prev_cameraLot_ = cameraLot_;
    if (cameraLot_ != ROT_TO_NORTH && cameraLot_ != ROT_TO_NORTH_END) {
        cameraLot_ = ROT_NONE;
    }
    if (dirIdx != prevIdx) {
        g_TownPlayerActionInfo.clearActionInfo();
    }
}

void twn::TownPlayerManager::setSimpleMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame)
{
    setLock(true);
    scriptMove_.setActionMove(prev, next);
    scriptMove_.setMoveFrame(frame);
    scriptType_ = 1;
}

void twn::TownPlayerManager::setSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed)
{
    setLock(true);
    dss::Fix32 defaultSpeed(TownCharacterManager::defaultSpeed);
    speed = defaultSpeed * speed;
    scriptMove_.setActionMove(prev, next);
    scriptMove_.setMoveSpeed(speed);
    scriptType_ = 1;
}

void twn::TownPlayerManager::setJumpMove(dss::Fix32Vector3& endPos, int frame)
{
    dss::Fix32Vector3 pos = getPosition();
    scriptMove_.setJumpMove(pos, endPos, frame);
    scriptType_ = 2;
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        partyDraw_.partyCharacter_[i].setShadowFlag(0);
    }
    setLock(true);
}

int twn::TownPlayerManager::isFinish()
{
    return scriptType_ == 0;
}

void twn::TownPlayerManager::setMapObjMove(int flag, int mapUid, dss::Fix32Vector3& pos)
{
    if (flag == 1) {
        scriptType_ = 7;
        objMoveUid_ = mapUid;
        objMovePos_ = pos;
    } else {
        scriptType_ = 0;
    }
}

void twn::TownPlayerManager::setCameraRotType(int type)
{
    if (player_.isRemote() == 1 && g_TownPlayerActionInfo.spa_ == 0) {
        return;
    }
    if (prev_cameraLot_ != ROT_TO_NORTH && prev_cameraLot_ != ROT_TO_NORTH_END) {
        cameraLot_ = (CAMERA_ROT_TYPE)type;
        return;
    }
    if (prev_cameraLot_ == ROT_TO_NORTH_END && type == ROT_NONE) {
        cameraLot_ = ROT_NONE;
    }
}

bool twn::TownPlayerManager::isIdoLinkPos()
{
    dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getHitSurfacePosByType(5);
    dss::Fix32Vector3 vec = pos - cmn::g_cmnPartyInfo.position_;
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(cmn::g_cmnPartyInfo.dirIdx_, dir);
    dss::Fix32 dot = vec * dir;
    if (dot.value >= 0x424) {
        return true;
    }
    return false;
}

void twn::TownPlayerManager::scriptExecute()
{
    dss::Fix32Vector3 nowPos = getPosition();
    dss::Fix32Vector3 nextPos = nowPos;
    short dirIdx = getDirection();
    scriptMove_.execMove(nextPos);
    if (rotLock_ == 1) {
        setDirection(dirIdx);
    } else if (nextPos != nowPos) {
        dss::Fix32Vector3 vec = nextPos - nowPos;
        short idx = getDirection();
        TownActionCalculate::getIdxByVec(idx, vec);
        setDirection(idx);
    }
    int coll = scriptColl_;
    if ((coll & 2) || (coll & 1)) {
        TownStageManager::getSingleton()->characoterColl(nowPos, nextPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), &nextPos, coll);
    }
    if (scriptColl_ & 4) {
        dss::Fix32Vector3 pos = nextPos;
        TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, g_TownPlayerActionInfo.normalNpcR_);
        if (nextPos != pos) {
            nextPos = nowPos;
            scriptMove_.setup();
            scriptType_ = 5;
            setMoveToFirstFlag();
        }
    }
    setPosition(nextPos);
    if (player_.actionType_ == ACTION_TYPE_IKADA) {
        player_.townActionIkada_.setIkadaPosition(nextPos);
    }
    if (scriptType_ == 4) {
        player_.townActionIkada_.setIkadaPosition(nextPos);
    }
    if (scriptMove_.moveUpdate() == true) {
        switch (scriptType_) {
        case 2:
            partyDraw_.partyCharacter_[0].setShadowFlag(1);
            setMoveToFirstFlag();
            scriptType_ = 3;
            break;
        case 3:
            if (getMoveToFirstFlag() == false) {
                scriptType_ = 0;
                setLock(false);
                int count = partyDraw_.countReal_;
                for (int i = 0; i < count; i++) {
                    partyDraw_.partyCharacter_[i].setShadowFlag(1);
                }
            }
            break;
        default:
            scriptType_ = 0;
            setShadowExec(false);
            setLock(false);
            break;
        }
    }
}

void twn::TownPlayerManager::setMoveToFirstFlag()
{
    party_.setMoveFirstFlag(true);
}

void twn::TownPlayerManager::setScriptRot(int frame, short idx, int flag)
{
    scriptRotFlag_ = 1;
    dss::Vector3<short> start(0, getDirection(), 0);
    if (flag == 0) {
        idx = -idx;
    }
    dss::Vector3<short> rot(0, idx, 0);
    scriptMove_.setSimpleRot(start, rot, frame);
}

int twn::TownPlayerManager::getInpasMapObj()
{
    return g_TownPlayerActionUtil.getInpasMapObj();
}

bool twn::TownPlayerManager::getPlayerCopyInfo(int playerNo, dss::Fix32Vector3& pos, short& idx, int& charNo)
{
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCarriageOutCount();
    for (int i = 0; i < count; i++) {
        if (playerNo == status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_) {
            charNo = status::g_Party.getPlayerStatus(i).haveStatusInfo_.getCharaIndex();
            pos = party_.getMemberPos(i);
            idx = party_.getMemberDir(i);
            partyDraw_.setAlpha(i, 0);
            return true;
        }
    }
    return false;
}

bool twn::TownPlayerManager::isSaveAndBattleOK()
{
    switch (player_.actionType_) {
    case ACTION_TYPE_WALK:
    case ACTION_TYPE_SHIP:
    case ACTION_TYPE_IKADA:
        return true;
    }
    return false;
}

bool twn::TownPlayerManager::checkSearchMapObj(bool searchFlag)
{
    int floor = 0;
    int floorMapUid = TownExtraMapObjManager::getSingleton().checkFloorMapUid(cmn::g_cmnPartyInfo.position_);
    if (floorMapUid != 0) {
        searchObject_ = floorMapUid;
        floor = 1;
        int coffer = TownFurnitureManager::getSingleton()->checkCoffer(floorMapUid);
        if (coffer != 1 || (coffer == 1 && searchFlag == true)) {
            TownFurnitureManager::getSingleton()->checkObject(floorMapUid, 1);
            if (TownFurnitureManager::getSingleton()->prevCheck_ != 0) {
                cmn::PartyTalk::getSingleton().resetPreMessage();
            }
            return true;
        }
    }
    int searchObjectId = g_TownPlayerActionInfo.searchObjectId_;
    int mapUid = TownStageManager::getSingleton()->getMapObjUid(searchObjectId);
    if (TownStageManager::getSingleton()->getCommonID(searchObjectId) == 0x13ef) {
        if (checkIdo() == true && isIdoLinkPos() == true) {
            int index = TownFurnitureManager::getSingleton()->getFurnitureIndex(mapUid);
            if (status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(index)->flagIndex)) {
                return false;
            }
        } else {
            return false;
        }
    }
    if (mapUid == 0) {
        floor = 1;
        mapUid = TownStageManager::getSingleton()->coll_.floorMapUid_;
    }
    if (mapUid != 0) {
        searchObject_ = mapUid;
        if (floor == 0 && isMapObjBackSide(mapUid) == true && TownFurnitureManager::getSingleton()->checkRevMessage(mapUid) == true) {
            return true;
        }
        if (TownFurnitureManager::getSingleton()->checkObject(mapUid, searchFlag)) {
            int commonId = TownStageManager::getSingleton()->getCommonID(searchObjectId);
            if ((commonId == 0xc1c || commonId == 0xd48) && searchFlag == false) {
                g_TownPlayerActionInfo.searchObjectId_ = -1;
            }
            return true;
        }
    }
    return false;
}

bool twn::TownPlayerManager::checkIdo()
{
    if (player_.actionType_ == ACTION_TYPE_ROPE) {
        return false;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(6) != -1) {
        return false;
    }
    int idoSurfaceId = g_TownPlayerActionInfo.surfaceId5_;
    if (idoSurfaceId != -1) {
        TownStageManager::getSingleton()->coll_.surfaceType_[5] = idoSurfaceId;
        if (isIdoLinkPos() == true) {
            int link = 0;
            int searchObjectId = g_TownPlayerActionInfo.searchObjectId_;
            int mapUid = TownStageManager::getSingleton()->getMapObjUid(searchObjectId);
            if (TownStageManager::getSingleton()->getCommonID(searchObjectId) != 0x13ef) {
                link = 1;
            } else {
                int index = TownFurnitureManager::getSingleton()->getFurnitureIndex(mapUid);
                if (index != -1 && status::g_StageInfo.getFurnFlag(dq6::level::FurnitureData::getRecord(index)->flagIndex)) {
                    link = 1;
                }
            }
            if (link == 1) {
                g_StageTemporary.idoLinkEnterFlag_ = 1;
                g_StageTemporary.idoLinkInFlag_ = 1;
                g_StageTemporary.idoLinkDir_ = getDirection();
                dss::Fix32Vector3 pos = getPosition();
                g_StageTemporary.idoLinkPos_ = pos;
                cmn::g_BasicMapLink.moveLink_ = 0;
            }
            return true;
        }
    }
    return false;
}

bool twn::TownPlayerManager::checkTalkToCharacter()
{
    if (player_.actionType_ == ACTION_TYPE_SHIP && player_.townActionShip_.checkCharaTalk() == true) {
        return true;
    }
    int ctrSurfaceId;
    int searchPolyNo;
    int searchObjectId;
    searchObjectId = g_TownPlayerActionInfo.searchObjectId_;
    ctrSurfaceId = g_TownPlayerActionInfo.surfaceId12_;
    searchPolyNo = g_TownPlayerActionInfo.searchPolyNo_;
    dss::Fix32 len(TownPlayerAction::walkCtrLen);
    TownActionCalculate::checkFarTalk(cmn::g_cmnPartyInfo.position_, ctrSurfaceId, searchObjectId, searchPolyNo, len);
    if (TownActionCalculate::checkTalking(cmn::g_cmnPartyInfo.position_, cmn::g_cmnPartyInfo.dirIdx_, searchObjectId) == true) {
        return true;
    }
    return false;
}

bool twn::TownPlayerManager::isMapObjBackSide(int uid)
{
    dss::Fix32Vector3 vec = getPosition() - TownStageManager::getSingleton()->getMapUidPos(uid);
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32Vector3 dir = TownStageManager::getSingleton()->getMapUidRot(uid);
    TownActionCalculate::getDirByIdx(dir.vy.value, dir);
    dss::Fix32 dot = vec * dir;
    if (dot.value <= -0x6c3) {
        return true;
    }
    return false;
}

bool twn::TownPlayerManager::checkScriptSearch()
{
    bool backSide = false;
    int MapUid = TownExtraMapObjManager::getSingleton().checkFloorMapUid(cmn::g_cmnPartyInfo.position_);
    if (MapUid <= 0) {
        int searchObjectId = g_TownPlayerActionInfo.searchObjectId_;
        MapUid = TownStageManager::getSingleton()->getMapObjUid(searchObjectId);
        if (MapUid > 0 && isMapObjBackSide(MapUid) == true) {
            backSide = true;
        }
    }
    if (MapUid <= 0) {
        MapUid = TownStageManager::getSingleton()->coll_.floorMapUid_;
    }
    if (MapUid > 0) {
        if (TownFurnitureManager::getSingleton()->checkCoffer(MapUid) == 1) {
            return false;
        }
        if (backSide == true) {
            int index = TownFurnitureManager::getSingleton()->getFurnitureIndex(MapUid);
            if (index != -1 && TownFurnitureManager::getSingleton()->checkRevMessage(index) == true) {
                return false;
            }
        }
        for (int i = 0; i < SCRIPT_SEARCH_OBJECT_NUM; i++) {
            if (MapUid == scriptSearchUid_[i]) {
                searchObject_ = MapUid;
                return true;
            }
        }
        for (int i = 0; i < searchRangeCount_; i++) {
            if (searchRange_[i].uid1 <= MapUid && searchRange_[i].uid2 >= MapUid) {
                searchObject_ = MapUid;
                return true;
            }
        }
    }
    return false;
}

void twn::TownPlayerManager::resetParty()
{
    status::g_Party.setDisplayMode();
    int shadow = partyDraw_.shadow_;
    if (status::g_Party.getCount() != 0) {
        partyDraw_.cleanup();
        partyDraw_.setup();
        int count = partyDraw_.countReal_;
        for (int i = 0; i < count; i++) {
            partyDraw_.setPosition(i, party_.getMemberPos(i));
            partyDraw_.setRotate(i, party_.getMemberDir(i));
        }
    }
    setDistance();
    resetAlpha();
    switch (player_.actionType_) {
    case ACTION_TYPE_SHIP:
        setDrawPartyNone();
        break;
    case ACTION_TYPE_IKADA:
        setPartyDrawOne();
        break;
    }
    TownStageEffectManager::getSingleton()->mirror_.resetMirrorCharacter();
    setShadowExec(shadow);
}

void twn::TownPlayerManager::requestCharacterReload()
{
    partyDraw_.requestCharacterReload();
}

int twn::TownPlayerManager::getPartyDrawCount()
{
    return partyDraw_.countReal_;
}

void twn::TownPlayerManager::resetDrawPartyCount()
{
    partyDraw_.resetDrawPartyCount();
}

void twn::TownPlayerManager::setPartyDrawOne()
{
    partyDraw_.setDrawPartyOne();
}

void twn::TownPlayerManager::setDrawPartyNone()
{
    partyDraw_.setDrawPartyNone();
}

void twn::TownPlayerManager::setAnimation(int flag)
{
    partyDraw_.setAnimation(flag);
}

void twn::TownPlayerManager::setAnimationOne(int flag)
{
    partyDraw_.setAnimationOne(flag);
}

void twn::TownPlayerManager::setShadowExec(int flag)
{
    partyDraw_.shadow_ = flag;
}

void twn::TownPlayerManager::resetAlpha()
{
    partyDraw_.resetAlpha();
}

void twn::TownPlayerManager::setPartyDrawAlpha(int index, char alpha)
{
    partyDraw_.setAlpha(index, alpha);
}

char twn::TownPlayerManager::getPartyDrawAlpha(int index)
{
    return partyDraw_.partyDispAlpha_[index];
}

void twn::TownPlayerManager::setAlphaAll(char alpha)
{
    partyDraw_.setAlphaAll(alpha);
}

void twn::TownPlayerManager::addPartyDrawAlpha(int index, char a)
{
    partyDraw_.addAlpha(index, a);
}

void twn::TownPlayerManager::setStartEraseParty()
{
    int count = getPartyDrawCount();
    party_.changeAlpha_ = 1;
    for (int i = 1; i < count; i++) {
        setPartyDrawAlpha(i, 0);
    }
}

void twn::TownPlayerManager::setMemberColor(int index, unsigned short color)
{
    partyDraw_.setMemberColor(index, color);
}

unsigned short twn::TownPlayerManager::getDamageColor(int type)
{
    switch (type) {
    case 1:
        return TownPartyDraw::colorDoku;
    case 0:
        return TownPartyDraw::colorBarrier;
    case 3:
        return TownPartyDraw::colorBarrier;
    case 2:
        return TownPartyDraw::colorYogan;
    }
    return 0x7fff;
}

void twn::TownPlayerManager::changePlayerPose(int index, int set)
{
    partyDraw_.changePose(index, set);
}

void twn::TownPlayerManager::changeAllPartyPose(int set)
{
    partyDraw_.changeAllPose(set);
}

void twn::TownPlayerManager::setVanAndBasha()
{
    partyDraw_.setVanAndBasha();
}

void twn::TownPlayerManager::riseupSetParty(int mark, int index)
{
    if (index >= 1 && status::g_StageAttribute.isCarriageEnter() && status::g_Party.carriage_ != 0) {
        index += 2;
    }
    riseupIndex_ = TownRiseupManager::getSingleton().setup(mark, party_.getMemberPos(index));
}

bool twn::TownPlayerManager::riseupEnd()
{
    return TownRiseupManager::getSingleton().isFinish(riseupIndex_);
}

void twn::TownPlayerManager::setDistance()
{
    dss::Fix32 distance(g_TownPlayerActionInfo.defaultDistance_);
    dq6::level::CharacterWidth::setup();
    int dstMax = dq6::level::CharacterWidth::getArraySize();
    dss::Fix32 disF;
    dss::Fix32 disB;
    dss::Fix32 disR;
    dss::Fix32 disL;
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        int charaIndex = partyDraw_.charaIndex_[i];
        for (int j = 0; j < dstMax; j++) {
            if (charaIndex == dq6::level::CharacterWidth::getRecord(j)->getIndex()) {
                disF = dq6::level::CharacterWidth::getRecord(j)->townFront;
                disB = dq6::level::CharacterWidth::getRecord(j)->townBack;
                if (disF == dss::Fix32(0L)) {
                    disF = distance;
                }
                if (disB == dss::Fix32(0L)) {
                    disB = distance;
                }
                disR = distance;
                disL = distance;
                party_.setCharaDistance(i, disF, disB, disR, disL);
                break;
            }
        }
    }
    dq6::level::CharacterWidth::cleanup();
}

void twn::TownPlayerManager::setShadow()
{
    int count = partyDraw_.countReal_;
    int i;
    int j;
    int k;
    if (partyDraw_.shadow_ == 1) {
        int floorPoly = TownStageManager::getSingleton()->coll_.floorPolygonNo_;
        dss::Fix32Vector3 floorPos;
        TownStageManager::getSingleton()->stage_.collGetPolygonPos(floorPoly, &floorPos);
        allShadowReset_ = 0;
        dss::Fix32Vector3 position(cmn::g_cmnPartyInfo.position_);
        for (i = 0; i < count; i++) {
            dss::Fix32Vector3 pos(party_.getMemberPos(i));
            if (position.vx == pos.vx && position.vz == pos.vz) {
                if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == -1 || floorPoly == -1) {
                    partyDraw_.partyCharacter_[i].setShadowAlpha(0);
                } else {
                    dss::Fix32 fixMax(0x3000);
                    floorPos.vx = pos.vx;
                    floorPos.vz = pos.vz;
                    partyDraw_.partyCharacter_[i].setShadowPos(floorPos);
                    dss::Fix32 vol = (fixMax - (pos.vy - floorPos.vy)) / fixMax * 12;
                    if (vol < dss::Fix32(0L)) {
                        vol = 0L;
                    }
                    unsigned char alpha = vol.value / 4096;
                    alpha = dss::clamp<unsigned char>(0, alpha, 12);
                    partyDraw_.partyCharacter_[i].setShadowAlpha(alpha);

                    partyDraw_.partyCharacter_[i].setShadowStay(0);
                }
            }
        }
    } else if (allShadowReset_ == 0) {
        partyDraw_.partyCharacter_[0].setShadowStay(1);
        partyDraw_.partyCharacter_[0].setShadowAlpha(12);
        int floorPoly = TownStageManager::getSingleton()->coll_.floorPolygonNo_;
        dss::Fix32Vector3 floorPos;
        TownStageManager::getSingleton()->stage_.collGetPolygonPos(floorPoly, &floorPos);
        allShadowReset_ = 1;
        dss::Fix32Vector3 position(cmn::g_cmnPartyInfo.position_);
        for (j = 1; j < count; j++) {
            dss::Fix32Vector3 pos(party_.getMemberPos(j));
            int value = pos.vy.value - floorPos.vy.value;
            if (value >= 0 && value < 0x3c) {
                partyDraw_.partyCharacter_[j].setShadowStay(1);
                partyDraw_.partyCharacter_[j].setShadowAlpha(12);
            } else {
                allShadowReset_ = 0;
            }
        }
    }
    if (g_TownPlayerActionInfo.climbEndShadow_ == 1) {
        if (cmn::g_cmnPartyInfo.startPos_ != cmn::g_cmnPartyInfo.position_) {
            g_TownPlayerActionInfo.climbEndSteps_++;
        }
        dss::Fix32 height(g_TownPlayerActionInfo.climbPosZ_);
        for (k = 1; k < count; k++) {
            dss::Fix32Vector3 pos(party_.getMemberPos(k));
            if (height == pos.vz && g_TownPlayerActionInfo.climbEndSteps_ < k * 8) {
                partyDraw_.partyCharacter_[k].setShadowAlpha(0);
            } else {
                partyDraw_.partyCharacter_[k].setShadowStay(1);
                partyDraw_.partyCharacter_[k].setShadowAlpha(12);
            }
        }
        if (g_TownPlayerActionInfo.climbEndSteps_ >= (partyDraw_.countReal_ - 1) * 8) {
            g_TownPlayerActionInfo.climbEndShadow_ = 0;
            for (int i = 1; i < count; i++) {
                partyDraw_.partyCharacter_[i].setShadowStay(1);
                partyDraw_.partyCharacter_[i].setShadowAlpha(12);
            }
        }
    }
}

void twn::TownPlayerManager::setNPCMilayou()
{
    if (g_AreaFlag.check(0x7d) != false && g_AreaFlag.check(0x81) != true) {
        status::g_Party.setBattleMode();
        int index = status::g_Party.getSortIndex(0xb);
        int enable = dq6::level::g_LevelDataUtility.isEnablePictureCharaArea(0xb, g_Global.areaNo_);
        if (index != -1 && enable == false) {
            status::g_Party.del(index);
        }
        if (index == -1 && enable == true) {
            status::g_Party.add(0xb);
        }
    }
}

void twn::TownPlayerManager::setMenuSearch(bool flag)
{
    int searchObjectId = g_TownPlayerActionInfo.searchObjectId_;
    int commonId = TownStageManager::getSingleton()->getCommonID(searchObjectId);
    menuSearch_ = 0;
    if (commonId == 0xc1c || commonId == 0xd48) {
        if (flag == true) {
            menuSearch_ = 1;
        }
    } else {
        menuSearch_ = 0;
    }
}

int twn::TownPlayerManager::isMenuSearch()
{
    return menuSearch_;
}

