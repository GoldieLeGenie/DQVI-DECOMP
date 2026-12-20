#include "ov001/town/TownFurnitureControl.hpp"
#include "ov001/town/TownStageManager.hpp"

inline void twn::TownStageManager::addMapGroupRotFX32(int gid, dss::Fix32Vector3& newPos)
{
    stage_.addMapGroupRotFX32(gid, newPos);
}

THUMB twn::TownFurnitureGroupRotate::TownFurnitureGroupRotate()
{
}

THUMB twn::TownFurnitureGroupRotate::~TownFurnitureGroupRotate()
{
}

THUMB void twn::TownFurnitureGroupRotate::setFurnitureGroupRotate(int uid, int frame, dss::Fix32Vector3& diff)
{
    diff_ = diff;
    TownFurnitureControlBase::setup(uid, frame);
}

THUMB void twn::TownFurnitureGroupRotate::execute()
{
    if (enable_) {
        counter_++;
        TownStageManager::getSingleton()->addMapGroupRotFX32(uid_, diff_);
        if (counter_ >= frame_) {
            enable_ = false;
        }
    }
}

THUMB void twn::TownFurnitureGroupRotate::cleanup()
{
    TownFurnitureControlBase::cleanup();
}

THUMB bool twn::TownFurnitureControlBase::isEnd()
{
    return enable_ == false;
}

THUMB int twn::TownFurnitureGroupRotate::getType()
{
    return FURNITURE_GROUP_ROTATE;
}
