#pragma thumb on
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "main/dss/DisplayManager.hpp"

int curling::CurlingEffectManager::effectCounter_;

namespace curling {

CurlingEffectManager::CurlingEffectManager()
{
}

CurlingEffectManager::~CurlingEffectManager()
{
}

CurlingEffectManager* CurlingEffectManager::getSingleton()
{
    static CurlingEffectManager m_singleton;
    return &m_singleton;
}

void CurlingEffectManager::initialize()
{
    storage_.initialize();
    resource_.initialize();
    effectCounter_ = 0;
}

void CurlingEffectManager::terminate()
{
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (effects_[i]) {
            cleanup(i);
        }
    }
    storage_.terminate();
    resource_.terminate();
}

int CurlingEffectManager::setup(int effect, dss::Fix32Vector3 pos, bool loop)
{
    for (int i = 0; i < EFFECT_MAX; i++) {
        if (effects_[i] == 0) {
            effects_[i] = storage_.getContainer(0);
            ((CurlingEffectSprite*)effects_[i])->setResource(resource_.getResource(effect));
            effects_[i]->setup(effect);
            ((CurlingEffectSprite*)effects_[i])->setLoop(loop);
            effects_[i]->setPosition(pos);
            effectCounter_++;
            return i;
        }
    }
    return 0;
}

void CurlingEffectManager::cleanup(int id)
{
    resource_.restoreResource(effects_[id]->effect_);
    effects_[id]->cleanup();
    effects_[id] = 0;
    effectCounter_--;
}

void CurlingEffectManager::draw()
{
    int frame = getDisplayFrame();
    int screen = 1;
    if (frame & 1) {
        screen = 0;
    }
    CurlingCamera* camera = CurlingCamera::getSingleton();
    DSSAObjectWithCamera::camera_ = screen == 0 ? &camera->camera_.m_camera0 : &camera->camera_.m_camera1;
    if (effectCounter_) {
        for (int i = 0; i < EFFECT_MAX; i++) {
            if (effects_[i]) {
                if (getDisplayFrame() & 1) {
                    effects_[i]->draw();
                }
                if (effects_[i]->active_ == 0) {
                    cleanup(i);
                }
            }
        }
    }
}

void CurlingEffectManager::execute()
{
    if (effectCounter_) {
        for (int i = 0; i < EFFECT_MAX; i++) {
            if (effects_[i]) {
                effects_[i]->execute();
                if (effects_[i]->active_ == 0) {
                    cleanup(i);
                }
            }
        }
    }
}

bool CurlingEffectManager::isFinish(int id)
{
    if (effects_[id] == 0) {
        return true;
    }
    return effects_[id]->isFinish();
}

}
