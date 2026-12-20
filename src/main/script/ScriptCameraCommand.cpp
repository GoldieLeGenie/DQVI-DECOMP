#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Its vtable (weak, dead-stripped with ScriptCameraCommand_weakVtable) gives the ROM order of the statics.
struct ScriptCameraCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};

#include "ov001/script/ScriptCameraCommand.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/fld/FldStage.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on

struct PARAM_SET_CAMERA_TARGET_CHARA_FRAME_DQ6 {
    unsigned int frame;
    unsigned int objNo;
};

struct PARAM_FIELDMAP_CAMERA_GAZE {
    unsigned int frame;
};

struct PARAM_FIELDMAP_CAMERA_POSITION {
    int posX;
    int posY;
    unsigned int frame;
};

struct PARAM_CAMERA_ACTION_SET {
    unsigned int lock;
};

struct PARAM_SET_EVENT_CAMERA {
    int key;
    int frame;
};

struct PARAM_PLAY_EVENT_CAMERA {
    int no;
    int frame;
};

struct PARAM_MAP_EVENT_CAMERA {
    int no;
    int screen;
};

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline bool TownCamera::isEndMotion()
{
    return *(int*)((char*)this + 0x134) == 0 && *(int*)((char*)this + 0x130) == 0;
}

// the player position (DQ VI FieldPlayerManager 0x984, a reference)
inline dss::Fix32Vector3& getFieldPlayerPos(fld::FieldPlayerManager& manager)
{
    return **(dss::Fix32Vector3**)((char*)&manager + 0x984);
}

// the position the field camera looks at (DQ VI FieldPlayerManager 0x978)
inline dss::Fix32Vector3& getFieldCameraPos(fld::FieldPlayerManager& manager)
{
    return *(dss::Fix32Vector3*)((char*)&manager + 0x978);
}

inline void FldStage::getCameraKey(int no, dss::Fix32Vector3* pos, dss::Fix32Vector3* target, dss::Fix32Vector3 up)
{
    getCameraKey(no, (VecFx32*)pos, (VecFx32*)target, (VecFx32*)&up);
}

inline void twn::TownStageManager::getCameraKey(int no, dss::Fix32Vector3* pos, dss::Fix32Vector3* target, dss::Fix32Vector3 up)
{
    stage_.getCameraKey(no, pos, target, up);
}

inline void twn::TownStageManager::setCameraNo(int no, int screen)
{
    *(int*)((char*)this + 0x920 + screen * 4) = 0;
    stage_.m_fld.SetCameraNo(no, screen);
}

inline void fld::FLDObject::setScale(dss::Fix32 x, dss::Fix32 y, dss::Fix32 z)
{
    setScale(x.value, y.value, z.value);
}

void Cmd_set_camera_target_chara_frame::initialize(char* scriptParam)
{
    PARAM_SET_CAMERA_TARGET_CHARA_FRAME_DQ6* param = (PARAM_SET_CAMERA_TARGET_CHARA_FRAME_DQ6*)scriptParam;
    objNo_ = param->objNo;
    int ctrl = getPlacementCtrlId(objNo_);
    dss::Fix32Vector3 target(TownCharacterManager::getSingleton()->getPosition(ctrl));
    TownCamera::getSingleton()->setMoveTo(target, param->frame, true);
}

int Cmd_set_camera_target_chara_frame::isEnd()
{
    int ctrl = getPlacementCtrlId(objNo_);
    if (TownCamera::getSingleton()->isEndMotion() == true) {
        TownCamera::getSingleton()->setMoveTragetChara(ctrl);
        return true;
    }
    return false;
}

Cmd_set_camera_target_chara_frame gCmd_set_camera_target_chara_frame;

