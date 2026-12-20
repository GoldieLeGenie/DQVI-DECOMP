#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it only takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptCommandTown.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/StageInfo.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "ov001/leveldata/FloorBackColor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownGlobalMap.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"

#pragma thumb on

// DQ VI command parameters
struct PARAM_IS_TRIGGER2_DQ6 {
    int startX;
    int startY;
    int startZ;
    int endX;
    int endY;
    int endZ;
    unsigned int direction;             // 4: any direction
    unsigned int flag;                  // 0: true when outside the area
};

struct PARAM_IS_TRIGGER2_CHARACTER {
    int startX;
    int startY;
    int startZ;
    int endX;
    int endY;
    int endZ;
    unsigned int direction;
    unsigned int flag;
};

struct PARAM_EFFECT_WAIT_DQ6 {
    unsigned int effect;
    int posX;
    int posY;
    int posZ;
    unsigned int flag;
    unsigned int wait;
};

struct PARAM_MAP_SET_BACK_COLOR_DQ6 {
    unsigned int mode;                  // 1: back to the previous color (DQ V's MapBackGroundColorInit)
    unsigned int index;
    unsigned int frame;
};

struct PARAM_MAP_BLEND_COLOR_DQ6 {
    unsigned int mode;                  // 1: back to the default rate (DQ V's MapBlendColorInit)
    int r;
    int g;
    int b;
    unsigned int frame;
};

struct PARAM_MAP_CAMERA_POSITION_DQ6 {
    int endX;
    int endY;
    int endZ;
    unsigned int frame;
    unsigned int endFlag;
    unsigned int relative;              // 0: absolute target (DQ V's MapCameraPositionAbs)
};

struct PARAM_EFFECT_BLUR {
    unsigned int on;
    int eva;
    int evb;
};

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

// DQ VI TownPlayerManager layout (action type 6 = raft)
inline int getTownActionType(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x15E0);
}

inline twn::TownActionDoor* getTownDoor(twn::TownPlayerManager& manager)
{
    return (twn::TownActionDoor*)((char*)&manager + 0x15F4);
}

inline twn::TownActionIkada* getTownIkada(twn::TownPlayerManager& manager)
{
    return (twn::TownActionIkada*)((char*)&manager + 0x166C);
}

// DQ VI TownCamera layout
inline bool TownCamera::isEndMotion()
{
    return *(int*)((char*)this + 0x134) == 0 && *(int*)((char*)this + 0x130) == 0;
}

inline bool TownCamera::isEndPovMove()
{
    return *(int*)((char*)this + 0x124) == 0;
}

inline void status::StageInfo::setOverviewTempPosition(dss::Fix32Vector3& pos)
{
    overviewTempPosition_ = pos;
}

inline void status::StageInfo::setOverviewPosition(dss::Fix32Vector3& pos)
{
    overviewPosition_ = pos;
}

