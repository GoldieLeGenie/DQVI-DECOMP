#include "main/object/ModelObject.hpp"
#include "main/dss/MainHeap.hpp"

inline bool ModelAnimation::checkFlag(int bit) const
{
    return (flag_ & bit) ? true : false;
}

ARM void ModelAnimation::setup(void* resource, void* model)
{
    resource_ = resource;
    func_02092b34(&allocator_, (int)*getSystemHeap(&g_MainHeap), 4);
    anm_ = func_02016cfc(resource_, 0);
    obj_ = func_02016934(&allocator_, anm_, model);
    func_020137f4(obj_, anm_, model, NULL);
}

ARM void ModelAnimation::cleanup()
{
    func_0201694c(&allocator_, obj_);
}

ARM void ModelAnimation::start(int loop)
{
    obj_->frame = 0;
    flag_ = 0;
    if (loop) {
        flag_ |= 1;
    }
}

ARM void ModelAnimation::execute()
{
    obj_->frame += FX32_ONE;
    if (obj_->frame < ((unsigned short*)obj_->resAnm)[2] << 12) {
        return;
    }
    if (checkFlag(1)) {
        obj_->frame = 0;
    } else {
        flag_ |= 2;
    }
}

ARM int ModelAnimation::isEnd()
{
    return checkFlag(2);
}