void CmdFieldmapCameraGaze::initialize(char* scriptParam)
{
    PARAM_FIELDMAP_CAMERA_GAZE* param = (PARAM_FIELDMAP_CAMERA_GAZE*)scriptParam;
    dss::Fix32Vector3 pos(fld::FieldPlayerManager::getSingleton().getPosition());
    dss::Fix32Vector3 move = pos - getFieldCameraPos(fld::FieldPlayerManager::getSingleton());
    frame_ = param->frame;
    move = move * 10 / frame_;
    moveX_ = move.vx.value;
    moveY_ = move.vy.value;
    count_ = 0;
}

void CmdFieldmapCameraGaze::execute()
{
    dss::Fix32Vector3 pos(0, 0, 0);
    count_++;
    pos.vx.value = moveX_;
    pos.vy.value = moveY_;
    pos = pos * count_ / 10;
    pos += getFieldCameraPos(fld::FieldPlayerManager::getSingleton());
    if (pos.vx.value > 0x1000000) {
        pos.vx.value -= 0x1000000;
    }
    if (pos.vy.value > 0x1000000) {
        pos.vy.value -= 0x1000000;
    }
    if (pos.vx.value < 0) {
        pos.vx.value += 0x1000000;
    }
    if (pos.vy.value < 0) {
        pos.vy.value += 0x1000000;
    }
    fld::FieldSystem::getSingleton()->setLookAtPos(pos);
}

int CmdFieldmapCameraGaze::isEnd()
{
    if (count_ >= frame_) {
        dss::Fix32Vector3 pos(fld::FieldPlayerManager::getSingleton().getPosition());
        getFieldCameraPos(fld::FieldPlayerManager::getSingleton()) = pos;
        return true;
    }
    return false;
}

CmdFieldmapCameraGaze gCmdFieldmapCameraGaze;

// DQ VI (iOS cmdCameraActionSet)
bool cmdCameraActionSet(void* scriptParam)
{
    PARAM_CAMERA_ACTION_SET* param = (PARAM_CAMERA_ACTION_SET*)scriptParam;
    if (utl::PartUtility::isTownPart()) {
        TownCamera::getSingleton()->setCameraLock(param->lock);
    } else if (utl::PartUtility::isFieldPart()) {
        int lock = param->lock;
        *(int*)((char*)fld::FieldSystem::getSingleton() + 0x608) = lock;
        fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
        getFieldCameraPos(manager) = getFieldPlayerPos(manager);
    }
    return true;
}

void CmdFieldmapCameraPosition::initialize(char* scriptParam)
{
    PARAM_FIELDMAP_CAMERA_POSITION* param = (PARAM_FIELDMAP_CAMERA_POSITION*)scriptParam;
    posX_ = param->posX;
    posY_ = param->posY;
    dss::Fix32Vector3 pos(getFieldCameraPos(fld::FieldPlayerManager::getSingleton()));
    moveX_ = param->posX - pos.vx.value;
    moveY_ = param->posY - pos.vy.value;
    frame_ = param->frame;
    moveX_ = moveX_ * 10 / (int)frame_;
    moveY_ = moveY_ * 10 / (int)frame_;
    count_ = 0;
}

void CmdFieldmapCameraPosition::execute()
{
    dss::Fix32Vector3 pos(0, 0, 0);
    count_++;
    pos.vx.value = moveX_;
    pos.vy.value = moveY_;
    pos = pos * count_ / 10;
    pos += getFieldCameraPos(fld::FieldPlayerManager::getSingleton());
    if (pos.vx.value > 0x1000000) {
        pos.vx.value -= 0x1000000;
    }
    if (pos.vy.value > 0x1000000) {
        pos.vy.value -= 0x1000000;
    }
    if (pos.vx.value < 0) {
        pos.vx.value += 0x1000000;
    }
    if (pos.vy.value < 0) {
        pos.vy.value += 0x1000000;
    }
    fld::FieldSystem::getSingleton()->setLookAtPos(pos);
}

