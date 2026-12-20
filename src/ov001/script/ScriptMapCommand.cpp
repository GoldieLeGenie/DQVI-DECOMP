#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops. It only takes part in the ipa ordering of the
// .data/.bss objects.
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov001/script/ScriptMapCommand.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssMath.hpp"
#include "main/fld/Coll.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/town/MapObjGridMove.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/player/gimmick/TownGimmickManager.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownExtraMapObjManager.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownFurnitureControl.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include <nitro/fx/fx_atan.h>

#pragma thumb on

// DQ VI command parameters
struct PARAM_MAP_ANIMATION_A {
    int target;
    int animation;
};

struct PARAM_SET_MAP_COLLISION {
    int target;
    int collision;
};

struct PARAM_SET_EVENT_DOOR {
    int uid;
    int type;
};

struct PARAM_SET_FLOOR_MAP_OBJECT {
    int mapUid;
    int posX;
    int posY;
    int posZ;
};

struct PARAM_FURNITURE_MOVE {
    int target;
    int endX;
    int endY;
    int endZ;
    int frame;
};

struct PARAM_FURNITURE_MOVE2 {
    int target;
    int endX;
    int endY;
    int endZ;
    int speed;
};

struct PARAM_IS_MAP_TREASURE {
    int target;
    int flag;
};

struct PARAM_SET_FURNITURE_POSITION {
    int posX;
    int posY;
    int posZ;
    int uid;
};

struct PARAM_FURNITURE_FADEOUT {
    int target;
    int frame;
    int fade;
    int priority;
};

struct PARAM_MAP_ANIMATION_B {
    int target;
    int animation;
};

struct PARAM_FURNITURE_ROTATE {
    int target;
    int endX;
    int endY;
    int endZ;
    int frame;
};

struct PARAM_FURNITURE_GROUP_MOVE {
    int target;
    int speedX;
    int speedY;
    int speedZ;
    int frame;
};

struct PARAM_FURNITURE_OPEN {
    int target;
};

struct PARAM_SET_SPOT_LIGHT {
    int close;
    int posX;
    int posY;
    int posZ;
    unsigned int R;
    unsigned int R2;
    int frame;
};

struct PARAM_SET_PARTICLE_DRAW {
    int type;
};

struct PARAM_SET_PARTICLE_MAX {
    int max;
};

struct PARAM_SET_FURNITURE_GAZE {
    int id;
};

struct PARAM_SET_SURFACE_ON_OFF {
    int surfaceId;
    int collFlag;
    int setFlag;
};

struct PARAM_TOUCH_MAP_OBJ {
    unsigned int uid1;
    unsigned int uid2;
    int flag;
};

struct PARAM_CHECK_SURFACE {
    int surface;
    int flag;
};

struct PARAM_MAP_OBJ_GMMICK_MOVE {
    int uid;
    int speed;
    int direction;
};

struct PARAM_SETUP_GRID_MOVE {
    int uid;
    int flag;
    int length;
};

struct PARAM_FURNITURE_COLL_MOVE {
    int target;
    int endX;
    int endY;
    int endZ;
};

struct PARAM_SET_CHARA_POS_TO_MAPOBJ {
    int uid;
    int offsetX;
    int offsetY;
    int offsetZ;
    int flag;
    int dir;
};

struct PARAM_DEL_SCRIPT_MAP_OBJECT {
    int uid;
};

struct PARAM_SET_TOWN_SHIP {
    int type;                           // 0: ship, else raft
    int name;
    int posX;
    int posY;
    int posZ;
    int idx;
};

struct PARAM_EFFECT_LOOP {
    int on;
    int slot;
    unsigned int item;
    int x;
    int y;
    int z;
};

struct PARAM_SET_MIRROR_CHARACTER {
    int chara;
};

struct PARAM_IS_IN_MIRROR {
    int flag;
};

struct PARAM_ADD_MIRROR_CHARACTER {
    int index;
};

struct PARAM_SETUP_GIMMICK {
    int type;
};

