#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/leveldata/CurlingLevelData.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

inline dq6::level::CurlingItem* dq6::level::CurlingItem::getRecord(int index)
{
    return (CurlingItem*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingItemAction::CurlingItemAction()
{
}

CurlingItemAction::~CurlingItemAction()
{
}

void CurlingItemAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ < 0) {
        return;
    }
    int index = data_ov002_021392c8.getCourseParaFromId(data->uid_)->index;
    CurlingStage::getSingleton()->animLocation(data->uid_, 2, 1);
    CurlingStage::getSingleton()->collEraseMapUid(data->uid_);
    CurlingStage::getSingleton()->addEraseUid(data->uid_);
    dq6::level::CurlingItem* item = dq6::level::CurlingItem::getRecord(index);
    data_ov002_02139458.addMomentumScalar(dss::Fix32(item->momentum));
    SoundManager::playSe(item->se, 0);
    if (item->effect != 0) {
        CurlingEffectManager::getSingleton()->setup(item->effect, data_ov002_02139458.pos_, false);
    }
    data_ov002_021392c8.addScore(item->score);
    int magicType = item->getMagicType();
    if (magicType != 0) {
        if (magicType == 1) {
            data_ov002_02139458.magicType_ = magicType;
            data_ov002_02139458.magicLevel_ = 0;
        } else {
            int level = data_ov002_02139458.magicLevel_ + item->getAddLevel();
            for (unsigned int i = 0; i < dq6::level::CurlingItem::binary_.record_; i++) {
                if (dq6::level::CurlingItem::getRecord(i)->getMagicType() != 0 && level >= dq6::level::CurlingItem::getRecord(i)->getNeedLevel()) {
                    data_ov002_02139458.magicType_ = dq6::level::CurlingItem::getRecord(i)->getMagicType();
                }
            }
            data_ov002_02139458.magicLevel_ = level;
        }
    }
    if (item->getMagicType2() != 0) {
        if (data_ov002_02139458.magicType2_ != item->getMagicType2()) {
            data_ov002_02139458.magicLevel2_ = 0;
            data_ov002_02139458.magicType2_ = 0;
        }
        data_ov002_02139458.magicType2_ = item->getMagicType2();
        data_ov002_02139458.addMagicType(1);
    }
}

}
