#include "ov001/town/TownFurnitureControl.hpp"
#include "ov001/town/TownStageManager.hpp"

THUMB twn::TownFurnitureControlMove::TownFurnitureControlMove()
{
}

THUMB twn::TownFurnitureControlMove::~TownFurnitureControlMove()
{
}

THUMB void twn::TownFurnitureControlMove::setFurnitureMove(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal)
{
    start_ = start;
    goal_ = goal;
    TownFurnitureControlBase::setup(uid, frame);
}

THUMB void twn::TownFurnitureControlMove::execute()
{
    if (enable_) {
        counter_++;
        // DQ VI: moves the object (and its collision) one step a frame
        dss::Fix32Vector3 step = (goal_ - start_) / frame_;
        int uid = uid_;
        TownStageManager* stage = TownStageManager::getSingleton();
        stage->stage_.m_fld.CollAddPolyPosByMapUid(uid, (VecFx32*)&step);
        stage->stage_.m_fld.AddMapUidPosFX32(uid, (VecFx32*)&step);
        if (counter_ >= frame_) {
            enable_ = false;
        }
    }
}

THUMB void twn::TownFurnitureControlMove::cleanup()
{
    TownFurnitureControlBase::cleanup();
}

THUMB int twn::TownFurnitureControlMove::getType()
{
    return 0;
}
