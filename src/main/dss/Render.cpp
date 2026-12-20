#include "main/dss/Render.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/Billboard.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Pad.hpp"
#include "main/object/ModelObject.hpp"
#include "main/object/DSSAObject.hpp"

#pragma thumb on
inline void RenderObject::draw()
{
}

unsigned long long g_renderStepTicks[10];

ARM Render::Render()
{
    unused_604 = 0;
}

ARM void Render::setup()
{
    camera_ = NULL;
    for (int i = 0; i < 32; i++) {
        scenes_[i] = NULL;
    }
    for (int i = 0; i < 64; i++) {
        objects_[i] = NULL;
    }
    for (int i = 0; i < 128; i++) {
        animations_[i] = NULL;
    }
}

ARM void Render::cleanup()
{
    camera_ = NULL;
    for (int i = 0; i < 32; i++) {
        scenes_[i] = NULL;
    }
    for (int i = 0; i < 64; i++) {
        objects_[i] = NULL;
    }
    for (int i = 0; i < 128; i++) {
        animations_[i] = NULL;
    }
}

ARM void Render::drawAll()
{
    unsigned long long start = func_02091e7c();
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 trans = { 0, 0, 0 };
    func_0201410c(&scale);
    func_020140e8((dss::Fix32Vector3*)&trans);
    func_020140bc();
    g_renderStepTicks[0] = func_02091e7c() - start;
    setupOrtho2DBackground();
    drawBackgroundGradient();
    g_renderStepTicks[1] = func_02091e7c() - start;
    drawSprites();
    g_renderStepTicks[2] = func_02091e7c() - start;
    applyCamera();
    g_renderStepTicks[3] = func_02091e7c() - start;
    drawScenes();
    g_renderStepTicks[4] = func_02091e7c() - start;
    func_020140bc();
    func_020163e4();
    drawObjects();
    drawCameraObjects();
    g_renderStepTicks[5] = func_02091e7c() - start;
    drawSubScreenShade();
    g_renderStepTicks[6] = func_02091e7c() - start;
    updateAnimations();
    g_renderStepTicks[7] = func_02091e7c() - start;
    func_020163e4();
}

ARM void Render::addScene(RenderModel* model)
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] == NULL) {
            scenes_[i] = model;
            return;
        }
    }
}

ARM void Render::removeScene(RenderModel* model)
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] == model) {
            scenes_[i] = NULL;
            return;
        }
    }
}

ARM void Render::applyCamera()
{
    if (camera_ != NULL) {
        camera_->applyCamera();
    }
}

ARM void Render::drawScenes()
{
    for (int i = 0; i < 32; i++) {
        if (scenes_[i] != NULL) {
            scenes_[i]->draw();
        }
    }
    func_020163e4();
}

ARM void Render::addObject(RenderObject* object)
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] == NULL) {
            objects_[i] = object;
            return;
        }
    }
}

ARM void Render::removeObject(RenderObject* object)
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] != NULL && objects_[i] == object) {
            objects_[i] = NULL;
            return;
        }
    }
}

ARM void Render::drawObjects()
{
    for (int i = 0; i < 64; i++) {
        if (objects_[i] != NULL) {
            objects_[i]->draw();
        }
    }
}

ARM void Render::drawCameraObjects()
{
    if (camera_ == NULL) {
        return;
    }
    for (int i = 0; i < 32; i++) {
        if (cameraObjects_[i] != NULL) {
            cameraObjects_[i]->draw();
        }
    }
}

ARM void Render::updateAnimations()
{
    for (int i = 0; i < 128; i++) {
        if (animations_[i] != NULL) {
            animations_[i]->execute();
        }
    }
}

ARM void Render::addSprite(RenderObject* object)
{
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] == NULL) {
            sprites_[i] = object;
            return;
        }
    }
}

ARM void Render::removeSprite(RenderObject* object)
{
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] != NULL) {
            if (sprites_[i] == object) {
                sprites_[i] = NULL;
                return;
            }
        }
    }
}

ARM void Render::drawSprites()
{
    setupOrtho2D();
    for (int i = 0; i < 128; i++) {
        if (sprites_[i] != NULL) {
            sprites_[i]->draw();
        }
    }
}

ARM void RenderModel::setRender(Render* render)
{
    render_ = render;
    render->addScene(this);
}

ARM void RenderModel::removeRender()
{
    if (render_ != NULL) {
        render_->removeScene(this);
        render_ = NULL;
    }
}
