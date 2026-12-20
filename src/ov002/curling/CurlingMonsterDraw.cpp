#pragma thumb on
#include "ov002/curling/CurlingDssaDraw.hpp"
#include "main/leveldata/CurlingLevelData.hpp"


inline FileDataObject::~FileDataObject()
{
}

inline dq6::level::CurlingPinMotion* dq6::level::CurlingPinMotion::getRecord(int index)
{
    return (CurlingPinMotion*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingMonsterDraw::CurlingMonsterDraw()
{
}

CurlingMonsterDraw::~CurlingMonsterDraw()
{
}

void CurlingMonsterDraw::exec(CurlingEntityData* data)
{
    if (data->hideRequest_ != 0) {
        data->hideRequest_ = 0;
        active_ = 0;
        return;
    }
    CurlingDssaDraw::exec(data);
    if (data->pinMotion_ == 0) {
        return;
    }
    dq6::level::CurlingPinMotion* motion = dq6::level::CurlingPinMotion::getRecord(data->pinMotion_);
    int rest = data->motionRepeat_;
    if (data->motionWait_ != 0) {
        if (--data->motionWait_ == 0 && rest != 0) {
            data->animation_ = (signed char)(motion->flags0A & 0xf) + data->directionOffset_;
            data->motionRepeat_ = rest - 1;
        }
        return;
    }
    if (rest != 0) {
        if (isEnd()) {
            data->animation_ = (signed char)(motion->flags0A & 0xf) + data->directionOffset_;
            data->motionRepeat_ = rest - 1;
        }
        return;
    }
    int last = (signed char)(motion->flags0B & 0xf);
    if (last != 0 && character_.currentAnimationIndex_ != last + data->directionOffset_) {
        if (isEnd()) {
            data->animation_ = (signed char)(motion->flags0B & 0xf) + data->directionOffset_;
        }
        return;
    }
    if (isEnd()) {
        if ((signed char)(motion->flags09 & 1)) {
            data->active_ = 0;
            active_ = 0;
        }
        data->pinMotion_ = 0;
    }
}

}