inline dq6::level::FloorBackColor* dq6::level::FloorBackColor::getRecord(int index)
{
    return (FloorBackColor*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline void twn::TownStageTinction::setNextBackColor(int index)
{
    nextIndex_ = index;
}

inline int twn::TownStageTinction::getNextBackColor()
{
    return nextIndex_;
}

inline dss::Fix32Vector3& twn::TownStageTinction::getPaletteRate()
{
    return rate_;
}

inline void FldStage::SetRGBRate(dss::Fix32Vector3& fldrate, int real_time)
{
    m_fld.SetRGBRate((VecFx32*)&fldrate, real_time);
}

inline void twn::TownStageManager::SetRGBRate(dss::Fix32Vector3& rate, int real_time)
{
    stage_.SetRGBRate(rate, real_time);
}

inline void twn::TownStageManager::setCameraNo(int no, int idx)
{
    stage_.drawCount_[idx] = 0;
    stage_.m_fld.SetCameraNo(no, idx);
}

inline int twn::TownStageManager::eventAnim(int event, int objID)
{
    return stage_.eventAnim(event, objID);
}

inline void fld::FLDObject::SetBBoxFar(fx32 val)
{
    m_bbox_far = val;
}

inline void FldStage::SetBBoxFar(fx32 val)
{
    m_fld.SetBBoxFar(val);
}

inline void twn::TownStageManager::SetBBoxFar(dss::Fix32 val)
{
    stage_.SetBBoxFar(val.value);
}

inline int twn::TownStageManager::getObjectNum()
{
    return stage_.m_fld.m_map->uid_num;
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

inline int twn::TownStageManager::getMapObjUid(int obj_id)
{
    return stage_.m_fld.GetMapObjUid(obj_id);
}

inline void twn::TownStageManager::setAlpha(int id, int alpha)
{
    stage_.setAlpha(id, alpha);
}

inline void GlobalSpriteFade::flashWhite(int r, int g, int b, int frames)
{
    state_ = FadeEffector::FADE_IN_WHITE;
    count_ = 0;
    frames_ = frames;
    sprite_[0].setColor(r, g, b);
    sprite_[1].setColor(r, g, b);
    sprite_[0].enable_ = 1;
    sprite_[1].enable_ = 1;
    if (mainEnable_ == 0) {
        sprite_[0].enable_ = 0;
    }
    if (subEnable_ == 0) {
        sprite_[1].enable_ = 0;
    }
    mainEnable_ = 1;
    subEnable_ = 1;
    g_GlobalGamePartManager.addPart(this);
}

static const dss::Fix32 defaultSpeed(0x66);

bool cmdIsTrigger2(void* scriptParam)
{
    PARAM_IS_TRIGGER2_DQ6* param = (PARAM_IS_TRIGGER2_DQ6*)scriptParam;
    dss::Fix32Vector3 pos = twn::TownPlayerManager::getSingleton().getPosition();
    bool inArea = false;
    if (param->startX < pos.vx.value && param->endX > pos.vx.value &&
        param->startY < pos.vy.value && param->endY > pos.vy.value &&
        param->startZ < pos.vz.value && param->endZ > pos.vz.value) {
        inArea = true;
    }
    if (param->flag == 0) {
        inArea = !inArea;
    }
    if (inArea == true) {
        if (param->direction == 4) {
            return true;
        }
        short dirIdx = twn::TownPlayerManager::getSingleton().getDirection();
        dss::Fix32Vector3 dirVec;
        twn::TownActionCalculate::getDirByIdx(dirIdx, dirVec);
        dss::Fix32Vector3 dirParam = twn::TownActionCalculate::getParamVec(script::ScriptTypesUtility::typeToDirection(param->direction));
        dss::Fix32 dot = dirVec * dirParam;
        if (dot > dss::Fix32(0L)) {
            return true;
        }
    }
    return false;
}

bool cmd_is_trigger2_character(void* scriptParam)
{
    int ctrl = getPlacementCtrlId();
    PARAM_IS_TRIGGER2_CHARACTER* param = (PARAM_IS_TRIGGER2_CHARACTER*)scriptParam;
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    short idx = TownCharacterManager::getSingleton()->getDirection(ctrl);
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.set(param->startX, param->startY, param->startZ);
    end.set(param->endX, param->endY, param->endZ);
    int checkDir = 0;
    switch (param->direction) {
        case 0:
        case 1:
        case 2:
        case 3:
            checkDir = 3;
            break;
    }
    int checkArea = param->flag == 0 ? 7 : 6;
    switch (param->direction) {
        case 0:
            checkDir = 2;
            break;
        case 1:
            checkDir = 5;
            break;
        case 2:
            checkDir = 4;
            break;
        case 3:
            checkDir = 3;
            break;
    }
    return cmn::CommonCalculate::areaCheck(pos, idx, start, end, checkDir, checkArea);
}

bool cmdSetOverviewPosition(void* scriptParam)
{
    PARAM_SET_OVERVIEW_POINT* param = (PARAM_SET_OVERVIEW_POINT*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    status::g_StageInfo.setOverviewTempPosition(pos);
    return true;
}

bool cmdSetOverviewChurchPosition(void* scriptParam)
{
    PARAM_SET_OVERVIEW_CHURCH* param = (PARAM_SET_OVERVIEW_CHURCH*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    status::g_StageInfo.setOverviewPosition(pos);
    status::g_StageInfo.setOverviewTempPosition(pos);
    return true;
}

void LocationEffect::initialize(char* scriptParam)
{
    PARAM_EFFECT_WAIT_DQ6* param = (PARAM_EFFECT_WAIT_DQ6*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    if (param->flag == 1) {
        index = twn::TownRiseupManager::getSingleton().setupSprite(param->effect, pos, 3, 0);
    } else {
        index = twn::TownRiseupManager::getSingleton().setupSprite(param->effect, pos, 0, 0);
    }
    wait_ = param->wait;
}

int LocationEffect::isEnd()
{
    if (wait_) {
        return twn::TownRiseupManager::getSingleton().isFinish(index);
    }
    return true;
}

LocationEffect g_LocationEffect;

void LocationEffectMove::initialize(char* scriptParam)
{
    PARAM_EFFECT_MOVE* param = (PARAM_EFFECT_MOVE*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.vx.value = param->startX;
    start.vy.value = param->startY;
    start.vz.value = param->startZ;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    index = twn::TownRiseupManager::getSingleton().setupSpriteMove(param->effect, start, end, param->frame, 0);
}

int LocationEffectMove::isEnd()
{
    return twn::TownRiseupManager::getSingleton().isFinish(index);
}

LocationEffectMove g_LocationEffectMove;

void LocationEffectFade::initialize(char* scriptParam)
{
    PARAM_EFFECT_FADE* param = (PARAM_EFFECT_FADE*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    index = twn::TownRiseupManager::getSingleton().setupSpriteFade(param->effect, pos, param->frame, param->flag);
}

int LocationEffectFade::isEnd()
{
    return twn::TownRiseupManager::getSingleton().isFinish(index);
}

LocationEffectFade g_LocationEffectFade;

void MapFlash::initialize(char* scriptParam)
{
    PARAM_MAP_FLASH* param = (PARAM_MAP_FLASH*)scriptParam;
    count_ = 0;
    countFrame_ = param->frame;
    g_SoundPlayer.playSe(0, param->se);
    g_GlobalSpriteFade.flashWhite((unsigned char)param->r, (unsigned char)param->g, (unsigned char)param->b, countFrame_ / 2);
}

void MapFlash::execute()
{
    count_++;
    int frame = countFrame_ / 2;
    if (count_ == frame) {
        g_GlobalSpriteFade.state_ = (FadeEffector::FadeState)6;
        g_GlobalSpriteFade.count_ = 0;
        g_GlobalSpriteFade.frames_ = frame;
        g_GlobalSpriteFade.sprite_[0].enable_ = 1;
        g_GlobalSpriteFade.sprite_[1].enable_ = 1;
        if (g_GlobalSpriteFade.mainEnable_ == 0) {
            g_GlobalSpriteFade.sprite_[0].enable_ = 0;
        }
        if (g_GlobalSpriteFade.subEnable_ == 0) {
            g_GlobalSpriteFade.sprite_[1].enable_ = 0;
        }
        g_GlobalSpriteFade.mainEnable_ = 1;
        g_GlobalSpriteFade.subEnable_ = 1;
    }
}

int MapFlash::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

MapFlash g_MapFlash;

void MapBackGroundColor::initialize(char* scriptParam)
{
    PARAM_MAP_SET_BACK_COLOR_DQ6* param = (PARAM_MAP_SET_BACK_COLOR_DQ6*)scriptParam;
    mode_ = param->mode;
    if (mode_ == 0) {
        current_ = twn::TownStageEffectManager::getSingleton()->tinct_.getCurrentBackColor();
        twn::TownStageEffectManager::getSingleton()->tinct_.setNextBackColor(param->index);
        index_ = param->index;
        countFrame_ = param->frame;
        count_ = 0;
    } else {
        current_ = twn::TownStageEffectManager::getSingleton()->tinct_.getCurrentBackColor();
        index_ = twn::TownStageEffectManager::getSingleton()->tinct_.getNextBackColor();
        countFrame_ = param->frame;
        count_ = 0;
    }
}

void MapBackGroundColor::execute()
{
    const int rgb_corner = 8;
    const int rgb_count = 3;
    unsigned char rgbArray[rgb_corner * rgb_count];
    dq6::level::FloorBackColor* currentBack = dq6::level::FloorBackColor::getRecord(current_);
    dq6::level::FloorBackColor* nextBack = dq6::level::FloorBackColor::getRecord(index_);
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    char* currentColor = (char*)currentBack;
    char* nextColor = (char*)nextBack;
    for (int i = 0; i < rgb_corner * rgb_count; i++) {
        rgbArray[i] = ((one - ratio) * currentColor[i] + ratio * nextColor[i]).value / 0x1000;
    }
    setBackgroundGradient(&rgbArray[12], &rgbArray[15], &rgbArray[18], &rgbArray[21], &rgbArray[0], &rgbArray[3], &rgbArray[6], &rgbArray[9]);
}

int MapBackGroundColor::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

MapBackGroundColor gMapBackGroundColor;

void MapBlendColor::initialize(char* scriptParam)
{
    PARAM_MAP_BLEND_COLOR_DQ6* param = (PARAM_MAP_BLEND_COLOR_DQ6*)scriptParam;
    mode_ = param->mode;
    if (mode_ == 0) {
        rate_.vx.value = param->r;
        rate_.vy.value = param->g;
        rate_.vz.value = param->b;
        count_ = 0;
        countFrame_ = param->frame;
    } else {
        g_MapBlendColorInit.initialize(scriptParam);
    }
}

void MapBlendColor::execute()
{
    if (mode_ == 0) {
        dss::Fix32 ratio;
        dss::Fix32 one;
        one.value = 0x1000;
        dss::Fix32Vector3 defaultRate = twn::TownStageEffectManager::getSingleton()->tinct_.getDefaultPaletteRate();
        dss::Fix32Vector3 current;
        count_++;
        ratio.value = (count_ << 12) / countFrame_;
        current = defaultRate * (one - ratio) + rate_ * ratio;
        twn::TownStageEffectManager::getSingleton()->setRGBRate(current, 0);
    } else {
        g_MapBlendColorInit.execute();
    }
}

int MapBlendColor::isEnd()
{
    if (mode_ == 0) {
        if (count_ >= countFrame_) {
            return true;
        }
        return false;
    }
    return g_MapBlendColorInit.isEnd();
}

MapBlendColor g_MapBlendColor;

void MapBlendColorInit::initialize(char* scriptParam)
{
    PARAM_MAP_BLEND_COLOR_DQ6* param = (PARAM_MAP_BLEND_COLOR_DQ6*)scriptParam;
    rate_ = twn::TownStageEffectManager::getSingleton()->tinct_.getPaletteRate();
    count_ = 0;
    countFrame_ = param->frame;
}

void MapBlendColorInit::execute()
{
    dss::Fix32 ratio;
    dss::Fix32 one;
    one.value = 0x1000;
    dss::Fix32Vector3 defaultRate = twn::TownStageEffectManager::getSingleton()->tinct_.getDefaultPaletteRate();
    dss::Fix32Vector3 current;
    count_++;
    ratio.value = (count_ << 12) / countFrame_;
    current = rate_ * (one - ratio) + defaultRate * ratio;
    twn::TownStageManager::getSingleton()->SetRGBRate(current, 1);
}

int MapBlendColorInit::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

MapBlendColorInit g_MapBlendColorInit;

void GlobalMapOpen::initialize(char* scriptParam)
{
    args::GameSystemManager::getSingleton().setDrawExclusion(0x13, true);
    twn::TownGlobalMap::getSingleton().setup();
    twn::TownGlobalMap::getSingleton().open();
}

int GlobalMapOpen::isEnd()
{
    if (twn::TownGlobalMap::getSingleton().isOpen() != false) {
        return true;
    }
    return false;
}

GlobalMapOpen g_GlobalMapOpen;

void GlobalMapClose::initialize(char* scriptParam)
{
    twn::TownGlobalMap::getSingleton().close();
}

int GlobalMapClose::isEnd()
{
    if (twn::TownGlobalMap::getSingleton().isClose()) {
        twn::TownGlobalMap::getSingleton().cleanup();
        args::GameSystemManager::getSingleton().setDrawExclusion(0x13, false);
        return true;
    }
    return false;
}

GlobalMapClose g_GlobalMapClose;

bool cmdSetGlobalMapPosition(void* scriptParam)
{
    PARAM_SET_MAP_POSITION* param = (PARAM_SET_MAP_POSITION*)scriptParam;
    twn::TownGlobalMap::getSingleton().setupPoint(param->x, param->y, param->kind);
    return true;
}

void MapCameraPosition::initialize(char* scriptParam)
{
    PARAM_MAP_CAMERA_POSITION_DQ6* data = (PARAM_MAP_CAMERA_POSITION_DQ6*)scriptParam;
    dss::Fix32Vector3 target;
    target.vx.value = data->endX;
    target.vy.value = data->endY;
    target.vz.value = data->endZ;
    endFlag_ = data->endFlag;
    TownCamera::getSingleton()->setMoveTo(target, data->frame, data->relative == 0);
}

int MapCameraPosition::isEnd()
{
    if (endFlag_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->isEndMotion();
}

MapCameraPosition gMapCameraPosition;

void MapCameraAngle::initialize(char* scriptParam)
{
    PARAM_MAP_CAMERA_ANGLE* data = (PARAM_MAP_CAMERA_ANGLE*)scriptParam;
    dss::Fix32 deg;
    deg.value = data->angle;
    short dataAngle = degreeToAngle(deg);
    dss::Vector3<short> angle;
    twn::TownActionCalculate::setAngle(data->axis, dataAngle, angle);
    endFlag_ = data->endFlag;
    TownCamera::getSingleton()->setRotTo(angle, data->frame, false);
}

int MapCameraAngle::isEnd()
{
    if (endFlag_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->isEndMotion();
}

MapCameraAngle gMapCameraAngle;

void MapCameraGaze::initialize(char* scriptParam)
{
    PARAM_MAP_CAMERA_GAZE* data = (PARAM_MAP_CAMERA_GAZE*)scriptParam;
    TownCamera::getSingleton()->resetCameraMove(data->frame);
}

int MapCameraGaze::isEnd()
{
    return TownCamera::getSingleton()->isEndResetCameraMove();
}

MapCameraGaze gMapCameraGaze;

void MapEventCamera::initialize(char* scriptParam)
{
    PARAM_MAP_EVENT_CAMERA* data = (PARAM_MAP_EVENT_CAMERA*)scriptParam;
    twn::TownStageManager::getSingleton()->setCameraNo(data->channel, data->screen);
    TownCamera::getSingleton()->setCameraLock(true);
    countFrame_ = data->frame;
    count_ = 0;
}

void MapEventCamera::execute()
{
    count_++;
}

int MapEventCamera::isEnd()
{
    if (count_ >= countFrame_) {
        twn::TownStageManager::getSingleton()->setCameraNo(0, 0);
        twn::TownStageManager::getSingleton()->setCameraNo(0, 1);
        TownCamera::getSingleton()->setCameraLock(false);
        return true;
    }
    return false;
}

MapEventCamera gMapEventCamera;

bool cmd_map_animation(void* scriptParam)
{
    PARAM_MAP_ANIMATION* param = (PARAM_MAP_ANIMATION*)scriptParam;
    twn::TownStageManager::getSingleton()->eventAnim(param->channel - 500, 0);
    return true;
}

bool cmd_map_shake(void* scriptParam)
{
    PARAM_MAP_SHAKE* param = (PARAM_MAP_SHAKE*)scriptParam;
    TownCamera::getSingleton()->setShake(param->type, param->count);
    return true;
}

bool cmd_effect_blur(void* scriptParam)
{
    PARAM_EFFECT_BLUR* param = (PARAM_EFFECT_BLUR*)scriptParam;
    if (param->on == 0) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(0);
    } else {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(1);
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(param->eva, param->evb);
    }
    return true;
}

void CameraChangeDistance::initialize(char* scriptParam)
{
    PARAM_CAMERA_CHANGE_DISTANCE* param = (PARAM_CAMERA_CHANGE_DISTANCE*)scriptParam;
    dss::Fix32 distance;
    distance.value = param->distance;
    TownCamera::getSingleton()->setChangeDistance(param->frame, distance);
    endFlag_ = param->endFlag;
}

int CameraChangeDistance::isEnd()
{
    if (endFlag_ == 1) {
        return true;
    }
    return TownCamera::getSingleton()->isEndChangeDistance();
}

CameraChangeDistance gCameraChangeDistance;

bool cmn_camera_lock_pov(void* scriptParam)
{
    PARAM_CAMERA_LOCK_POV* param = (PARAM_CAMERA_LOCK_POV*)scriptParam;
    TownCamera::getSingleton()->setLockPov(param->flag);
    return true;
}

bool cmdEffectModel(void* scriptParam)
{
    PARAM_EFFECT_TRANSFER_3D* param = (PARAM_EFFECT_TRANSFER_3D*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    twn::TownRiseupManager::getSingleton().setupModel(param->effect, pos);
    return true;
}

bool cmd_camera_lock_target_player(void* scriptParam)
{
    PARAM_MAP_CAMERA_LOCK_TARGET_PLAYER* param = (PARAM_MAP_CAMERA_LOCK_TARGET_PLAYER*)scriptParam;
    TownCamera::getSingleton()->setTargetPlayer(param->flag);
    return true;
}

bool cmd_camera_clip_distance(void* scriptParam)
{
    PARAM_CAMERA_CLIP_DISTANCE* param = (PARAM_CAMERA_CLIP_DISTANCE*)scriptParam;
    dss::Fix32 distance;
    distance.value = param->distance;
    twn::TownStageManager::getSingleton()->SetBBoxFar(distance);
    return true;
}

bool cmd_camera_near(void* scriptParam)
{
    PARAM_MAP_CAMERA_NEAR* param = (PARAM_MAP_CAMERA_NEAR*)scriptParam;
    TownCamera* camera = TownCamera::getSingleton();
    camera->camera_.m_camera0.setNear(param->_near);
    camera->camera_.m_camera1.setNear(param->_near);
    return true;
}

void CameraResetDistance::initialize(char* scriptParam)
{
    PARAM_CAMERA_RESET_DISTANCE* param = (PARAM_CAMERA_RESET_DISTANCE*)scriptParam;
    TownCamera::getSingleton()->resetDistance(param->frame);
}

int CameraResetDistance::isEnd()
{
    return TownCamera::getSingleton()->isEndChangeDistance();
}

CameraResetDistance gCameraResetDistance;

void CameraMovePov::initialize(char* scriptParam)
{
    PARAM_CAMERA_MOVE_POV* param = (PARAM_CAMERA_MOVE_POV*)scriptParam;
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param->endX, param->endY, param->endZ);
    TownCamera::getSingleton()->setPovMove(pos, param->frame, param->absFlag);
    endFlag_ = param->endFlag;
}

int CameraMovePov::isEnd()
{
    if (endFlag_ == 1) {
        return true;
    }
    if (TownCamera::getSingleton()->isEndPovMove()) {
        return true;
    }
    return false;
}

CameraMovePov gCameraMovePov;

void CameraMoveToPlayer::initialize(char* scriptParam)
{
    PARAM_CAMERA_MOVE_TO_PLAYER* param = (PARAM_CAMERA_MOVE_TO_PLAYER*)scriptParam;
    TownCamera::getSingleton()->setMoveTargetPlayer(param->frame);
}

int CameraMoveToPlayer::isEnd()
{
    if (TownCamera::getSingleton()->isEndMotion() == true) {
        TownCamera::getSingleton()->setTargetPlayer(true);
        return true;
    }
    return false;
}

CameraMoveToPlayer gCameraMoveToPlayer;

void Cmd_set_camera_angle_abs::initialize(char* scriptParam)
{
    PARAM_SET_CAMERA_ANGLE_ABS* data = (PARAM_SET_CAMERA_ANGLE_ABS*)scriptParam;
    dss::Vector3<short>& nowAngle = TownCamera::getSingleton()->camera_.m_camera0.getAngle();
    short x = nowAngle.vx;
    short z = nowAngle.vz;
    dss::Vector3<short> angle;
    dss::Fix32 fx;
    fx.value = data->angleY;
    angle.set(x, degreeToAngle(fx), z);
    TownCamera::getSingleton()->setRotTo(angle, data->frame, true);
    endFlag_ = data->endFlag;
}

int Cmd_set_camera_angle_abs::isEnd()
{
    if (endFlag_ == 1) {
        return true;
    }
    int ctrl = getPlacementCtrlId();
    if (TownCamera::getSingleton()->isEndMotion() == true) {
        return true;
    }
    return false;
}

Cmd_set_camera_angle_abs gCmd_set_camera_angle_abs;

void Cmd_door_action::initialize(char* scriptParam)
{
    PARAM_DOOR_ACTION* data = (PARAM_DOOR_ACTION*)scriptParam;
    getTownDoor(twn::TownPlayerManager::getSingleton())->scriptOpen(data->door1, data->door2, data->action);
}

int Cmd_door_action::isEnd()
{
    return getTownDoor(twn::TownPlayerManager::getSingleton())->scriptEnd();
}

Cmd_door_action gCmd_door_action;

bool cmd_is_trigger3(void* scriptParam)
{
    PARAM_IS_TRIGGER3* param = (PARAM_IS_TRIGGER3*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.vx.value = param->startX;
    start.vy.value = param->startY;
    start.vz.value = param->startZ;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    dss::Fix32Vector3 pos = twn::TownPlayerManager::getSingleton().getPosition();
    short idx = twn::TownPlayerManager::getSingleton().getDirection();
    static dss::Fix32Vector3 returnPos(0, 0, 0);
    static int firstFlag = true;
    if (cmn::CommonCalculate::areaCheck(pos, idx, start, end, 0, 6) == true) {
        cmn::g_cmnPartyInfo.position_ = cmn::g_cmnPartyInfo.startPos_;
        if (getTownActionType(twn::TownPlayerManager::getSingleton()) == 6) {
            getTownIkada(twn::TownPlayerManager::getSingleton())->setIkadaPosition(cmn::g_cmnPartyInfo.startPos_);
        }
        if (firstFlag == false) {
            if (cmn::CommonCalculate::areaCheck(cmn::g_cmnPartyInfo.position_, idx, start, end, 0, 6) == true) {
                cmn::g_cmnPartyInfo.position_ = returnPos;
                if (getTownActionType(twn::TownPlayerManager::getSingleton()) == 6) {
                    getTownIkada(twn::TownPlayerManager::getSingleton())->setIkadaPosition(returnPos);
                }
            }
        }
        return true;
    }
    returnPos = pos;
    firstFlag = false;
    return false;
}

bool cmd_is_open_door(void* scriptParam)
{
    PARAM_IS_OPEN_DOOR* param = (PARAM_IS_OPEN_DOOR*)scriptParam;
    bool ret = twn::TownFurnitureManager::getSingleton()->isOpenDoor(param->uid);
    if (param->type != 0) {
        if (ret == false) {
            return true;
        }
        return false;
    }
    return ret;
}

bool cmd_set_door_close()
{
    int num = twn::TownStageManager::getSingleton()->getObjectNum();
    for (int i = 0; i < num; i++) {
        switch (twn::TownStageManager::getSingleton()->getCommonID(i)) {
            case 0x1130:
            case 0x1131:
            case 0x1132:
            case 0x1133:
            case 0x1134:
            case 0x1135:
            case 0x1136:
            case 0x1137:
            case 0x1138:
            case 0x1139:
            case 0x113a:
            case 0x113b:
            case 0x113c:
            case 0x113d:
            case 0x113e:
            case 0x113f:
            case 0x1140:
            case 0x1141:
            case 0x1142:
            case 0x1143: {
                int uid = twn::TownStageManager::getSingleton()->getMapObjUid(i);
                twn::TownStageManager::getSingleton()->setObjectDraw(uid, 1, 1);
                twn::TownStageManager::getSingleton()->setAlpha(i, 0x1f);
                break;
            }
        }
    }
    status::g_StageInfo.initDoorOpenFlag();
    return true;
}

bool cmd_map_camera_default_angle(void* scriptParam)
{
    PARAM_MAP_CAMERA_DEFAULT_ANGLE* param = (PARAM_MAP_CAMERA_DEFAULT_ANGLE*)scriptParam;
    dss::Vector3<short> angle;
    dss::Fix32Vector3 fx;
    fx.vx.value = param->angleX;
    fx.vy.value = param->angleY;
    fx.vz.value = param->angleZ;
    angle.set(degreeToAngle(fx.vx), degreeToAngle(fx.vy), degreeToAngle(fx.vz));
    TownCamera::getSingleton()->setDefaultAngle(angle);
    return true;
}

bool cmd_set_camera_limit(void* scriptParam)
{
    PARAM_SET_CAMERA_LIMIT* param = (PARAM_SET_CAMERA_LIMIT*)scriptParam;
    dss::Fix32 limit;
    switch (param->flag) {
        case 0:
            limit.value = 0;
            TownCamera::getSingleton()->setLimitL(limit);
            TownCamera::getSingleton()->setLimitR(limit);
            break;
        case 1:
            limit.value = 0x1e000;
            TownCamera::getSingleton()->setLimitL(limit);
            TownCamera::getSingleton()->setLimitR(limit);
            break;
        case 2:
            limit.value = -0x1000;
            TownCamera::getSingleton()->setLimitL(limit);
            TownCamera::getSingleton()->setLimitR(limit);
            break;
    }
    return true;
}

bool cmd_delete_furniture_item(void* scriptParam)
{
    PARAM_DELETE_FURNITURE_ITEM* param = (PARAM_DELETE_FURNITURE_ITEM*)scriptParam;
    twn::TownFurnitureManager::getSingleton()->setFurnFlag(param->uid, param->flag);
    return true;
}

void ScriptCommandTown_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
