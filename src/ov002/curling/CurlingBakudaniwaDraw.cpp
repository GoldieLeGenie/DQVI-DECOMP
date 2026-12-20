#pragma thumb on
#include "ov002/curling/CurlingDssaDraw.hpp"

inline FileDataObject::~FileDataObject()
{
}

namespace curling {

CurlingBakudaniwaDraw::CurlingBakudaniwaDraw()
{
}

CurlingBakudaniwaDraw::~CurlingBakudaniwaDraw()
{
}

void CurlingBakudaniwaDraw::exec(CurlingEntityData* data)
{
    if (data->active_ != 0) {
        if (data->animation_ != character_.currentAnimationIndex_) {
            int frame = character_.getCurrentFrame();
            character_.start(data->animation_, true);
            character_.setCurrentFrame(data->animation_, 0x78 - frame);
        }
        draw(data);
    }
}

}
