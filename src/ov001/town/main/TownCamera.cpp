#pragma ipa file
#pragma thumb on
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/leveldata/CharacterScale.hpp"
#include "main/cmn/CameraControl.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/global/Global.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/status/StageTemporary.hpp"

inline void dss::DualCamera::setOffset(Fix32 offset)
{
    m_offset = offset;
}

inline void dss::DualCamera::setRotXYZ(Vector3<short> angle)
{
    m_camera0.setAngle(angle);
}

inline void dss::DualCamera::setDistance(Fix32 distance)
{
    m_camera0.setDistance(distance);
    m_camera1.setDistance(distance);
}

inline void dss::DualCamera::setFOV2(int fovy)
{
    m_camera0.setFOV2(fovy);
    m_camera1.setFOV2(fovy);
}

inline void dss::DualCamera::setScaleW(Fix32 scaleW)
{
    m_camera0.setScaleW(scaleW);
    m_camera1.setScaleW(scaleW);
}

inline void twn::TownStageManager::setCameraNo(int no, int screen)
{
    stage_.drawCount_[screen] = 0;
    stage_.m_fld.SetCameraNo(no, screen);
}

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

// DQ VI: dq6ds_character_scale.dat record (index = camera y angle >> 8)
struct CharacterScaleRecord {
    unsigned short scale;                       // 0x00
    short offsetY;                              // 0x02
};

static inline CharacterScaleRecord* getCharacterScale(int index)
{
    return (CharacterScaleRecord*)dq6::level::CharacterScale::binary_.getRecord(
        index, dq6::level::CharacterScale::addr_, dq6::level::CharacterScale::filename_,
        dq6::level::CharacterScale::loadSwitch_);
}

static inline bool isEven()
{
    return (getDisplayFrame() & 1) == 0;
}

namespace dq6 {
    static const float TOWN_CAMERA_DISTANCE = 39.55f;
}

#pragma explicit_zero_data on
static short defaultAngleY = 0;
static const dss::Fix32Vector3 position(0, 0, 0);
static short defaultAngleZ = 0;
static short defaultAngleX = -8556;
static short battleAngleY = 0;
static dss::Vector3<short> default_angle(defaultAngleX, defaultAngleY, defaultAngleZ);
static float dreamDistance = 7.54f;
static dss::Fix32 distance(dq6::TOWN_CAMERA_DISTANCE);
static dss::Fix32 offset(2L);
static const dss::Fix32 battleDistance(10 << 16);
static short dir_offset = 1456;
static short dreamAngleX = -364;
static const short battleDirOffset = degreeToAngle(dss::Fix32(30 << 12));
static float dreamTargetX = 0.0f;
static float dreamTargetY = 0.7815f;
static short dreamAngleZ = 0;
static const dss::Fix32 battleOffset(98 << 12);
static short battleAngleZ = 0;
static const short battleAngleX = -128;
static dss::Vector3<short> battle_angle(battleAngleX, battleAngleY, battleAngleZ);
static cmn::CameraControl cameraControl_[4];

TownCamera::TownCamera()
{
}

TownCamera::~TownCamera()
{
}

TownCamera* TownCamera::getSingleton()
{
    static TownCamera camera_;
    return &camera_;
}

static short dreamAngleY = 0;
static short fov = 10;
static const dss::Fix32 dreamOffset(60 << 12);
static float dreamTargetZ = -1.02f;

void TownCamera::initialize()
{
    camera_.setup();
    camera_.setTarget(position, 0);
    camera_.setDistance(distance);
    camera_.setRotXYZ(default_angle);
    camera_.setOffset(offset);
    camera_.m_dirOffset = dir_offset;
    camera_.m_cameraNo = 1;
    camera_.setFOV2(fov);
    dss::Fix32 scaleW;
    scaleW.value = 0x100;
    camera_.setScaleW(scaleW);
    store();
    cameraLock_ = 0;
    camera_.m_pursue = 1;
    isPovMove_ = 0;
    endCameraReset_ = 0;
    isMove_ = 0;
    changeAngle_ = 0;
    eventCamera_ = 0;
    playEventCamera_ = 0;
    changeDefaultAngleFlag_ = 0;
    changeDefaultAngle_ = default_angle;
    effect_ = 0;
    unused_12c = 0;
    for (int i = 0; i < 4; i++) {
        cameraControl_[i].initialize();
    }
    camera_.m_calcCamera0 = 0;
    camera_.m_calcCamera1 = 1;
    for (int i = 0; i < CONTROL_MAX; i++) {
        control_[i] = NULL;
    }
    setControl(0, &lookAtPlayer_);
    setControl(4, &normalEye_);
    lookAtPlayer_.setup(0);
    normalEye_.setup(9);
    vibration_.setMoveLock(true);
}

