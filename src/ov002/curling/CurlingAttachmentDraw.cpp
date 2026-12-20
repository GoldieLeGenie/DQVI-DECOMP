#pragma thumb on
#include "ov002/curling/CurlingDssaDraw.hpp"

inline FileDataObject::~FileDataObject()
{
}

namespace curling {

CurlingAttachmentDraw::CurlingAttachmentDraw()
{
}

CurlingAttachmentDraw::~CurlingAttachmentDraw()
{
}

void CurlingAttachmentDraw::exec(CurlingEntityData* data)
{
    if (data->active_ != 0 && data_ov002_02139458.active_ != 0) {
        if (data->animation_ != character_.currentAnimationIndex_) {
            int frame = character_.getCurrentFrame();
            character_.start(data->animation_, true);
            character_.setCurrentFrame(data->animation_, frame);
        }
        draw(data);
    }
}

}
