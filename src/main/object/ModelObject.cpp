#include "main/object/ModelObject.hpp"

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

dss::Fix32 ModelObject::defaultScale(FX32_ONE * 6);

THUMB void StaticModelObject::vf00()
{
    ModelObjectBase::vf00();
}

THUMB void StaticModelObject::vf04()
{
    ModelObjectBase::vf04();
    modelData_.cleanup();
    model_.release();
}

THUMB void ModelObject::setup(const char* name, const char* animName, int loadSwitch)
{
    modelData_.setup(name, loadSwitch, 0);
    model_.setModelFile(modelData_.getAddr());
    setupModel(&model_);
}

THUMB void ModelObject::setup(void* model, int flag)
{
    modelData_.setup(model);
    if (flag == 0) {
        g_skipTextureLoad = 1;
    }
    model_.setModelFile(modelData_.getAddr());
    setupModel(&model_);
    vf00();
}

THUMB void ModelObject::vf00()
{
    m_play_flag = 0;
    m_animation_index = 0;
}

THUMB void ModelObject::loadAnimation(const char* name, int index, int loadSwitch)
{
    DataObject& data = animData_[index];
    data.setup(name, loadSwitch, 0);
    if (data.getAddr() == 0) {
        return;
    }
    animation_[index].setup(data.getAddr(), model_.getModel());
    addAnimation(animation_[index].obj_);
    if (index == 0) {
        animation_[index].obj_->ratio = FX32_ONE;
    } else {
        animation_[index].obj_->ratio = 0;
    }
}

THUMB void ModelObject::setAnimation(void* animation, int index)
{
    DataObject& data = animData_[index];
    data.setup(animation);
    if (data.getAddr() == 0) {
        return;
    }
    animation_[index].setup(data.getAddr(), model_.getModel());
    addAnimation(animation_[index].obj_);
}

THUMB void ModelObject::cleanup(int flag)
{
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            removeAnimation(animation_[i].obj_);
            animation_[i].cleanup();
        }
    }
    ModelObjectBase::vf04();
    modelData_.cleanup();
    for (int i = 0; i < 6; i++) {
        animData_[i].cleanup();
    }
    if (flag) {
        model_.release();
    }
}

THUMB void ModelObject::draw()
{
    if (!m_play_flag) {
        return;
    }
    ModelObjectBase::draw();
    if (!m_pause_flag) {
        for (int i = 0; i < 6; i++) {
            if (animData_[i].getAddr()) {
                animation_[i].execute();
            }
        }
    }
    if (animation_[m_animation_index].isEnd()) {
        m_play_flag = 0;
    }
}

THUMB void ModelObject::start(int loop)
{
    m_play_flag = 1;
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            animation_[i].start(loop);
        }
    }
}

THUMB void ModelObject::startAnimation(int index, int loop)
{
    for (int i = 0; i < 6; i++) {
        if (animData_[i].getAddr()) {
            if (i == index) {
                animation_[i].obj_->ratio = FX32_ONE;
            } else {
                animation_[i].obj_->ratio = 0;
            }
        }
    }
    m_animation_index = index;
    start(loop);
}

THUMB void ModelObject::setScale(dss::Fix32 scale)
{
    dss::Fix32Vector3 v(defaultScale, defaultScale, defaultScale);
    v *= scale;
    setModelScale(v);
}

THUMB void ModelObject::setScale(const dss::Fix32Vector3& scale)
{
    setModelScale(scale);
}

THUMB void ModelObject::setPosition(const dss::Fix32Vector3& position)
{
    setModelPosition(position);
}

THUMB void ModelObject::setRotationIdx(const dss::Vector3<short>& rotation)
{
    setModelRotation(rotation);
}

THUMB void ModelObject::pause(int flag)
{
    m_pause_flag = flag;
}