struct PARAM_SET_SHOP_LIST_FLAG {
    int type;
    int flag;
};

// Functions not named in symbols.txt yet (outside this unit)
extern "C" {
// twn::TownStageEffectManager (iOS setSpotlight, setLightSize, setLightAlpha, clearTorchlight)
// twn::TownStageMirror (iOS setupMirrorCharacter, isMirrorCharacterShow, addPlyaerMirrorImage)

// frame count of a move from a speed
}

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline void twn::TownStageManager::setMapUidOnOff(int id, int flag)
{
    stage_.setMapUidOnOff(id, flag);
}

inline void twn::TownStageManager::collResetMapUid(int id)
{
    stage_.m_fld.CollResetMapUid(id);
}

inline int twn::TownStageManager::IsCommonAnimationEnd(int obj_uid)
{
    return stage_.IsCommonAnimationEnd(obj_uid);
}

inline void twn::TownStageManager::setMapUidPosFX32(int uid, dss::Fix32Vector3& pos)
{
    stage_.m_fld.SetMapUidPosFX32(uid, (VecFx32*)&pos);
}

inline void twn::TownStageManager::setRotObjectUid(int uid, dss::Fix32Vector3& angle)
{
    stage_.m_fld.SetMapUidRotFX32(uid, (VecFx32*)&angle);
}

inline void twn::TownStageManager::addCollisionPosByMapUid(int uid_id, dss::Fix32Vector3& add)
{
    stage_.m_fld.CollAddPolyPosByMapUid(uid_id, (VecFx32*)&add);
}

inline int twn::TownStageManager::getObjectID(int polygonNo)
{
    return coll_GetObjId(stage_.m_fld.m_coll, polygonNo);
}

inline int twn::TownStageManager::getMapObjUid(int obj_id)
{
    return stage_.m_fld.GetMapObjUid(obj_id);
}

// DQ VI TownStageManager layout: the collision at 0x928, the hit polygon at 0x934
inline FldCollision& getTownCollision(twn::TownStageManager* manager)
{
    return *(FldCollision*)((char*)manager + 0x928);
}

inline int getTownHitPolygon(twn::TownStageManager* manager)
{
    return *(int*)((char*)manager + 0x934);
}

inline void twn::TownStageManager::setEraseSurface(int surfaceId, bool flag)
{
    getTownCollision(this).setEraseSurface(surfaceId, flag);
}