void TownCamera::execute()
{
    if (effect_ != 0) {
        return;
    }
    checkChangeControl();
    for (int i = 0; i < CONTROL_MAX; i++) {
        if (control_[i] != NULL) {
            control_[i]->execute(&camera_);
            int no = control_[i]->isEndNo();
            if (no != -1) {
                control_[i]->cleanup();
                control_[i] = NULL;
                changeState(no);
            }
        }
    }
}

void TownCamera::draw()
{
    if (effect_ != 0) {
        camera_.applyG3d();
        BillboardCharacter::updateCameraAngle();
        return;
    }
    int index = (unsigned int)(unsigned short)camera_.m_camera0.getAngle().vy >> 8;
    dss::Fix32 scale(getCharacterScale(index)->scale);
    dss::Fix32 offsetY(getCharacterScale(index)->offsetY);
    BillboardCharacter::setCharacterScale(dss::Fix32(scale));
    DisplayCharacter::drawOffsetY_ = dss::Fix32(offsetY);
    camera_.applyCamera();
    if (getDisplayFrame() & 1) {
        ((getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1)->calcLookDirection();
    } else {
        ((getDisplayFrame() & 1) == 0 ? &camera_.m_camera0 : &camera_.m_camera1)->calcLookDirection();
    }
    DSSAObjectWithCamera::camera_ = !isEven() ? &camera_.m_camera0 : &camera_.m_camera1;
    flagRotateL = 0;
    flagRotateR = 0;
    BillboardCharacter::updateCameraAngle();
}

void TownCamera::stopPlayEventCamera()
{
    setLockPov(0);
}

void TownCamera::setDreamCameraSetting()
{
    camera_.setup();
    camera_.setFOV2(50);
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    camera_.setScaleW(scaleW);
    cameraLock_ = 1;
    camera_.m_dirOffset = 0;
    camera_.setOffset(dreamOffset);
    dss::Fix32Vector3 target((dss::Fix32(dreamTargetX)), (dss::Fix32(dreamTargetY)), (dss::Fix32(dreamTargetZ)));
    dss::Fix32 dist(dreamDistance);
    dss::Vector3<short> angle(dreamAngleX, dreamAngleY, dreamAngleZ);
    camera_.setTarget(target, 0);
    camera_.setDistance(dist);
    camera_.setRotXYZ(angle);
    camera_.m_calcCamera0 = 0;
    setControl(0, NULL);
    setControl(4, &normalEye_);
    lookAtPlayer_.setup(0);
    normalEye_.setup(9);
    vibration_.setMoveLock(true);
}

void TownCamera::resetTownCameraSetting()
{
    camera_.setDistance(distance);
    camera_.setRotXYZ(default_angle);
    camera_.setOffset(offset);
    camera_.m_dirOffset = dir_offset;
    camera_.setFOV2(fov);
    dss::Fix32 scaleW;
    scaleW.value = 0x100;
    camera_.setScaleW(scaleW);
    cameraLock_ = 0;
    changeDefaultAngleFlag_ = 0;
    changeDefaultAngle_ = default_angle;
    g_StageTemporary.pushCameraAngle(default_angle);
    camera_.m_calcCamera0 = 0;
    vibration_.setMoveLock(true);
    setControl(0, &lookAtPlayer_);
    setControl(4, &normalEye_);
    lookAtPlayer_.setup(0);
    normalEye_.setup(9);
}

void TownCamera::terminate()
{
    for (int i = 0; i < 4; i++) {
        cameraControl_[i].terminate();
    }
    if (changeDefaultAngleFlag_ == 1) {
        dss::Vector3<short> angle(default_angle.vx, default_angle.vy, default_angle.vz);
        angle.vy = camera_.m_camera0.getAngle().vy;
        camera_.m_camera0.setAngle(angle);
    }
    if (endCameraReset_ == 1 || g_Global.nextMapNameId == 9999) {
        camera_.m_camera0.setAngle(default_angle);
    }
    restore();
}

bool TownCamera::setAngleNorth(short& retAngle)
{
    bool ret = false;
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> target(now.vx, now.vy, now.vz);
    short dy = target.vy > 0 ? -0x200 : 0x200;
    if (target.vy < 0x200 && target.vy > -0x200) {
        dy = 0;
        target.vy = dy;
        camera_.setRotXYZ(target);
        ret = true;
    } else {
        target.vy += dy;
        camera_.setRotXYZ(target);
    }
    retAngle = dy;
    return ret;
}

bool TownCamera::rotateL()
{
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    int prev = angle.vy;
    angle.vy = prev + 0x100;
    if (limitL == dss::Fix32(-1L)) {
        angle.vy = 0;
    } else if (limitL != dss::Fix32(0L)) {
        angle.vy = dss::clamp<int>(angle.vy, -degreeToAngle(limitR), degreeToAngle(limitL));
    }
    int ry = angle.vy;
    if (ry == 0) {
        flagRotateL = 0;
    } else {
        flagRotateL = 1;
    }
    camera_.setRotXYZ(angle);
    if (prev == ry) {
        return false;
    }
    return true;
}

bool TownCamera::rotateR()
{
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    int prev = angle.vy;
    angle.vy = prev - 0x100;
    if (limitR == dss::Fix32(-1L)) {
        angle.vy = 0;
    } else if (limitR != dss::Fix32(0L)) {
        angle.vy = dss::clamp<int>(angle.vy, -degreeToAngle(limitR), degreeToAngle(limitL));
    }
    int ry = angle.vy;
    if (ry == 0) {
        flagRotateR = 0;
    } else {
        flagRotateR = 1;
    }
    camera_.setRotXYZ(angle);
    if (prev == ry) {
        return false;
    }
    return true;
}

void TownCamera::setLimitL(dss::Fix32 left)
{
    limitL = left;
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    if (limitL != dss::Fix32(0L)) {
        if (limitL == dss::Fix32(-1L)) {
            camera_.setRotXYZ(changeDefaultAngle_);
            return;
        }
        if (angle.vy > (short)degreeToAngle(limitL)) {
            angle.vy = degreeToAngle(limitL);
        }
        camera_.setRotXYZ(angle);
    }
}

void TownCamera::setLimitR(dss::Fix32 right)
{
    limitR = right;
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    if (limitR != dss::Fix32(0L)) {
        if (limitR == dss::Fix32(-1L)) {
            camera_.setRotXYZ(changeDefaultAngle_);
            return;
        }
        if (angle.vy < (short)-degreeToAngle(limitR)) {
            angle.vy = -degreeToAngle(limitR);
        }
        camera_.setRotXYZ(angle);
    }
}

void TownCamera::resetAngle()
{
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    angle.vy = 0;
    camera_.setRotXYZ(angle);
}

void TownCamera::store()
{
    dss::Vector3<short>& pop = g_StageTemporary.popCameraAngle();
    dss::Vector3<short> angle(pop.vx, pop.vy, pop.vz);
    if (angle.vx != 0 || angle.vy != 0 || angle.vz != 0) {
        camera_.setRotXYZ(angle);
    }
}

void TownCamera::restore()
{
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angle(now.vx, now.vy, now.vz);
    g_StageTemporary.pushCameraAngle(angle);
}

void TownCamera::setDefaultAngle(dss::Vector3<short>& angle)
{
    dss::Vector3<short> temp(angle.vx, angle.vy, angle.vz);
    if (temp.vy == 0) {
        temp.vy = camera_.m_camera0.getAngle().vy;
    }
    camera_.m_camera0.setAngle(temp);
    changeDefaultAngle_ = angle;
    changeDefaultAngleFlag_ = 1;
}

void TownCamera::calcPositionFromAngle(dss::Vector3<short>& angle, dss::Fix32Vector3& pos, dss::Fix32Vector3& target)
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    dss::Fix32Vector3& dirVec = camera_.m_camera0.getDirection();
    rotX.setRotX(angle.vx);
    rotY.setRotY(angle.vy);
    dirVec.setFix32(0, 0, 1);
    dirVec *= camera_.m_camera0.getDistance();
    dirVec = rotX * dirVec;
    dirVec = rotY * dirVec;
    pos = target + dirVec;
    dirVec *= -1;
}