int CmdFieldmapCameraPosition::isEnd()
{
    if (count_ >= frame_) {
        dss::Fix32Vector3 pos(0, 0, 0);
        pos.vx.value = posX_;
        pos.vy.value = posY_;
        getFieldCameraPos(fld::FieldPlayerManager::getSingleton()) = pos;
        return true;
    }
    return false;
}

CmdFieldmapCameraPosition gCmdFieldmapCameraPosition;

void CmdSetEventCamera::initialize(char* scriptParam)
{
    PARAM_SET_EVENT_CAMERA* param = (PARAM_SET_EVENT_CAMERA*)scriptParam;
    dss::Fix32Vector3 up;
    dss::Fix32Vector3 endTarget;
    dss::Fix32Vector3 startTarget;
    dss::Fix32Vector3 endTarget1;
    dss::Fix32Vector3 startTarget1;
    TownCamera* camera = TownCamera::getSingleton();
    camera->setTargetPlayer(false);
    twn::TownStageManager::getSingleton()->getCameraKey(param->key, &endPos_, &endTarget, up);
    startPos_ = camera->camera_.m_camera0.getPosition();
    startTarget = camera->camera_.m_camera0.getTarget();
    twn::TownStageManager::getSingleton()->getCameraKey(param->key + 1, &endPos1_, &endTarget1, up);
    startPos1_ = camera->camera_.m_camera1.getPosition();
    startTarget1 = camera->camera_.m_camera1.getTarget();
    startDir_ = startTarget - startPos_;
    endDir_ = endTarget - endPos_;
    startDir_.normalize();
    endDir_.normalize();
    startDir1_ = startTarget1 - startPos1_;
    endDir1_ = endTarget1 - endPos1_;
    startDir1_.normalize();
    endDir1_.normalize();
    frame_ = param->frame;
    count_ = 0;
    *(int*)((char*)camera + 0x128) = 1;    // DQ VI effect flag
}

// the camera of the main (camera 0) or the sub screen (camera 1)
inline dss::Camera& getScreenCamera(TownCamera* camera, bool sub)
{
    if (sub == false) {
        return camera->camera_.m_camera0;
    }
    return camera->camera_.m_camera1;
}

void CmdSetEventCamera::execute()
{
    int screen = getDisplayFrame() & 1;
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 target;
    if (screen == 0) {
        pos.vx.value = endPos1_.vx.value * count_ / frame_ + (frame_ - count_) * startPos1_.vx.value / frame_;
        pos.vy.value = endPos1_.vy.value * count_ / frame_ + (frame_ - count_) * startPos1_.vy.value / frame_;
        pos.vz.value = endPos1_.vz.value * count_ / frame_ + (frame_ - count_) * startPos1_.vz.value / frame_;
        target = pos + endDir1_ * count_ / frame_ + startDir1_ * (frame_ - count_) / frame_;
    } else {
        pos.vx.value = endPos_.vx.value * count_ / frame_ + (frame_ - count_) * startPos_.vx.value / frame_;
        pos.vy.value = endPos_.vy.value * count_ / frame_ + (frame_ - count_) * startPos_.vy.value / frame_;
        pos.vz.value = endPos_.vz.value * count_ / frame_ + (frame_ - count_) * startPos_.vz.value / frame_;
        target = pos + endDir_ * count_ / frame_ + startDir_ * (frame_ - count_) / frame_;
    }
    TownCamera* camera = TownCamera::getSingleton();
    bool sub = screen == 0;
    getScreenCamera(camera, sub).setPosition(pos);
    getScreenCamera(TownCamera::getSingleton(), sub).setTarget(target);
    count_++;
}

int CmdSetEventCamera::isEnd()
{
    if (count_ == frame_) {
        *(int*)((char*)TownCamera::getSingleton() + 0x128) = 0;
        return true;
    }
    return false;
}

CmdSetEventCamera gCmdSetEventCamera;