inline bool twn::TownStageManager::isEraseHitSurface(int id)
{
    return getTownCollision(this).isEraseHitSurface(id);
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

inline void twn::TownStageEffectManager::setBlindAlpha(unsigned char alpha)
{
    spotlight_.setBlindAlpha(alpha);
}

inline void twn::TownFurnitureManager::forceProcess()
{
    *(int*)((char*)this + 0xDC) = 1;
}

inline int isParticleEnable(cmn::CommonParticleEmitter* emitter)
{
    return *(int*)((char*)emitter + 8);
}

inline bool twn::MapObjGridMove::isExecEnd()
{
    return endCount_ == 0;
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

inline void TownCharacterManager::setObjectMove(int ctrl, int uid, dss::Fix32Vector3& offset, int dir)
{
    getCharacterData(ctrl).setObjectMove(uid, offset, dir);
}

inline int& getTownSearchMapUid(twn::TownPlayerManager& manager)
{
    return *(int*)((char*)&manager + 0x1D14);
}

inline twn::TownActionShip* getTownShip(twn::TownPlayerManager& manager)
{
    return (twn::TownActionShip*)((char*)&manager + 0x174C);
}

// the player's position (PlayerManager vtable slot 1)
struct TownPlayerManagerView {
    virtual void setPosition(dss::Fix32Vector3& position);
    virtual dss::Fix32Vector3& getPosition();
};

inline int CmdEffectLoop::isEnd()
{
    return true;
}

bool cmdMapAnimationA(void* scriptParam)
{
    PARAM_MAP_ANIMATION_A* param = (PARAM_MAP_ANIMATION_A*)scriptParam;
    twn::TownStageManager::getSingleton()->setObjectDraw(param->target, param->animation, 1);
    return true;
}

bool cmdSetMapCollision(void* scriptParam)
{
    PARAM_SET_MAP_COLLISION* param = (PARAM_SET_MAP_COLLISION*)scriptParam;
    if (param->collision == 1) {
        twn::TownStageManager::getSingleton()->setMapUidOnOff(param->target, 0);
        twn::TownStageManager::getSingleton()->collResetMapUid(param->target);
    } else {
        twn::TownStageManager::getSingleton()->setMapUidOnOff(param->target, 1);
        twn::TownStageManager::getSingleton()->collEraseMapUid(param->target);
        if (param->target == getTownSearchMapUid(twn::TownPlayerManager::getSingleton())) {
            getTownSearchMapUid(twn::TownPlayerManager::getSingleton()) = 0;
            twn::g_TownPlayerActionInfo.searchObjectId_ = -1;
        }
    }
    return true;
}

bool cmdSetEventDoor(void* scriptParam)
{
    PARAM_SET_EVENT_DOOR* param = (PARAM_SET_EVENT_DOOR*)scriptParam;
    twn::TownPlayerActionInfo::DOOR_OPEN_TYPE type;
    int mess = 0;
    switch (param->type) {
    case 1:
    case 4:
        mess = 0xc45a0;
        type = twn::TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT;
        break;
    case 5:
        mess = 0xc45a2;
        type = twn::TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT;
        break;
    case 6:
        mess = 0xc45a4;
        type = twn::TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT;
        break;
    case 7:
        mess = 0xc45a6;
        type = twn::TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT;
        break;
    case 8:
        mess = 0xc45a8;
        type = twn::TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT;
        break;
    case 2:
        type = twn::TownPlayerActionInfo::DOOR_OPEN_EVENT;
        break;
    case 3:
        type = twn::TownPlayerActionInfo::DOOR_LOCK;
        break;
    default:
        type = twn::TownPlayerActionInfo::DOOR_OPEN_KEY;
        break;
    }
    if (mess != 0) {
        twn::g_TownPlayerActionInfo.eventMess_ = mess;
    }
    twn::g_TownPlayerActionInfo.setEventDoor(param->uid, type);
    return true;
}

bool cmdSetFloorMapObject(void* scriptParam)
{
    PARAM_SET_FLOOR_MAP_OBJECT* param = (PARAM_SET_FLOOR_MAP_OBJECT*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    twn::TownExtraMapObjManager::getSingleton().setData(param->mapUid, pos);
    return true;
}

bool cmdFurnitureMoveRequest(void* scriptParam)
{
    PARAM_FURNITURE_MOVE2* param = (PARAM_FURNITURE_MOVE2*)scriptParam;
    dss::Fix32Vector3 end, start;
    start = twn::TownStageManager::getSingleton()->getMapUidPos(param->target);
    end.vx.value = param->endX + start.vx.value;
    end.vy.value = param->endY + start.vy.value;
    end.vz.value = param->endZ + start.vz.value;
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    int frame = twn::TownActionCalculate::getMoveFrame(start, end, speed);
    twn::TownFurnitureControlManager::getSingleton().setFurnitureMove(param->target, frame, end);
    return true;
}

bool cmdIsMapTreasure(void* scriptParam)
{
    PARAM_IS_MAP_TREASURE* param = (PARAM_IS_MAP_TREASURE*)scriptParam;
    bool check;
    switch (twn::TownFurnitureManager::getSingleton()->checkCoffer(param->target)) {
    case 0:
    case 1:
    case 2:
        check = true;
        break;
    case 3:
    case 4:
    case 5:
        check = false;
        break;
    }
    if (check == param->flag) {
        return true;
    }
    return false;
}

bool cmdSetFurniturePosition(void* scriptParam)
{
    PARAM_SET_FURNITURE_POSITION* param = (PARAM_SET_FURNITURE_POSITION*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    twn::TownStageManager::getSingleton()->setMapUidPosFX32(param->uid, pos);
    return true;
}

bool cmdFurnitureFadeout(void* scriptParam)
{
    PARAM_FURNITURE_FADEOUT* param = (PARAM_FURNITURE_FADEOUT*)scriptParam;
    twn::TownFurnitureControlManager::getSingleton().setFurnitureFade(param->target, param->frame, param->fade, param->priority);
    return true;
}

void MapAnimationB::initialize(char* scriptParam)
{
    PARAM_MAP_ANIMATION_B* param = (PARAM_MAP_ANIMATION_B*)scriptParam;
    twn::TownStageManager::getSingleton()->setObjectDraw(param->target, param->animation, 1);
    target = param->target;
}

int MapAnimationB::isEnd()
{
    if (twn::TownStageManager::getSingleton()->IsCommonAnimationEnd(target)) {
        return true;
    }
    return false;
}

MapAnimationB g_MapAnimationB;

void FurnitureMove::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE* param = (PARAM_FURNITURE_MOVE*)scriptParam;
    dss::Fix32Vector3 end, start;
    start = twn::TownStageManager::getSingleton()->getMapUidPos(param->target);
    end.vx.value = param->endX + start.vx.value;
    end.vy.value = param->endY + start.vy.value;
    end.vz.value = param->endZ + start.vz.value;
    index = twn::TownFurnitureControlManager::getSingleton().setFurnitureMove(param->target, param->frame, end);
    twn::TownFurnitureControlManager::getSingleton().setGarbageCorrect(index, false);
}

int FurnitureMove::isEnd()
{
    if (twn::TownFurnitureControlManager::getSingleton().isEnd(index)) {
        twn::TownFurnitureControlManager::getSingleton().cleanup(index);
        return true;
    }
    return false;
}

FurnitureMove g_FurnitureMove;

void FurnitureMove2::initialize(char* scriptParam)
{
    PARAM_FURNITURE_MOVE2* param = (PARAM_FURNITURE_MOVE2*)scriptParam;
    dss::Fix32Vector3 end, start;
    start = twn::TownStageManager::getSingleton()->getMapUidPos(param->target);
    end.vx.value = param->endX + start.vx.value;
    end.vy.value = param->endY + start.vy.value;
    end.vz.value = param->endZ + start.vz.value;
    int speed = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    int frame = twn::TownActionCalculate::getMoveFrame(start, end, speed);
    index = twn::TownFurnitureControlManager::getSingleton().setFurnitureMove(param->target, frame, end);
    twn::TownFurnitureControlManager::getSingleton().setGarbageCorrect(index, false);
}

int FurnitureMove2::isEnd()
{
    if (twn::TownFurnitureControlManager::getSingleton().isEnd(index)) {
        twn::TownFurnitureControlManager::getSingleton().cleanup(index);
        return true;
    }
    return false;
}

FurnitureMove2 g_FurnitureMove2;

void FurnitureRotate::initialize(char* scriptParam)
{
    PARAM_FURNITURE_ROTATE* param = (PARAM_FURNITURE_ROTATE*)scriptParam;
    dss::Fix32Vector3 end;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    end.vx.value = degreeToAngle(end.vx);
    end.vy.value = degreeToAngle(end.vy);
    end.vz.value = degreeToAngle(end.vz);
    index = twn::TownFurnitureControlManager::getSingleton().setFurnitureRotate(param->target, param->frame, end);
    twn::TownFurnitureControlManager::getSingleton().setGarbageCorrect(index, false);
}

int FurnitureRotate::isEnd()
{
    if (twn::TownFurnitureControlManager::getSingleton().isEnd(index)) {
        twn::TownFurnitureControlManager::getSingleton().cleanup(index);
        return true;
    }
    return false;
}

FurnitureRotate g_FurnitureRotate;

void FurnitureGroupMove::initialize(char* scriptParam)
{
    PARAM_FURNITURE_GROUP_MOVE* param = (PARAM_FURNITURE_GROUP_MOVE*)scriptParam;
    dss::Fix32Vector3 speed;
    speed.vx.value = param->speedX;
    speed.vy.value = param->speedY;
    speed.vz.value = param->speedZ;
    index = twn::TownFurnitureControlManager::getSingleton().setFurnitureGroupMove(param->target, param->frame, speed);
    twn::TownFurnitureControlManager::getSingleton().setGarbageCorrect(index, false);
}

int FurnitureGroupMove::isEnd()
{
    if (twn::TownFurnitureControlManager::getSingleton().isEnd(index)) {
        twn::TownFurnitureControlManager::getSingleton().cleanup(index);
        return true;
    }
    return false;
}

FurnitureGroupMove g_FurnitureGroupMove;

void FurnitureGroupRotate::initialize(char* scriptParam)
{
    PARAM_FURNITURE_GROUP_MOVE* param = (PARAM_FURNITURE_GROUP_MOVE*)scriptParam;
    dss::Fix32Vector3 speed;
    speed.vx.value = param->speedX;
    speed.vy.value = param->speedY;
    speed.vz.value = param->speedZ;
    speed.vx.value = degreeToAngle(speed.vx);
    speed.vy.value = degreeToAngle(speed.vy);
    speed.vz.value = degreeToAngle(speed.vz);
    index = twn::TownFurnitureControlManager::getSingleton().setFurnitureGroupRotate(param->target, param->frame, speed);
    twn::TownFurnitureControlManager::getSingleton().setGarbageCorrect(index, false);
}

int FurnitureGroupRotate::isEnd()
{
    if (twn::TownFurnitureControlManager::getSingleton().isEnd(index)) {
        twn::TownFurnitureControlManager::getSingleton().cleanup(index);
        return true;
    }
    return false;
}

FurnitureGroupRotate g_FurnitureGroupRotate;

void CofferProcess::initialize(char* scriptParam)
{
    PARAM_FURNITURE_OPEN* param = (PARAM_FURNITURE_OPEN*)scriptParam;
    twn::TownFurnitureManager::getSingleton()->forceProcess();
    search_ = twn::TownPlayerManager::getSingleton().isMenuSearch();

    twn::TownFurnitureManager::getSingleton()->checkObject(param->target, search_);
    uid_ = param->target;
}

int CofferProcess::isEnd()
{
    if (twn::TownFurnitureManager::getSingleton()->isActive() == false) {
        int objectId = twn::TownStageManager::getSingleton()->getObjectIDfromMapUid(uid_);
        int common = twn::TownStageManager::getSingleton()->getCommonID(objectId);
        if ((common == 0xc1c || common == 0xd48) && search_ == 0) {
            twn::g_TownPlayerActionInfo.searchObjectId_ = -1;
            getTownSearchMapUid(twn::TownPlayerManager::getSingleton()) = 0;
        }
        return true;
    }
    return false;
}

CofferProcess g_CofferProcess;

void CmdSetSpotLight::initialize(char* scriptParam)
{
    PARAM_SET_SPOT_LIGHT* param = (PARAM_SET_SPOT_LIGHT*)scriptParam;
    maxCount = param->frame;
    count = 0;
    r = param->R;
    r2 = param->R2;
    close_ = param->close;
    vec.vx.value = param->posX;
    vec.vy.value = param->posY;
    vec.vz.value = param->posZ;
    twn::TownStageEffectManager::getSingleton()->setSpotlight(&vec);
    twn::TownStageEffectManager::getSingleton()->setLightSize(param->R + 10, param->R);
    twn::TownStageEffectManager::getSingleton()->setLightAlpha(1);
    twn::TownStageEffectManager::getSingleton()->setBlindAlpha(0);
}

int CmdSetSpotLight::isEnd()
{
    if (close_ == 0) {
        int cnt = count;
        int max = maxCount;
        if (max <= cnt) {
            return true;
        }
        twn::TownStageEffectManager::getSingleton()->setLightAlpha(1);
        twn::TownStageEffectManager::getSingleton()->setBlindAlpha(((30 << 8) / max * cnt) >> 8);
    } else {
        if (maxCount <= count) {
            twn::TownStageEffectManager::getSingleton()->clearSpotlight();
            return true;
        }
        unsigned int size = r + (r2 - r) * count / maxCount;
        twn::TownStageEffectManager::getSingleton()->setLightSize(size + 10, size);
        unsigned char alpha = 30 - count * 30 / maxCount;
        twn::TownStageEffectManager::getSingleton()->setBlindAlpha(alpha);
    }
    count++;
    return false;
}

CmdSetSpotLight g_CmdSetSpotLight;

bool cmd_set_particle_draw(void* scriptParam)
{
    PARAM_SET_PARTICLE_DRAW* param = (PARAM_SET_PARTICLE_DRAW*)scriptParam;
    if (isParticleEnable(cmn::CommonParticleEmitter::getSingleton())) {
        cmn::CommonParticleEmitter::getSingleton()->cleanup();
    }
    switch (param->type) {
    case 0:
        cmn::CommonParticleEmitter::getSingleton()->setup(0);
        break;
    case 1:
        cmn::CommonParticleEmitter::getSingleton()->setup(1);
        break;
    }
    return true;
}

bool cmd_set_particle_max(void* scriptParam)
{
    PARAM_SET_PARTICLE_MAX* param = (PARAM_SET_PARTICLE_MAX*)scriptParam;
    cmn::CommonParticleEmitter::getSingleton()->setCount(param->max);
    return true;
}

bool cmd_set_furniture_gaze(void* scriptParam)
{
    PARAM_SET_FURNITURE_GAZE* param = (PARAM_SET_FURNITURE_GAZE*)scriptParam;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 rot;
    vec = ((TownPlayerManagerView*)&twn::TownPlayerManager::getSingleton())->getPosition() - twn::TownStageManager::getSingleton()->getMapUidPos(param->id);
    vec.vy.value = 0;
    vec.normalize();
    rot.vy.value = FX_Atan2Idx(vec.vx.value, vec.vz.value);
    twn::TownStageManager::getSingleton()->setRotObjectUid(param->id, rot);
    return true;
}

bool cmdSetSurfaceOnOff(void* scriptParam)
{
    PARAM_SET_SURFACE_ON_OFF* param = (PARAM_SET_SURFACE_ON_OFF*)scriptParam;
    int id = param->surfaceId;
    if (param->setFlag == 1) {
        twn::TownStageManager::getSingleton()->setEraseSurface(id, false);
        twn::TownStageManager::getSingleton()->resetSurface(id);
        return true;
    }
    if (param->collFlag == 1) {
        twn::TownStageManager::getSingleton()->setEraseSurface(id, true);
    } else {
        twn::TownStageManager::getSingleton()->eraseSurface(id);
    }
    return true;
}

bool cmdCheckHitMapUid(void* scriptParam)
{
    PARAM_TOUCH_MAP_OBJ* param = (PARAM_TOUCH_MAP_OBJ*)scriptParam;
    static int s_prevMapUid = -1;
    unsigned int nowId = getTownHitPolygon(twn::TownStageManager::getSingleton());
    nowId = twn::TownStageManager::getSingleton()->getObjectID(nowId);
    nowId = twn::TownStageManager::getSingleton()->getMapObjUid(nowId);
    s_prevMapUid = twn::TownStageManager::getSingleton()->getObjectID(s_prevMapUid);
    s_prevMapUid = twn::TownStageManager::getSingleton()->getMapObjUid(s_prevMapUid);
    if (nowId == 0) {
        nowId = twn::g_TownPlayerActionInfo.floorMapUid_;
    }
    if (param->flag == 0 && s_prevMapUid == nowId) {
        return false;
    }
    s_prevMapUid = nowId;
    if (param->uid2 == 0) {
        if (nowId == param->uid1) {
            return true;
        }
    } else if (param->uid1 <= nowId && param->uid2 >= nowId) {
        return true;
    }
    return false;
}

bool cmdCheckSurface(void* scriptParam)
{
    PARAM_CHECK_SURFACE* param = (PARAM_CHECK_SURFACE*)scriptParam;
    static int s_prevSurfaceId = -1;
    int nowId = -1;
    for (int i = 0; i < 24; i++) {
        if (param->surface == twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(i)) {
            nowId = twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(i);
            break;
        }
    }
    if (nowId == -1) {
        if (twn::TownStageManager::getSingleton()->isEraseHitSurface(param->surface)) {
            nowId = param->surface;
        }
    }
    if (param->flag == 0 && s_prevSurfaceId == nowId) {
        return false;
    }
    s_prevSurfaceId = nowId;
    if (nowId == param->surface) {
        return true;
    }
    return false;
}

void MapObjGimmickMove::initialize(char* scriptParam)
{
    PARAM_MAP_OBJ_GMMICK_MOVE* param = (PARAM_MAP_OBJ_GMMICK_MOVE*)scriptParam;
    int dir = script::ScriptTypesUtility::typeToDirection(param->direction);
    dss::Fix32 speed;
    speed.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    for (int i = 0; i < count_; i++) {
        if (param->uid == move_[i]->uid_) {
            move_[i]->setMove(dir, speed);
            execNo_ = i;
            return;
        }
    }
}

void MapObjGimmickMove::execute()
{
    if (execNo_ != -1) {
        move_[execNo_]->execute();
    }
}

int MapObjGimmickMove::isEnd()
{
    if (move_[execNo_]->isExecEnd()) {
        execNo_ = -1;
        return true;
    }
    return false;
}

void MapObjGimmickMove::regist(int uid, int flag, dss::Fix32 length)
{
    move_[count_] = &twn::g_GridMove[count_];
    move_[count_]->setup(uid, flag, length);
    count_++;
}

MapObjGimmickMove g_MapObjGimmickMove;

bool cmd_setup_gimmick_move(void* scriptParam)
{
    PARAM_SETUP_GRID_MOVE* param = (PARAM_SETUP_GRID_MOVE*)scriptParam;
    dss::Fix32 length;
    length.value = param->length;
    g_MapObjGimmickMove.regist(param->uid, param->flag, length);
    return true;
}

bool cmdFurnitureCollMove(void* scriptParam)
{
    PARAM_FURNITURE_COLL_MOVE* param = (PARAM_FURNITURE_COLL_MOVE*)scriptParam;
    dss::Fix32Vector3 end;
    end.vx.value = param->endX;
    end.vy.value = param->endY;
    end.vz.value = param->endZ;
    twn::TownStageManager::getSingleton()->addCollisionPosByMapUid(param->target, end);
    return true;
}

bool cmdSetCharaPosToMapObj(void* scriptParam)
{
    PARAM_SET_CHARA_POS_TO_MAPOBJ* param = (PARAM_SET_CHARA_POS_TO_MAPOBJ*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 offset;
    offset.vx.value = param->offsetX;
    offset.vy.value = param->offsetY;
    offset.vz.value = param->offsetZ;
    if (param->flag != 0) {
        TownCharacterManager::getSingleton()->setObjectMove(ctrl, param->uid, offset, param->dir);
    } else {
        TownCharacterManager::getSingleton()->setObjectMove(ctrl, 0, offset, param->dir);
    }
    return true;
}

bool cmdSetIkadaArea()
{
    status::g_StageAttribute.setIkadaArea(1);
    return true;
}

bool cmdDelScriptMapObject(void* scriptParam)
{
    PARAM_DEL_SCRIPT_MAP_OBJECT* param = (PARAM_DEL_SCRIPT_MAP_OBJECT*)scriptParam;
    ((cmn::PlayerManager&)twn::TownPlayerManager::getSingleton()).delScriptSearchObject(param->uid);
    twn::TownExtraMapObjManager::getSingleton().delData(param->uid);
    if (param->uid == getTownSearchMapUid(twn::TownPlayerManager::getSingleton())) {
        getTownSearchMapUid(twn::TownPlayerManager::getSingleton()) = 0;
        twn::g_TownPlayerActionInfo.searchObjectId_ = -1;
    }
    return true;
}

bool cmdSetShipInfo(void* scriptParam)
{
    PARAM_SET_TOWN_SHIP* param = (PARAM_SET_TOWN_SHIP*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz.value = param->posZ;
    if (param->type == 0) {
        dss::Fix32 deg;
        deg.value = param->idx;
        short idx = degreeToAngle(deg);
        getTownShip(twn::TownPlayerManager::getSingleton())->setShipDataByScript(param->name, pos, idx);
    } else {
        twn::g_TownPlayerActionUtil.setIkadaDataByScript(param->name, pos);
    }
    return true;
}

CmdEffectLoop::CmdEffectLoop()
{
    for (int i = 0; i < 32; i++) {
        index_[i] = -1;
    }
}

void CmdEffectLoop::initialize(char* scriptParam)
{
    PARAM_EFFECT_LOOP* param = (PARAM_EFFECT_LOOP*)scriptParam;
    int slot = param->slot;
    int item = param->item;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->x;
    pos.vy.value = param->y;
    pos.vz.value = param->z;
    if (param->on) {
        index_[slot] = twn::TownRiseupManager::getSingleton().setupSpriteEndless(item, pos, 0);
    } else {
        twn::TownRiseupManager::getSingleton().cleanup(index_[slot]);
        index_[slot] = -1;
    }
}

bool cmdSetRockRelocation(void* scriptParam)
{
    return true;
}

bool cmdSetRockSave(void* scriptParam)
{
    return true;
}

bool cmdSetMirrorCharacter(void* scriptParam)
{
    PARAM_SET_MIRROR_CHARACTER* param = (PARAM_SET_MIRROR_CHARACTER*)scriptParam;
    int ctrl = getPlacementCtrlId(param->chara);
    twn::TownStageEffectManager::getSingleton()->mirror_.setupMirrorCharacter(ctrl);
    return true;
}

bool cmdIsInMirror(void* scriptParam)
{
    PARAM_IS_IN_MIRROR* param = (PARAM_IS_IN_MIRROR*)scriptParam;
    int ctrl = getPlacementCtrlId();
    if (param->flag == 0) {
        if (twn::TownStageEffectManager::getSingleton()->mirror_.isMirrorCharacterShow(ctrl)) {
            return true;
        }
    } else if (!twn::TownStageEffectManager::getSingleton()->mirror_.isMirrorCharacterShow(ctrl)) {
        return true;
    }
    return false;
}

bool cmdAddMirrorCharacter(void* scriptParam)
{
    PARAM_ADD_MIRROR_CHARACTER* param = (PARAM_ADD_MIRROR_CHARACTER*)scriptParam;
    int index = param->index;
    twn::TownStageEffectManager* manager = twn::TownStageEffectManager::getSingleton();
    manager->mirror_.addPlyaerMirrorImage(index);
    return true;
}

bool cmdIsTilePuzzle()
{
    return twn::TownGimmickManager::getSingleton().saint_.isCompleat();
}

bool cmdSetupGimmick(void* scriptParam)
{
    PARAM_SETUP_GIMMICK* param = (PARAM_SETUP_GIMMICK*)scriptParam;
    switch (param->type) {
    case 0:
        twn::TownGimmickManager::getSingleton().setSaint();
        break;
    case 1:
        twn::TownGimmickManager::getSingleton().setIce();
        break;
    case 2:
        twn::TownGimmickManager::getSingleton().setTrap();
        break;
    }
    return true;
}

bool cmdSetShopListFlag(void* scriptParam)
{
    PARAM_SET_SHOP_LIST_FLAG* param = (PARAM_SET_SHOP_LIST_FLAG*)scriptParam;
    status::g_MenuStatusWork.setBit(param->type, param->flag);
    return true;
}

bool cmdCheckComeback()
{
    if (status::g_BattleResult.playerDemolitionMessage_ == 2) {
        return false;
    }
    return true;
}

CmdEffectLoop g_CmdEffectLoop;

void ScriptMapCommand_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
