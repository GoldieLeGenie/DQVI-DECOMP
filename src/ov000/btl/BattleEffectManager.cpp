#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleCamera.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/ModelObject.hpp"
#include "main/status/PlayerStatus.hpp"

#pragma thumb on

inline status::HaveEquipment& status::HaveStatusInfo::getHaveEquipment() { return haveEquipment_; }
inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index) { return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned int dq6::level::EffectParam::getArraySize() { return binary_.getRecordCount(); }
inline unsigned short dq6::level::EffectParam::getIndex() { return index; }

btl::BattleEffectManager::BattleEffectManager()
{
}

btl::BattleEffectManager::~BattleEffectManager()
{
}

btl::BattleEffectManager* btl::BattleEffectManager::getSingleton()
{
    static BattleEffectManager battleEffectManager;
    return &battleEffectManager;
}

void btl::BattleEffectManager::initialize()
{
    storage_.initialize();
    resource_.initialize();
    setCameraPos();
    BattleEffectUnit::setControlData(&storage_, &resource_);
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        unit_[i].initialize();
    }
    wait_ = 0;
}

void btl::BattleEffectManager::terminate()
{
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        unit_[i].terminate();
    }
    storage_.terminate();
    resource_.terminate();
}

void btl::BattleEffectManager::execute()
{
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        unit_[i].execute();
    }
    if (wait_ > 0) {
        wait_--;
    }
}

void btl::BattleEffectManager::extraDraw()
{
    DSSAObject::calcType_ = 1;
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        unit_[i].extraDraw();
    }
    DSSAObject::calcType_ = 0;
}

void btl::BattleEffectManager::draw()
{
    DSSAObject::calcType_ = 1;
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        unit_[i].draw();
    }
    DSSAObject::calcType_ = 0;
}

void btl::BattleEffectManager::setCameraPos()
{
    ModelObjectWithCamera::camera_ = BattleCamera::getSingleton()->getCamera();
}

bool btl::BattleEffectManager::isAllEnd()
{
    return storage_.effectCounter_ == 0;
}

int btl::BattleEffectManager::getWeaponEffectID(status::PlayerStatus* playerStatus)
{
    int weaponID = playerStatus->haveStatusInfo_.getHaveEquipment().getEquipment(ITEM_WEAPON, 0);
    if (weaponID == 0) {
        weaponID = 0x52;
    }
    return weaponID + 0x12c;
}

int btl::BattleEffectManager::getEffectParam(int effectID)
{
    for (int i = 0; i < dq6::level::EffectParam::getArraySize(); i++) {
        if (effectID == dq6::level::EffectParam::getRecord(i)->getIndex()) {
            return i;
        }
    }
    return 0;
}

int btl::BattleEffectManager::setupEffect(int effectID)
{
    setCameraPos();
    int index;
    BattleEffectUnit* ctrl = 0;
    for (int i = 0; i < MAX_REPRODUCT; i++) {
        if (!unit_[i].isEnable()) {
            index = i;
            ctrl = &unit_[i];
            break;
        }
    }
    ctrl->setup(getEffectParam(effectID));
    if (!ctrl->isEnable()) {
        index = -1;
    }
    return index;
}

bool btl::BattleEffectManager::isEndWait()
{
    return wait_ == 0;
}