// DQ VI (iOS cmdSetEventEffectCamera)
bool cmdSetEventEffectCamera()
{
    TownCamera::getSingleton()->battleCameraSetting();
    *(int*)((char*)twn::TownStageManager::getSingleton() + 0x62C) = 0;
    dss::Fix32 scale;
    scale.value = 0x6000;
    twn::TownStageManager::getSingleton()->stage_.m_fld.setScale(scale, scale, scale);
    dss::Fix32 defaultScale;
    defaultScale.value = 0x1000;
    DSSAObject::setDefaultScale2(defaultScale);
    defaultScale.value = 0x316;
    DSSAObject::setDefaultScale(defaultScale);
    DSSAObject::setPriority(1);
    return true;
}

void CmdPlayEventCameraEnd::initialize(char* scriptParam)
{
    PARAM_PLAY_EVENT_CAMERA* param = (PARAM_PLAY_EVENT_CAMERA*)scriptParam;
    TownCamera::getSingleton()->startPlayEventCamera(param->no);
}

void CmdPlayEventCameraEnd::execute()
{
}

int CmdPlayEventCameraEnd::isEnd()
{
    if (TownCamera::getSingleton()->isEndEventCamera()) {
        TownCamera::getSingleton()->stopPlayEventCamera();
        return true;
    }
    return false;
}

CmdPlayEventCameraEnd gCmdPlayEventCameraEnd;

void CmdPlayEventCameraFrame::initialize(char* scriptParam)
{
    PARAM_PLAY_EVENT_CAMERA* param = (PARAM_PLAY_EVENT_CAMERA*)scriptParam;
    TownCamera::getSingleton()->startPlayEventCamera(param->no);
    frame_ = param->frame;
    count_ = 0;
}

void CmdPlayEventCameraFrame::execute()
{
    count_++;
}

int CmdPlayEventCameraFrame::isEnd()
{
    if (count_ >= frame_) {
        TownCamera::getSingleton()->stopPlayEventCamera();
        return true;
    }
    return false;
}

CmdPlayEventCameraFrame gCmdPlayEventCameraFrame;

// the stage is fetched after the camera number (the arguments are evaluated right to left)
inline int isCameraAnimEnd(twn::TownStageManager* manager, int no)
{
    return manager->stage_.isCameraAnimEnd(no);
}

// DQ VI (iOS cmdIsMapEventCameraRun)
bool cmdIsMapEventCameraRun(void* scriptParam)
{
    PARAM_MAP_EVENT_CAMERA* param = (PARAM_MAP_EVENT_CAMERA*)scriptParam;
    if (isCameraAnimEnd(twn::TownStageManager::getSingleton(), param->no)) {
        twn::TownStageManager::getSingleton()->setCameraNo(0, 0);
        twn::TownStageManager::getSingleton()->setCameraNo(0, 1);
        TownCamera::getSingleton()->setCameraLock(false);
        return true;
    }
    return false;
}

// DQ VI (iOS cmdMapEventCameraRun)
bool cmdMapEventCameraRun(void* scriptParam)
{
    PARAM_MAP_EVENT_CAMERA* param = (PARAM_MAP_EVENT_CAMERA*)scriptParam;
    twn::TownStageManager::getSingleton()->setCameraNo(param->no, param->screen);
    TownCamera::getSingleton()->setCameraLock(true);
    return true;
}

// DQ VI (iOS cmdBattleCameraAnimeForTown)
bool cmdBattleCameraAnimeForTown(void* scriptParam)
{
    PARAM_PLAY_EVENT_CAMERA* param = (PARAM_PLAY_EVENT_CAMERA*)scriptParam;
    TownCamera::getSingleton()->startBattleCameraAnim(param->no);
    return true;
}

inline void ScriptCameraCommandWeakVtable::initialize(char* scriptParam)
{
}

inline int ScriptCameraCommandWeakVtable::isEnd()
{
    return 0;
}

void ScriptCameraCommand_weakVtable()
{
    ScriptCameraCommandWeakVtable unused;
}
