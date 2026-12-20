#pragma thumb on
#include "ov002/curling/CurlingEffectSprite.hpp"

namespace curling {

CurlingEffectSprite::CurlingEffectSprite()
{
}

CurlingEffectSprite::~CurlingEffectSprite()
{
}

void CurlingEffectSprite::setup(int effect)
{
    CurlingEffectBase::setup(effect);
    loop_ = 0;
    flat_.start();
}

void CurlingEffectSprite::setResource(void* resource)
{
    flat_.setup((cmn::CommonEffectData*)resource, 1);
    flat_.setDisplayType(3);
}

void CurlingEffectSprite::execute()
{
}

void CurlingEffectSprite::draw()
{
    if (active_) {
        DSSAObject::calcType_ = 1;
        flat_.draw();
        if (flat_.isEnd()) {
            if (loop_) {
                flat_.dssaEffect_.pause(1);
                flat_.setCurrentFrame(flat_.getFrameCount() - 1);
            } else {
                active_ = 0;
            }
        }
        DSSAObject::calcType_ = 0;
    }
}

void CurlingEffectSprite::cleanup()
{
    CurlingEffectBase::cleanup();
    flat_.cleanup(1);
}

void CurlingEffectSprite::setPosition(dss::Fix32Vector3& pos)
{
    pos_ = pos;
    flat_.setPosition(pos_);
}

bool CurlingEffectSprite::isFinish()
{
    if (flat_.isEnd()) {
        return true;
    }
    return false;
}

void CurlingEffectSprite::setLoop(bool loop)
{
    loop_ = loop;
}

}