inline void TownCamera::setNormalEye()
{
    if (control_[4] == NULL || control_[4]->no_ != 9) {
        twn::TownActionCalculate::angleCalc(&camera_);
        setControl(4, &normalEye_);
        normalEye_.setup(9);
    }
}

void TownCamera::setCameraLock(int flag)
{
    if (flag == 0) {
        setNormalEye();
        setControl(0, &lookAtPlayer_);
        lookAtPlayer_.setup(0);
        vibration_.setMoveLock(true);
    }
    lookAtPlayer_.lock_ = flag;
    cameraLock_ = flag;
}

void TownCamera::setLockPov(int flag)
{
    camera_.m_pursue = !flag;
    if (flag == 0) {
        twn::TownActionCalculate::angleCalc(&camera_);
        setControl(4, &normalEye_);
        normalEye_.setup(9);
    } else {
        setControl(4, &eyeSettingPos_);
        eyeSettingPos_.setup(10);
    }
}

void TownCamera::battleCameraSetting()
{
    camera_.setup();
    camera_.setFOV2(50);
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    camera_.setScaleW(scaleW);
    dss::Fix32Vector3 target;
    target.vx.value = 0;
    target.vy.value = 0x4C00;
    target.vz.value = -0x78300;
    camera_.setTarget(target, 0);
    camera_.setRotXYZ(battle_angle);
    camera_.setDistance(battleDistance);
    camera_.m_camera0.setFar(0x13F000);
    camera_.m_camera1.setFar(0x13F000);
    cameraLock_ = 1;
    camera_.m_dirOffset = battleDirOffset;
    camera_.setOffset(battleOffset);
    camera_.calcPosition();
    camera_.m_calcCamera0 = 0;
    clearControl();
    setControl(0, &battleCamera_);
    battleCamera_.setup(5);
    battleCamera_.basePos_ = camera_.getPosition(0);
}

void TownCamera::startBattleCameraAnim(int no)
{
    battleCamera_.setData(no, &camera_);
}

bool TownCamera::isEndEventCamera()
{
    return playEventCamera_ == 0;
}

bool TownCamera::isEndResetCameraMove()
{
    if (!isEndChangeDistance()) {
        return false;
    }
    if (isMove_ == 0 && changeAngle_ == 0) {
        return true;
    }
    return false;
}

void TownCamera::resetCameraMove(int frame)
{
    dss::Fix32Vector3 pos = camera_.m_camera0.getTarget();
    dss::Fix32Vector3 target = twn::TownPlayerManager::getSingleton().getPosition();
    if (control_[4] == NULL) {
        twn::TownActionCalculate::angleCalc(&camera_);
        setControl(4, &normalEye_);
        normalEye_.setup(9);
    } else if (control_[4]->no_ != 9) {
        twn::TownActionCalculate::angleCalc(&camera_);
        setControl(4, &normalEye_);
        normalEye_.setup(9);
    }
    if (pos != target) {
        if (dss::abs<long>((pos - target).lengthsq().value) > 100) {
            setMoveTo(target, frame, true);
        } else {
            camera_.m_camera0.setTarget(target);
        }
    }
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    if (changeDefaultAngleFlag_ == 0) {
        if (default_angle.vx != camera_.m_camera0.getAngle().vx || default_angle.vy != camera_.m_camera0.getAngle().vy ||
            default_angle.vz != camera_.m_camera0.getAngle().vz) {
            setRotTo(default_angle, frame, true);
        }
    } else {
        if (changeDefaultAngle_.vx == camera_.m_camera0.getAngle().vx ||
            changeDefaultAngle_.vy == camera_.m_camera0.getAngle().vy ||
            changeDefaultAngle_.vz == camera_.m_camera0.getAngle().vz) {
            setRotTo(changeDefaultAngle_, frame, true);
        }
    }
    if (dss::Fix32(camera_.m_camera0.getDistance()) != distance) {
        resetDistance(frame);
    }
}

void TownCamera::setMoveTo(dss::Fix32Vector3& target, int frame, bool absFlag)
{
    dss::Fix32Vector3 pos = camera_.m_camera0.getTarget();
    dss::Fix32Vector3 tTarget;
    tTarget = absFlag ? target : target + pos;
    if (frame == 0) {
        camera_.m_camera0.setTarget(tTarget);
        return;
    }
    setControl(0, &lookAtSettingPos_);
    lookAtSettingPos_.setup(2);
    lookAtSettingPos_.setMoveFrame(pos, tTarget, frame);
    isMove_ = 1;
    vibration_.setMoveLock(false);
}

void TownCamera::setRotTo(dss::Vector3<short>& angle, int frame, bool absFlag)
{
    setNormalEye();
    dss::Vector3<short>& now = camera_.m_camera0.getAngle();
    dss::Vector3<short> angleNow(now.vx, now.vy, now.vz);
    if (!absFlag) {
        angle.vx += angleNow.vx;
        angle.vy += angleNow.vy;
        angle.vz += angleNow.vz;
    }
    if (frame == 0) {
        camera_.setRotXYZ(angle);
        return;
    }
    setControl(1, &angleRotation_);
    angleRotation_.setup(6);
    angleRotation_.setFrameRot(angleNow, angle, frame);
    changeAngle_ = 1;
}

void TownCamera::setChangeDistance(int frame, dss::Fix32 end)
{
    if (frame == 0) {
        camera_.setDistance(end);
        return;
    }
    setNormalEye();
    dss::Fix32Vector3 vec = camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition();
    dss::Fix32 len = vec.length();
    vec.normalize();
    camera_.m_camera0.m_direction = vec;
    camera_.m_camera0.setDistance(len);
    setControl(2, &changeDistanceControl_);
    changeDistanceControl_.setup(7);
    changeDistanceControl_.setData(frame, len, end);
    changeDistance_ = 1;
}

void TownCamera::resetDistance(int frame)
{
    if (frame == 0) {
        camera_.setDistance(distance);
        return;
    }
    dss::Fix32 len = (camera_.m_camera0.getTarget() - camera_.m_camera0.getPosition()).lengthsq();
    if (dss::abs<long>((len - distance * distance).value) <= 0x1000) {
        camera_.setDistance(distance);
        return;
    }
    setChangeDistance(frame, distance);
}

bool TownCamera::isEndChangeDistance()
{
    return changeDistance_ == 0;
}

void TownCamera::startPlayEventCamera(int no)
{
    setLockPov(1);
    twn::TownStageManager::getSingleton()->setCameraNo(no, 0);
    setControl(0, &eventDownScreen_);
    setControl(4, &normalEye_);
    eventDownScreen_.setup(4);
    normalEye_.setup(9);
}

void TownCamera::setTargetPlayer(int flag)
{
    if (flag == true) {
        setControl(0, &lookAtPlayer_);
        lookAtPlayer_.setup(0);
        vibration_.setMoveLock(true);
        cameraLock_ = 1;
    }
}

void TownCamera::setMoveTargetPlayer(int frame)
{
    dss::Fix32Vector3 target = twn::TownPlayerManager::getSingleton().getPosition();
    setMoveTo(target, frame, true);
}

void TownCamera::setMoveTragetChara(int index)
{
    setControl(0, &lookAtCharacter_);
    lookAtCharacter_.setup(1);
    lookAtCharacter_.index_ = index;
    vibration_.setMoveLock(true);
}

void TownCamera::setShake(int type, int count)
{
    setControl(3, &vibration_);
    vibration_.setup(8);
    vibration_.setVibration(type, count, &camera_);
    if (control_[0] != NULL) {
        int no = control_[0]->no_;
        if (no == 0 || no == 1 || no == 3) {
            vibration_.setMoveLock(true);
        } else {
            vibration_.setMoveLock(false);
        }
    }
}

void TownCamera::setPovMove(dss::Fix32Vector3 target, int frame, int flag)
{
    dss::Fix32Vector3 start = camera_.m_camera0.getPosition();
    if (flag) {
        target += start;
    }
    setControl(4, &eyeSettingPos_);
    eyeSettingPos_.setup(10);
    eyeSettingPos_.setData(start, target, frame);
    isPovMove_ = 1;
}

void TownCamera::setControl(int index, twn::CameraControlBase* control)
{
    if (control_[index] != NULL) {
        control_[index]->cleanup();
    }
    control_[index] = control;
}

void TownCamera::clearControl()
{
    for (int i = 0; i < CONTROL_MAX; i++) {
        setControl(i, NULL);
    }
}

void TownCamera::checkChangeControl()
{
    if (eventCamera_ == 0) {
        twn::TownStageManager* stage = twn::TownStageManager::getSingleton();
        if (stage->stage_.m_fld.m_camera_no[0] != 0 && stage->stage_.m_fld.m_camera_no[1] != 0) {
            for (int i = 0; i < CONTROL_MAX; i++) {
                if (control_[i] == NULL || control_[i]->no_ != 8) {
                    setControl(i, NULL);
                }
            }
            setControl(0, &eventAllScreen_);
            eventAllScreen_.setup(3);
            eventCamera_ = 1;
        }
    }
}

void TownCamera::changeState(int no)
{
    switch (no) {
    case 7:
        changeDistance_ = 0;
        break;
    case 6:
        changeAngle_ = 0;
        break;
    case 2:
        isMove_ = 0;
        break;
    case 3:
        eventCamera_ = 0;
        if (cameraLock_ == 0) {
            setControl(0, &lookAtPlayer_);
            setControl(4, &normalEye_);
            lookAtPlayer_.setup(0);
            normalEye_.setup(9);
        }
        break;
    case 10:
        isPovMove_ = 0;
        break;
    }
}
